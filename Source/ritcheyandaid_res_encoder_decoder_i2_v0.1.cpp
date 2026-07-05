#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
#include <cctype>

// Compile on Debian
// g++ -std=c++17 -O2 -o 'ritcheyandaid_res_encoder_decoder' 'ritcheyandaid_res_encoder_decoder_i2_v0.1.cpp'
// Encode from stdin
// echo -n 'This' | ./ritcheyandaid_res_encoder_decoder --mode encode --stdin true
// Decode from a string
// ./ritcheyandaid_res_encoder_decoder --mode decode --string 'g0&YdtP'

static const std::string LOWERCASE_CHARS = "abcdefghijklmnopqrstuvwxyz";
static const std::string UPPERCASE_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
static const std::string DIGIT_CHARS = "0123456789";
static const std::string SPECIAL_CHARS = "!@#$%&?+";
static const std::string COMBINED_CHARS = LOWERCASE_CHARS + UPPERCASE_CHARS + DIGIT_CHARS + SPECIAL_CHARS;

struct ShortDecoded {
    int bits;
    uint32_t value;
};

static int index_in_string(const std::string& haystack, char needle) {
    std::size_t pos = haystack.find(needle);

    if (pos == std::string::npos) {
        return -1;
    }

    return static_cast<int>(pos);
}

static std::string encode_full_block(uint32_t value) {
    if (value > 262143U) {
        throw std::runtime_error("Full block value is out of range.");
    }

    uint32_t order_index = value % 6U;
    value = value / 6U;

    uint32_t special_index = value % 8U;
    value = value / 8U;

    uint32_t digit_index = value % 10U;
    value = value / 10U;

    uint32_t uppercase_index = value % 26U;
    value = value / 26U;

    uint32_t lowercase_index = value;

    char lowercase_char = LOWERCASE_CHARS.at(lowercase_index);
    char uppercase_char = UPPERCASE_CHARS.at(uppercase_index);
    char digit_char = DIGIT_CHARS.at(digit_index);
    char special_char = SPECIAL_CHARS.at(special_index);

    std::string tail;

    if (order_index == 0U) {
        tail.push_back(uppercase_char);
        tail.push_back(digit_char);
        tail.push_back(special_char);
    } else if (order_index == 1U) {
        tail.push_back(uppercase_char);
        tail.push_back(special_char);
        tail.push_back(digit_char);
    } else if (order_index == 2U) {
        tail.push_back(digit_char);
        tail.push_back(uppercase_char);
        tail.push_back(special_char);
    } else if (order_index == 3U) {
        tail.push_back(digit_char);
        tail.push_back(special_char);
        tail.push_back(uppercase_char);
    } else if (order_index == 4U) {
        tail.push_back(special_char);
        tail.push_back(uppercase_char);
        tail.push_back(digit_char);
    } else {
        tail.push_back(special_char);
        tail.push_back(digit_char);
        tail.push_back(uppercase_char);
    }

    std::string block;
    block.push_back(lowercase_char);
    block += tail;

    return block;
}

static uint32_t decode_full_block(const std::string& block) {
    if (block.size() != 4U) {
        throw std::runtime_error("Full block is not 4 characters long.");
    }

    int lowercase_index = index_in_string(LOWERCASE_CHARS, block[0]);

    if (lowercase_index < 0) {
        throw std::runtime_error("Full block does not start with a lowercase letter: " + block);
    }

    int uppercase_index = -1;
    int digit_index = -1;
    int special_index = -1;
    std::string pattern;

    for (std::size_t i = 1U; i < 4U; i++) {
        char current_char = block[i];
        int temp_index = index_in_string(UPPERCASE_CHARS, current_char);

        if (temp_index >= 0) {
            if (uppercase_index != -1) {
                throw std::runtime_error("Full block has more than one uppercase letter: " + block);
            }

            uppercase_index = temp_index;
            pattern.push_back('U');
            continue;
        }

        temp_index = index_in_string(DIGIT_CHARS, current_char);

        if (temp_index >= 0) {
            if (digit_index != -1) {
                throw std::runtime_error("Full block has more than one digit: " + block);
            }

            digit_index = temp_index;
            pattern.push_back('D');
            continue;
        }

        temp_index = index_in_string(SPECIAL_CHARS, current_char);

        if (temp_index >= 0) {
            if (special_index != -1) {
                throw std::runtime_error("Full block has more than one special character: " + block);
            }

            special_index = temp_index;
            pattern.push_back('S');
            continue;
        }

        throw std::runtime_error("Full block contains an invalid character: " + block);
    }

    if (uppercase_index < 0 || digit_index < 0 || special_index < 0) {
        throw std::runtime_error("Full block is missing uppercase, digit, or special character: " + block);
    }

    int order_index = -1;

    if (pattern == "UDS") {
        order_index = 0;
    } else if (pattern == "USD") {
        order_index = 1;
    } else if (pattern == "DUS") {
        order_index = 2;
    } else if (pattern == "DSU") {
        order_index = 3;
    } else if (pattern == "SUD") {
        order_index = 4;
    } else if (pattern == "SDU") {
        order_index = 5;
    } else {
        throw std::runtime_error("Full block has an invalid character order: " + block);
    }

    uint32_t value = static_cast<uint32_t>(((((lowercase_index * 26 + uppercase_index) * 10 + digit_index) * 8 + special_index) * 6 + order_index));

    if (value > 262143U) {
        throw std::runtime_error("Full block is in the reserved range: " + block);
    }

    return value;
}

