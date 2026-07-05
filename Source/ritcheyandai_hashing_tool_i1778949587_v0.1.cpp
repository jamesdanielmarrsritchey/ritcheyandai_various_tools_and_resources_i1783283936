#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Compile
// g++ -std=c++17 -O2 -o 'ritcheyandai_hashing_tool_i1778949587_v0.1' 'ritcheyandai_hashing_tool_i1778949587_v0.1.cpp'
// Use
// echo -n "abc" | './ritcheyandai_hashing_tool_i1778949587_v0.1' --hash sha256 --mode hexidecimal --loops 1

static uint32_t fun_1778949587_rotr32_i1_v1(uint32_t value, uint32_t amount) {
    return (value >> amount) | (value << (32U - amount));
}

static uint64_t fun_1778949587_rotr64_i1_v1(uint64_t value, uint64_t amount) {
    return (value >> amount) | (value << (64U - amount));
}

static std::vector<uint8_t> fun_1778949587_sha256_i1_v1(const std::vector<uint8_t>& input) {
    static const uint32_t k[64] = {
        0x428a2f98U, 0x71374491U, 0xb5c0fbcfU, 0xe9b5dba5U,
        0x3956c25bU, 0x59f111f1U, 0x923f82a4U, 0xab1c5ed5U,
        0xd807aa98U, 0x12835b01U, 0x243185beU, 0x550c7dc3U,
        0x72be5d74U, 0x80deb1feU, 0x9bdc06a7U, 0xc19bf174U,
        0xe49b69c1U, 0xefbe4786U, 0x0fc19dc6U, 0x240ca1ccU,
        0x2de92c6fU, 0x4a7484aaU, 0x5cb0a9dcU, 0x76f988daU,
        0x983e5152U, 0xa831c66dU, 0xb00327c8U, 0xbf597fc7U,
        0xc6e00bf3U, 0xd5a79147U, 0x06ca6351U, 0x14292967U,
        0x27b70a85U, 0x2e1b2138U, 0x4d2c6dfcU, 0x53380d13U,
        0x650a7354U, 0x766a0abbU, 0x81c2c92eU, 0x92722c85U,
        0xa2bfe8a1U, 0xa81a664bU, 0xc24b8b70U, 0xc76c51a3U,
        0xd192e819U, 0xd6990624U, 0xf40e3585U, 0x106aa070U,
        0x19a4c116U, 0x1e376c08U, 0x2748774cU, 0x34b0bcb5U,
        0x391c0cb3U, 0x4ed8aa4aU, 0x5b9cca4fU, 0x682e6ff3U,
        0x748f82eeU, 0x78a5636fU, 0x84c87814U, 0x8cc70208U,
        0x90befffaU, 0xa4506cebU, 0xbef9a3f7U, 0xc67178f2U
    };

    uint32_t h[8] = {
        0x6a09e667U, 0xbb67ae85U, 0x3c6ef372U, 0xa54ff53aU,
        0x510e527fU, 0x9b05688cU, 0x1f83d9abU, 0x5be0cd19U
    };

    std::vector<uint8_t> message = input;
    uint64_t bit_length = static_cast<uint64_t>(message.size()) * 8ULL;

    message.push_back(0x80U);
    while ((message.size() % 64U) != 56U) {
        message.push_back(0x00U);
    }

    for (int i = 7; i >= 0; i--) {
        message.push_back(static_cast<uint8_t>((bit_length >> (i * 8)) & 0xffU));
    }

    for (std::size_t offset = 0; offset < message.size(); offset += 64U) {
        uint32_t w[64];

        for (int i = 0; i < 16; i++) {
            std::size_t j = offset + static_cast<std::size_t>(i) * 4U;
            w[i] = (static_cast<uint32_t>(message[j]) << 24) |
                   (static_cast<uint32_t>(message[j + 1]) << 16) |
                   (static_cast<uint32_t>(message[j + 2]) << 8) |
                   static_cast<uint32_t>(message[j + 3]);
        }

        for (int i = 16; i < 64; i++) {
            uint32_t s0 = fun_1778949587_rotr32_i1_v1(w[i - 15], 7) ^ fun_1778949587_rotr32_i1_v1(w[i - 15], 18) ^ (w[i - 15] >> 3);
            uint32_t s1 = fun_1778949587_rotr32_i1_v1(w[i - 2], 17) ^ fun_1778949587_rotr32_i1_v1(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }

        uint32_t a = h[0];
        uint32_t b = h[1];
        uint32_t c = h[2];
        uint32_t d = h[3];
        uint32_t e = h[4];
        uint32_t f = h[5];
        uint32_t g = h[6];
        uint32_t hh = h[7];

        for (int i = 0; i < 64; i++) {
            uint32_t s1 = fun_1778949587_rotr32_i1_v1(e, 6) ^ fun_1778949587_rotr32_i1_v1(e, 11) ^ fun_1778949587_rotr32_i1_v1(e, 25);
            uint32_t ch = (e & f) ^ ((~e) & g);
            uint32_t temp1 = hh + s1 + ch + k[i] + w[i];
            uint32_t s0 = fun_1778949587_rotr32_i1_v1(a, 2) ^ fun_1778949587_rotr32_i1_v1(a, 13) ^ fun_1778949587_rotr32_i1_v1(a, 22);
            uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            uint32_t temp2 = s0 + maj;

            hh = g;
            g = f;
            f = e;
            e = d + temp1;
            d = c;
            c = b;
            b = a;
            a = temp1 + temp2;
        }

        h[0] += a;
        h[1] += b;
        h[2] += c;
        h[3] += d;
        h[4] += e;
        h[5] += f;
        h[6] += g;
        h[7] += hh;
    }

    std::vector<uint8_t> digest;
    digest.reserve(32U);

    for (uint32_t value : h) {
        digest.push_back(static_cast<uint8_t>((value >> 24) & 0xffU));
        digest.push_back(static_cast<uint8_t>((value >> 16) & 0xffU));
        digest.push_back(static_cast<uint8_t>((value >> 8) & 0xffU));
        digest.push_back(static_cast<uint8_t>(value & 0xffU));
    }

    return digest;
}

static std::vector<uint8_t> fun_1778949587_sha512_i1_v1(const std::vector<uint8_t>& input) {
    static const uint64_t k[80] = {
        0x428a2f98d728ae22ULL, 0x7137449123ef65cdULL, 0xb5c0fbcfec4d3b2fULL, 0xe9b5dba58189dbbcULL,
        0x3956c25bf348b538ULL, 0x59f111f1b605d019ULL, 0x923f82a4af194f9bULL, 0xab1c5ed5da6d8118ULL,
        0xd807aa98a3030242ULL, 0x12835b0145706fbeULL, 0x243185be4ee4b28cULL, 0x550c7dc3d5ffb4e2ULL,
        0x72be5d74f27b896fULL, 0x80deb1fe3b1696b1ULL, 0x9bdc06a725c71235ULL, 0xc19bf174cf692694ULL,
        0xe49b69c19ef14ad2ULL, 0xefbe4786384f25e3ULL, 0x0fc19dc68b8cd5b5ULL, 0x240ca1cc77ac9c65ULL,
        0x2de92c6f592b0275ULL, 0x4a7484aa6ea6e483ULL, 0x5cb0a9dcbd41fbd4ULL, 0x76f988da831153b5ULL,
        0x983e5152ee66dfabULL, 0xa831c66d2db43210ULL, 0xb00327c898fb213fULL, 0xbf597fc7beef0ee4ULL,
        0xc6e00bf33da88fc2ULL, 0xd5a79147930aa725ULL, 0x06ca6351e003826fULL, 0x142929670a0e6e70ULL,
        0x27b70a8546d22ffcULL, 0x2e1b21385c26c926ULL, 0x4d2c6dfc5ac42aedULL, 0x53380d139d95b3dfULL,
        0x650a73548baf63deULL, 0x766a0abb3c77b2a8ULL, 0x81c2c92e47edaee6ULL, 0x92722c851482353bULL,
        0xa2bfe8a14cf10364ULL, 0xa81a664bbc423001ULL, 0xc24b8b70d0f89791ULL, 0xc76c51a30654be30ULL,
        0xd192e819d6ef5218ULL, 0xd69906245565a910ULL, 0xf40e35855771202aULL, 0x106aa07032bbd1b8ULL,
        0x19a4c116b8d2d0c8ULL, 0x1e376c085141ab53ULL, 0x2748774cdf8eeb99ULL, 0x34b0bcb5e19b48a8ULL,
        0x391c0cb3c5c95a63ULL, 0x4ed8aa4ae3418acbULL, 0x5b9cca4f7763e373ULL, 0x682e6ff3d6b2b8a3ULL,
        0x748f82ee5defb2fcULL, 0x78a5636f43172f60ULL, 0x84c87814a1f0ab72ULL, 0x8cc702081a6439ecULL,
        0x90befffa23631e28ULL, 0xa4506cebde82bde9ULL, 0xbef9a3f7b2c67915ULL, 0xc67178f2e372532bULL,
        0xca273eceea26619cULL, 0xd186b8c721c0c207ULL, 0xeada7dd6cde0eb1eULL, 0xf57d4f7fee6ed178ULL,
        0x06f067aa72176fbaULL, 0x0a637dc5a2c898a6ULL, 0x113f9804bef90daeULL, 0x1b710b35131c471bULL,
        0x28db77f523047d84ULL, 0x32caab7b40c72493ULL, 0x3c9ebe0a15c9bebcULL, 0x431d67c49c100d4cULL,
        0x4cc5d4becb3e42b6ULL, 0x597f299cfc657e2aULL, 0x5fcb6fab3ad6faecULL, 0x6c44198c4a475817ULL
    };

    uint64_t h[8] = {
        0x6a09e667f3bcc908ULL, 0xbb67ae8584caa73bULL, 0x3c6ef372fe94f82bULL, 0xa54ff53a5f1d36f1ULL,
        0x510e527fade682d1ULL, 0x9b05688c2b3e6c1fULL, 0x1f83d9abfb41bd6bULL, 0x5be0cd19137e2179ULL
    };

    std::vector<uint8_t> message = input;
    uint64_t bit_length_low = static_cast<uint64_t>(message.size()) * 8ULL;
    uint64_t bit_length_high = static_cast<uint64_t>(message.size() >> 61U);

    message.push_back(0x80U);
    while ((message.size() % 128U) != 112U) {
        message.push_back(0x00U);
    }

    for (int i = 7; i >= 0; i--) {
        message.push_back(static_cast<uint8_t>((bit_length_high >> (i * 8)) & 0xffU));
    }
    for (int i = 7; i >= 0; i--) {
        message.push_back(static_cast<uint8_t>((bit_length_low >> (i * 8)) & 0xffU));
    }

    for (std::size_t offset = 0; offset < message.size(); offset += 128U) {
        uint64_t w[80];

        for (int i = 0; i < 16; i++) {
            std::size_t j = offset + static_cast<std::size_t>(i) * 8U;
            w[i] = (static_cast<uint64_t>(message[j]) << 56) |
                   (static_cast<uint64_t>(message[j + 1]) << 48) |
                   (static_cast<uint64_t>(message[j + 2]) << 40) |
                   (static_cast<uint64_t>(message[j + 3]) << 32) |
                   (static_cast<uint64_t>(message[j + 4]) << 24) |
                   (static_cast<uint64_t>(message[j + 5]) << 16) |
                   (static_cast<uint64_t>(message[j + 6]) << 8) |
                   static_cast<uint64_t>(message[j + 7]);
        }

        for (int i = 16; i < 80; i++) {
            uint64_t s0 = fun_1778949587_rotr64_i1_v1(w[i - 15], 1) ^ fun_1778949587_rotr64_i1_v1(w[i - 15], 8) ^ (w[i - 15] >> 7);
            uint64_t s1 = fun_1778949587_rotr64_i1_v1(w[i - 2], 19) ^ fun_1778949587_rotr64_i1_v1(w[i - 2], 61) ^ (w[i - 2] >> 6);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }

        uint64_t a = h[0];
        uint64_t b = h[1];
        uint64_t c = h[2];
        uint64_t d = h[3];
        uint64_t e = h[4];
        uint64_t f = h[5];
        uint64_t g = h[6];
        uint64_t hh = h[7];

        for (int i = 0; i < 80; i++) {
            uint64_t s1 = fun_1778949587_rotr64_i1_v1(e, 14) ^ fun_1778949587_rotr64_i1_v1(e, 18) ^ fun_1778949587_rotr64_i1_v1(e, 41);
            uint64_t ch = (e & f) ^ ((~e) & g);
            uint64_t temp1 = hh + s1 + ch + k[i] + w[i];
            uint64_t s0 = fun_1778949587_rotr64_i1_v1(a, 28) ^ fun_1778949587_rotr64_i1_v1(a, 34) ^ fun_1778949587_rotr64_i1_v1(a, 39);
            uint64_t maj = (a & b) ^ (a & c) ^ (b & c);
            uint64_t temp2 = s0 + maj;

            hh = g;
            g = f;
            f = e;
            e = d + temp1;
            d = c;
            c = b;
            b = a;
            a = temp1 + temp2;
        }

        h[0] += a;
        h[1] += b;
        h[2] += c;
        h[3] += d;
        h[4] += e;
        h[5] += f;
        h[6] += g;
        h[7] += hh;
    }

    std::vector<uint8_t> digest;
    digest.reserve(64U);

    for (uint64_t value : h) {
        for (int i = 7; i >= 0; i--) {
            digest.push_back(static_cast<uint8_t>((value >> (i * 8)) & 0xffU));
        }
    }

    return digest;
}

static std::vector<uint8_t> fun_1778949587_hash_once_i1_v1(const std::vector<uint8_t>& input, const std::string& algorithm) {
    if (algorithm == "sha256" || algorithm == "SHA-256" || algorithm == "sha-256") {
        return fun_1778949587_sha256_i1_v1(input);
    }

    if (algorithm == "sha512" || algorithm == "SHA-512" || algorithm == "sha-512") {
        return fun_1778949587_sha512_i1_v1(input);
    }

    throw std::runtime_error("Unsupported hash. Use --hash sha256 or --hash sha512.");
}

static std::string fun_1778949587_bytes_to_hex_i1_v1(const std::vector<uint8_t>& bytes) {
    std::ostringstream stream;
    stream << std::hex << std::setfill('0');

    for (uint8_t byte : bytes) {
        stream << std::setw(2) << static_cast<int>(byte);
    }

    return stream.str();
}

static std::vector<uint8_t> fun_1778949587_string_to_bytes_i1_v1(const std::string& text) {
    std::vector<uint8_t> bytes;
    bytes.reserve(text.size());

    for (char ch : text) {
        bytes.push_back(static_cast<uint8_t>(static_cast<unsigned char>(ch)));
    }

    return bytes;
}

static std::vector<uint8_t> fun_1778949587_read_stdin_i1_v1() {
    std::vector<uint8_t> input;
    char ch;

    while (std::cin.get(ch)) {
        input.push_back(static_cast<uint8_t>(static_cast<unsigned char>(ch)));
    }

    return input;
}

static std::string fun_1778949587_get_arg_i1_v1(int argc, char* argv[], const std::string& key, const std::string& fallback) {
    for (int i = 1; i < argc; i++) {
        std::string current = argv[i];

        if (current == key) {
            if (i + 1 >= argc) {
                throw std::runtime_error("Missing value for " + key + ".");
            }

            return argv[i + 1];
        }
    }

    return fallback;
}

static bool fun_1778949587_has_arg_i1_v1(int argc, char* argv[], const std::string& key) {
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == key) {
            return true;
        }
    }

    return false;
}

static void fun_1778949587_print_help_i1_v1(const std::string& program_name) {
    std::cerr
        << "Ritchey&AI Hashing Tool i1778949587 v0.1\n\n"
        << "Usage:\n"
        << "  " << program_name << " --hash sha256 --mode hexidecimal < input.bin\n"
        << "  " << program_name << " --hash sha512 --mode raw --loops 10 < input.bin > checksum.bin\n\n"
        << "Arguments:\n"
        << "  --hash sha256|sha512        Hash algorithm. Default: sha256\n"
        << "  --mode raw|hexidecimal      Output and loop representation. Default: hexidecimal\n"
        << "  --loops #                  Number of hash loops. Default: 1\n"
        << "  --help                     Show this help text.\n\n"
        << "Loop behavior:\n"
        << "  In raw mode, each additional loop hashes the previous raw digest bytes.\n"
        << "  In hexidecimal mode, each additional loop hashes the previous lowercase hexadecimal checksum text.\n";
}

int main(int argc, char* argv[]) {
    try {
        std::string program_name = argc > 0 ? argv[0] : "ritcheyandai_hashing_tool_i1778949587_v0.1";

        if (fun_1778949587_has_arg_i1_v1(argc, argv, "--help") || fun_1778949587_has_arg_i1_v1(argc, argv, "-h")) {
            fun_1778949587_print_help_i1_v1(program_name);
            return 0;
        }

        std::string hash_algorithm = fun_1778949587_get_arg_i1_v1(argc, argv, "--hash", "sha256");
        std::string mode = fun_1778949587_get_arg_i1_v1(argc, argv, "--mode", "hexidecimal");
        std::string loops_text = fun_1778949587_get_arg_i1_v1(argc, argv, "--loops", "1");

        if (mode == "hexadecimal") {
            mode = "hexidecimal";
        }

        if (mode != "raw" && mode != "hexidecimal") {
            throw std::runtime_error("--mode must be raw or hexidecimal.");
        }

        char* end_pointer = nullptr;
        long loops_long = std::strtol(loops_text.c_str(), &end_pointer, 10);

        if (end_pointer == loops_text.c_str() || *end_pointer != '\0' || loops_long < 1) {
            throw std::runtime_error("--loops must be an integer of 1 or greater.");
        }

        std::vector<uint8_t> current_data = fun_1778949587_read_stdin_i1_v1();

        for (long loop_index = 0; loop_index < loops_long; loop_index++) {
            std::vector<uint8_t> digest = fun_1778949587_hash_once_i1_v1(current_data, hash_algorithm);

            if (mode == "raw") {
                current_data = digest;
            } else {
                current_data = fun_1778949587_string_to_bytes_i1_v1(fun_1778949587_bytes_to_hex_i1_v1(digest));
            }
        }

        if (!current_data.empty()) {
            std::cout.write(reinterpret_cast<const char*>(current_data.data()), static_cast<std::streamsize>(current_data.size()));
        }

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
}