static std::string encode_short_block(uint32_t leftover_value, int leftover_bits) {
    uint32_t offset = 0U;
    uint32_t max_value = 0U;

    if (leftover_bits == 2) {
        offset = 0U;
        max_value = 3U;
    } else if (leftover_bits == 4) {
        offset = 4U;
        max_value = 15U;
    } else if (leftover_bits == 6) {
        offset = 20U;
        max_value = 63U;
    } else if (leftover_bits == 8) {
        offset = 84U;
        max_value = 255U;
    } else if (leftover_bits == 10) {
        offset = 340U;
        max_value = 1023U;
    } else if (leftover_bits == 12) {
        offset = 1364U;
        max_value = 4095U;
    } else if (leftover_bits == 14) {
        offset = 5460U;
        max_value = 16383U;
    } else if (leftover_bits == 16) {
        offset = 21844U;
        max_value = 65535U;
    } else {
        throw std::runtime_error("Unsupported leftover bit length.");
    }

    if (leftover_value > max_value) {
        throw std::runtime_error("Leftover value is too large for leftover bit length.");
    }

    uint32_t short_index = offset + leftover_value;

    uint32_t char1_index = short_index / 4900U;
    uint32_t char2_index = (short_index % 4900U) / 70U;
    uint32_t char3_index = short_index % 70U;

    std::string block;
    block.push_back(COMBINED_CHARS.at(char1_index));
    block.push_back(COMBINED_CHARS.at(char2_index));
    block.push_back(COMBINED_CHARS.at(char3_index));

    return block;
}

static ShortDecoded decode_short_block(const std::string& block) {
    if (block.size() != 3U) {
        throw std::runtime_error("Short block is not 3 characters long.");
    }

    int char1_index = index_in_string(COMBINED_CHARS, block[0]);
    int char2_index = index_in_string(COMBINED_CHARS, block[1]);
    int char3_index = index_in_string(COMBINED_CHARS, block[2]);

    if (char1_index < 0 || char2_index < 0 || char3_index < 0) {
        throw std::runtime_error("Short block contains an invalid character.");
    }

    uint32_t short_index = static_cast<uint32_t>(char1_index * 4900 + char2_index * 70 + char3_index);

    if (short_index > 87379U) {
        throw std::runtime_error("Short block is in the reserved range.");
    }

    struct Range {
        int bits;
        uint32_t offset;
        uint32_t count;
    };

    const std::vector<Range> ranges = {
        {2, 0U, 4U},
        {4, 4U, 16U},
        {6, 20U, 64U},
        {8, 84U, 256U},
        {10, 340U, 1024U},
        {12, 1364U, 4096U},
        {14, 5460U, 16384U},
        {16, 21844U, 65536U}
    };

    for (const Range& range : ranges) {
        uint32_t start = range.offset;
        uint32_t end = range.offset + range.count - 1U;

        if (short_index >= start && short_index <= end) {
            ShortDecoded decoded;
            decoded.bits = range.bits;
            decoded.value = short_index - range.offset;
            return decoded;
        }
    }

    throw std::runtime_error("Short block range could not be determined.");
}

static std::string encode_bytes(const std::vector<uint8_t>& bytes) {
    std::string output;
    uint32_t bit_buffer = 0U;
    int bit_count = 0;

    for (uint8_t byte : bytes) {
        bit_buffer = (bit_buffer << 8) | static_cast<uint32_t>(byte);
        bit_count += 8;

        while (bit_count >= 18) {
            int shift = bit_count - 18;
            uint32_t value = (bit_buffer >> shift) & 262143U;
            output += encode_full_block(value);
            bit_count -= 18;

            if (bit_count == 0) {
                bit_buffer = 0U;
            } else {
                bit_buffer = bit_buffer & ((1U << bit_count) - 1U);
            }
        }
    }

    if (bit_count > 0) {
        output += encode_short_block(bit_buffer, bit_count);
    }

    return output;
}

static void append_bits_to_bytes(std::vector<uint8_t>& bytes, uint32_t& current_byte, int& bit_count, uint32_t value, int bits) {
    for (int i = bits - 1; i >= 0; i--) {
        uint32_t bit = (value >> i) & 1U;
        current_byte = (current_byte << 1) | bit;
        bit_count += 1;

        if (bit_count == 8) {
            bytes.push_back(static_cast<uint8_t>(current_byte));
            current_byte = 0U;
            bit_count = 0;
        }
    }
}

static std::string strip_ascii_whitespace(const std::string& input) {
    std::string output;

    for (char ch : input) {
        unsigned char unsigned_ch = static_cast<unsigned char>(ch);

        if (!std::isspace(unsigned_ch)) {
            output.push_back(ch);
        }
    }

    return output;
}

static std::vector<uint8_t> decode_text(const std::string& encoded_input) {
    std::string encoded = strip_ascii_whitespace(encoded_input);

    if (encoded.empty()) {
        return std::vector<uint8_t>();
    }

    std::size_t remainder = encoded.size() % 4U;

    if (remainder == 1U || remainder == 2U) {
        throw std::runtime_error("Invalid encoded length. Length must be 0 mod 4 or 3 mod 4.");
    }

    std::size_t full_length = encoded.size();
    std::string short_block;

    if (remainder == 3U) {
        full_length = encoded.size() - 3U;
        short_block = encoded.substr(full_length, 3U);
    }

    std::vector<uint8_t> bytes;
    uint32_t current_byte = 0U;
    int bit_count = 0;

    for (std::size_t i = 0U; i < full_length; i += 4U) {
        std::string block = encoded.substr(i, 4U);
        uint32_t value = decode_full_block(block);
        append_bits_to_bytes(bytes, current_byte, bit_count, value, 18);
    }

    if (!short_block.empty()) {
        ShortDecoded decoded = decode_short_block(short_block);
        append_bits_to_bytes(bytes, current_byte, bit_count, decoded.value, decoded.bits);
    }

    if (bit_count != 0) {
        throw std::runtime_error("Decoded bit stream does not end on a byte boundary.");
    }

    return bytes;
}

static std::vector<uint8_t> read_all_from_file(const std::string& path) {
    std::ifstream file(path, std::ios::binary);

    if (!file) {
        throw std::runtime_error("Could not open source file: " + path);
    }

    std::vector<uint8_t> bytes;
    char ch;

    while (file.get(ch)) {
        bytes.push_back(static_cast<uint8_t>(static_cast<unsigned char>(ch)));
    }

    return bytes;
}

static std::vector<uint8_t> read_all_from_stdin() {
    std::vector<uint8_t> bytes;
    char ch;

    while (std::cin.get(ch)) {
        bytes.push_back(static_cast<uint8_t>(static_cast<unsigned char>(ch)));
    }

    return bytes;
}

static void write_bytes_to_file(const std::string& path, const std::vector<uint8_t>& bytes) {
    std::ofstream file(path, std::ios::binary);

    if (!file) {
        throw std::runtime_error("Could not open destination file: " + path);
    }

    if (!bytes.empty()) {
        file.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    }
}

static void write_string_to_file(const std::string& path, const std::string& text) {
    std::ofstream file(path, std::ios::binary);

    if (!file) {
        throw std::runtime_error("Could not open destination file: " + path);
    }

    file.write(text.data(), static_cast<std::streamsize>(text.size()));
}

static void write_bytes_to_stdout(const std::vector<uint8_t>& bytes) {
    if (!bytes.empty()) {
        std::cout.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    }
}

static void print_usage(const std::string& program_name) {
    std::cerr
        << "Usage:\n"
        << "  " << program_name << " --mode encode --source /path/to/file [--destination /path/to/output]\n"
        << "  " << program_name << " --mode decode --source /path/to/file [--destination /path/to/output]\n"
        << "  " << program_name << " --mode encode --stdin true [--destination /path/to/output]\n"
        << "  " << program_name << " --mode decode --stdin true [--destination /path/to/output]\n"
        << "  " << program_name << " --mode encode --string thisisastring [--destination /path/to/output]\n"
        << "  " << program_name << " --mode decode --string encodedtext [--destination /path/to/output]\n"
        << "\n"
        << "Options:\n"
        << "  --mode encode|decode       Required. Selects encoding or decoding.\n"
        << "  --source /path/to/file     Reads input from a file.\n"
        << "  --stdin true               Reads input from stdin.\n"
        << "  --string value             Reads input from a command-line string.\n"
        << "  --destination path         Writes output to a file instead of stdout.\n";
}

static std::map<std::string, std::string> parse_arguments(int argc, char* argv[]) {
    std::map<std::string, std::string> args;

    for (int i = 1; i < argc; i++) {
        std::string key = argv[i];

        if (key == "--help" || key == "-h") {
            args[key] = "true";
            continue;
        }

        if (key.rfind("--", 0) != 0) {
            throw std::runtime_error("Unexpected argument: " + key);
        }

        if (i + 1 >= argc) {
            throw std::runtime_error("Missing value for argument: " + key);
        }

        std::string value = argv[i + 1];
        args[key] = value;
        i += 1;
    }

    return args;
}

static bool string_equals_true(const std::string& value) {
    return value == "true" || value == "TRUE" || value == "True" || value == "1";
}

static std::vector<uint8_t> string_to_bytes(const std::string& text) {
    std::vector<uint8_t> bytes;

    for (char ch : text) {
        bytes.push_back(static_cast<uint8_t>(static_cast<unsigned char>(ch)));
    }

    return bytes;
}

int main(int argc, char* argv[]) {
    try {
        std::map<std::string, std::string> args = parse_arguments(argc, argv);
        std::string program_name = argc > 0 ? argv[0] : "ritchey_encoding_scheme_v1";

        if (args.count("--help") > 0 || args.count("-h") > 0) {
            print_usage(program_name);
            return 0;
        }

        if (args.count("--mode") == 0) {
            print_usage(program_name);
            throw std::runtime_error("Missing required argument: --mode");
        }

        std::string mode = args["--mode"];

        if (mode != "encode" && mode != "decode") {
            throw std::runtime_error("--mode must be encode or decode.");
        }

        int source_count = 0;

        if (args.count("--source") > 0) {
            source_count += 1;
        }

        if (args.count("--stdin") > 0 && string_equals_true(args["--stdin"])) {
            source_count += 1;
        }

        if (args.count("--string") > 0) {
            source_count += 1;
        }

        if (source_count != 1) {
            throw std::runtime_error("Provide exactly one input source: --source, --stdin true, or --string.");
        }

        std::vector<uint8_t> input_bytes;

        if (args.count("--source") > 0) {
            input_bytes = read_all_from_file(args["--source"]);
        } else if (args.count("--stdin") > 0 && string_equals_true(args["--stdin"])) {
            input_bytes = read_all_from_stdin();
        } else {
            input_bytes = string_to_bytes(args["--string"]);
        }

        bool has_destination = args.count("--destination") > 0;

        if (mode == "encode") {
            std::string encoded = encode_bytes(input_bytes);

            if (has_destination) {
                write_string_to_file(args["--destination"], encoded);
            } else {
                std::cout << encoded;
            }
        } else {
            std::string encoded_input(input_bytes.begin(), input_bytes.end());
            std::vector<uint8_t> decoded_bytes = decode_text(encoded_input);

            if (has_destination) {
                write_bytes_to_file(args["--destination"], decoded_bytes);
            } else {
                write_bytes_to_stdout(decoded_bytes);
            }
        }

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
}
