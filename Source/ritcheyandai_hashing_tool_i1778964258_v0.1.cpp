#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Note
// This version implements SHA-1 and MD5, rather than importing from dependencies, so there could be issues with the implementation that cause incorrect checksums.
// Compile
// g++ ritcheyandai_hashing_tool_i1778964258_v0.1.cpp -o ritcheyandai_hashing_tool_i1778964258_v0.1
// Use
// echo -n "hello" | ./ritcheyandai_hashing_tool_i1778964258_v0.1 --algorithm md5

static uint32_t fun_c51d9e2a_rotate_left_32_i1778964258_v0_1(uint32_t var_c51d9e2a_value_num, uint32_t var_c51d9e2a_shift_num) {
    return (var_c51d9e2a_value_num << var_c51d9e2a_shift_num) | (var_c51d9e2a_value_num >> (32 - var_c51d9e2a_shift_num));
}

static bool fun_c51d9e2a_read_file_binary_i1778964258_v0_1(
    const std::string& var_c51d9e2a_source_path_str,
    std::vector<unsigned char>& var_c51d9e2a_output_data_arr
) {
    std::ifstream var_c51d9e2a_file_obj(var_c51d9e2a_source_path_str, std::ios::binary);

    if (!var_c51d9e2a_file_obj) {
        return false;
    }

    var_c51d9e2a_output_data_arr.assign(
        std::istreambuf_iterator<char>(var_c51d9e2a_file_obj),
        std::istreambuf_iterator<char>()
    );

    return true;
}

static std::vector<unsigned char> fun_c51d9e2a_read_stdin_binary_i1778964258_v0_1() {
    return std::vector<unsigned char>(
        std::istreambuf_iterator<char>(std::cin),
        std::istreambuf_iterator<char>()
    );
}

static std::string fun_c51d9e2a_convert_to_hex_i1778964258_v0_1(
    const std::vector<unsigned char>& var_c51d9e2a_input_data_arr
) {
    const char* var_c51d9e2a_hex_characters_str = "0123456789abcdef";
    std::string var_c51d9e2a_output_hex_str;

    for (unsigned char var_c51d9e2a_current_byte_num : var_c51d9e2a_input_data_arr) {
        var_c51d9e2a_output_hex_str.push_back(var_c51d9e2a_hex_characters_str[(var_c51d9e2a_current_byte_num >> 4) & 0x0F]);
        var_c51d9e2a_output_hex_str.push_back(var_c51d9e2a_hex_characters_str[var_c51d9e2a_current_byte_num & 0x0F]);
    }

    return var_c51d9e2a_output_hex_str;
}

static std::vector<unsigned char> fun_c51d9e2a_md5_i1778964258_v0_1(
    std::vector<unsigned char> var_c51d9e2a_input_data_arr
) {
    static const uint32_t var_c51d9e2a_s_arr[64] = {
        7,12,17,22, 7,12,17,22, 7,12,17,22, 7,12,17,22,
        5,9,14,20, 5,9,14,20, 5,9,14,20, 5,9,14,20,
        4,11,16,23, 4,11,16,23, 4,11,16,23, 4,11,16,23,
        6,10,15,21, 6,10,15,21, 6,10,15,21, 6,10,15,21
    };

    static const uint32_t var_c51d9e2a_k_arr[64] = {
        0xd76aa478,0xe8c7b756,0x242070db,0xc1bdceee,
        0xf57c0faf,0x4787c62a,0xa8304613,0xfd469501,
        0x698098d8,0x8b44f7af,0xffff5bb1,0x895cd7be,
        0x6b901122,0xfd987193,0xa679438e,0x49b40821,
        0xf61e2562,0xc040b340,0x265e5a51,0xe9b6c7aa,
        0xd62f105d,0x02441453,0xd8a1e681,0xe7d3fbc8,
        0x21e1cde6,0xc33707d6,0xf4d50d87,0x455a14ed,
        0xa9e3e905,0xfcefa3f8,0x676f02d9,0x8d2a4c8a,
        0xfffa3942,0x8771f681,0x6d9d6122,0xfde5380c,
        0xa4beea44,0x4bdecfa9,0xf6bb4b60,0xbebfbc70,
        0x289b7ec6,0xeaa127fa,0xd4ef3085,0x04881d05,
        0xd9d4d039,0xe6db99e5,0x1fa27cf8,0xc4ac5665,
        0xf4292244,0x432aff97,0xab9423a7,0xfc93a039,
        0x655b59c3,0x8f0ccc92,0xffeff47d,0x85845dd1,
        0x6fa87e4f,0xfe2ce6e0,0xa3014314,0x4e0811a1,
        0xf7537e82,0xbd3af235,0x2ad7d2bb,0xeb86d391
    };

    uint32_t var_c51d9e2a_a0_num = 0x67452301;
    uint32_t var_c51d9e2a_b0_num = 0xefcdab89;
    uint32_t var_c51d9e2a_c0_num = 0x98badcfe;
    uint32_t var_c51d9e2a_d0_num = 0x10325476;

    uint64_t var_c51d9e2a_bit_length_num =
        static_cast<uint64_t>(var_c51d9e2a_input_data_arr.size()) * 8;

    var_c51d9e2a_input_data_arr.push_back(0x80);

    while ((var_c51d9e2a_input_data_arr.size() % 64) != 56) {
        var_c51d9e2a_input_data_arr.push_back(0x00);
    }

    for (int var_c51d9e2a_i_num = 0; var_c51d9e2a_i_num < 8; var_c51d9e2a_i_num++) {
        var_c51d9e2a_input_data_arr.push_back(
            static_cast<unsigned char>((var_c51d9e2a_bit_length_num >> (var_c51d9e2a_i_num * 8)) & 0xFF)
        );
    }

    for (size_t var_c51d9e2a_chunk_num = 0; var_c51d9e2a_chunk_num < var_c51d9e2a_input_data_arr.size(); var_c51d9e2a_chunk_num += 64) {
        uint32_t var_c51d9e2a_m_arr[16];

        for (int var_c51d9e2a_i_num = 0; var_c51d9e2a_i_num < 16; var_c51d9e2a_i_num++) {
            size_t var_c51d9e2a_j_num = var_c51d9e2a_chunk_num + var_c51d9e2a_i_num * 4;

            var_c51d9e2a_m_arr[var_c51d9e2a_i_num] =
                static_cast<uint32_t>(var_c51d9e2a_input_data_arr[var_c51d9e2a_j_num]) |
                (static_cast<uint32_t>(var_c51d9e2a_input_data_arr[var_c51d9e2a_j_num + 1]) << 8) |
                (static_cast<uint32_t>(var_c51d9e2a_input_data_arr[var_c51d9e2a_j_num + 2]) << 16) |
                (static_cast<uint32_t>(var_c51d9e2a_input_data_arr[var_c51d9e2a_j_num + 3]) << 24);
        }

        uint32_t var_c51d9e2a_a_num = var_c51d9e2a_a0_num;
        uint32_t var_c51d9e2a_b_num = var_c51d9e2a_b0_num;
        uint32_t var_c51d9e2a_c_num = var_c51d9e2a_c0_num;
        uint32_t var_c51d9e2a_d_num = var_c51d9e2a_d0_num;

        for (uint32_t var_c51d9e2a_i_num = 0; var_c51d9e2a_i_num < 64; var_c51d9e2a_i_num++) {
            uint32_t var_c51d9e2a_f_num = 0;
            uint32_t var_c51d9e2a_g_num = 0;

            if (var_c51d9e2a_i_num < 16) {
                var_c51d9e2a_f_num = (var_c51d9e2a_b_num & var_c51d9e2a_c_num) | ((~var_c51d9e2a_b_num) & var_c51d9e2a_d_num);
                var_c51d9e2a_g_num = var_c51d9e2a_i_num;
            }
            else if (var_c51d9e2a_i_num < 32) {
                var_c51d9e2a_f_num = (var_c51d9e2a_d_num & var_c51d9e2a_b_num) | ((~var_c51d9e2a_d_num) & var_c51d9e2a_c_num);
                var_c51d9e2a_g_num = (5 * var_c51d9e2a_i_num + 1) % 16;
            }
            else if (var_c51d9e2a_i_num < 48) {
                var_c51d9e2a_f_num = var_c51d9e2a_b_num ^ var_c51d9e2a_c_num ^ var_c51d9e2a_d_num;
                var_c51d9e2a_g_num = (3 * var_c51d9e2a_i_num + 5) % 16;
            }
            else {
                var_c51d9e2a_f_num = var_c51d9e2a_c_num ^ (var_c51d9e2a_b_num | (~var_c51d9e2a_d_num));
                var_c51d9e2a_g_num = (7 * var_c51d9e2a_i_num) % 16;
            }

            uint32_t var_c51d9e2a_temp_num = var_c51d9e2a_d_num;
            var_c51d9e2a_d_num = var_c51d9e2a_c_num;
            var_c51d9e2a_c_num = var_c51d9e2a_b_num;
            var_c51d9e2a_b_num =
                var_c51d9e2a_b_num +
                fun_c51d9e2a_rotate_left_32_i1778964258_v0_1(
                    var_c51d9e2a_a_num + var_c51d9e2a_f_num + var_c51d9e2a_k_arr[var_c51d9e2a_i_num] + var_c51d9e2a_m_arr[var_c51d9e2a_g_num],
                    var_c51d9e2a_s_arr[var_c51d9e2a_i_num]
                );
            var_c51d9e2a_a_num = var_c51d9e2a_temp_num;
        }

        var_c51d9e2a_a0_num += var_c51d9e2a_a_num;
        var_c51d9e2a_b0_num += var_c51d9e2a_b_num;
        var_c51d9e2a_c0_num += var_c51d9e2a_c_num;
        var_c51d9e2a_d0_num += var_c51d9e2a_d_num;
    }

    std::vector<unsigned char> var_c51d9e2a_output_arr;
    uint32_t var_c51d9e2a_words_arr[4] = {
        var_c51d9e2a_a0_num,
        var_c51d9e2a_b0_num,
        var_c51d9e2a_c0_num,
        var_c51d9e2a_d0_num
    };

    for (int var_c51d9e2a_i_num = 0; var_c51d9e2a_i_num < 4; var_c51d9e2a_i_num++) {
        var_c51d9e2a_output_arr.push_back(static_cast<unsigned char>(var_c51d9e2a_words_arr[var_c51d9e2a_i_num] & 0xFF));
        var_c51d9e2a_output_arr.push_back(static_cast<unsigned char>((var_c51d9e2a_words_arr[var_c51d9e2a_i_num] >> 8) & 0xFF));
        var_c51d9e2a_output_arr.push_back(static_cast<unsigned char>((var_c51d9e2a_words_arr[var_c51d9e2a_i_num] >> 16) & 0xFF));
        var_c51d9e2a_output_arr.push_back(static_cast<unsigned char>((var_c51d9e2a_words_arr[var_c51d9e2a_i_num] >> 24) & 0xFF));
    }

    return var_c51d9e2a_output_arr;
}

static std::vector<unsigned char> fun_c51d9e2a_sha1_i1778964258_v0_1(
    std::vector<unsigned char> var_c51d9e2a_input_data_arr
) {
    uint32_t var_c51d9e2a_h0_num = 0x67452301;
    uint32_t var_c51d9e2a_h1_num = 0xefcdab89;
    uint32_t var_c51d9e2a_h2_num = 0x98badcfe;
    uint32_t var_c51d9e2a_h3_num = 0x10325476;
    uint32_t var_c51d9e2a_h4_num = 0xc3d2e1f0;

    uint64_t var_c51d9e2a_bit_length_num =
        static_cast<uint64_t>(var_c51d9e2a_input_data_arr.size()) * 8;

    var_c51d9e2a_input_data_arr.push_back(0x80);

    while ((var_c51d9e2a_input_data_arr.size() % 64) != 56) {
        var_c51d9e2a_input_data_arr.push_back(0x00);
    }

    for (int var_c51d9e2a_i_num = 7; var_c51d9e2a_i_num >= 0; var_c51d9e2a_i_num--) {
        var_c51d9e2a_input_data_arr.push_back(
            static_cast<unsigned char>((var_c51d9e2a_bit_length_num >> (var_c51d9e2a_i_num * 8)) & 0xFF)
        );
    }

    for (size_t var_c51d9e2a_chunk_num = 0; var_c51d9e2a_chunk_num < var_c51d9e2a_input_data_arr.size(); var_c51d9e2a_chunk_num += 64) {
        uint32_t var_c51d9e2a_w_arr[80];

        for (int var_c51d9e2a_i_num = 0; var_c51d9e2a_i_num < 16; var_c51d9e2a_i_num++) {
            size_t var_c51d9e2a_j_num = var_c51d9e2a_chunk_num + var_c51d9e2a_i_num * 4;

            var_c51d9e2a_w_arr[var_c51d9e2a_i_num] =
                (static_cast<uint32_t>(var_c51d9e2a_input_data_arr[var_c51d9e2a_j_num]) << 24) |
                (static_cast<uint32_t>(var_c51d9e2a_input_data_arr[var_c51d9e2a_j_num + 1]) << 16) |
                (static_cast<uint32_t>(var_c51d9e2a_input_data_arr[var_c51d9e2a_j_num + 2]) << 8) |
                static_cast<uint32_t>(var_c51d9e2a_input_data_arr[var_c51d9e2a_j_num + 3]);
        }

        for (int var_c51d9e2a_i_num = 16; var_c51d9e2a_i_num < 80; var_c51d9e2a_i_num++) {
            var_c51d9e2a_w_arr[var_c51d9e2a_i_num] =
                fun_c51d9e2a_rotate_left_32_i1778964258_v0_1(
                    var_c51d9e2a_w_arr[var_c51d9e2a_i_num - 3] ^
                    var_c51d9e2a_w_arr[var_c51d9e2a_i_num - 8] ^
                    var_c51d9e2a_w_arr[var_c51d9e2a_i_num - 14] ^
                    var_c51d9e2a_w_arr[var_c51d9e2a_i_num - 16],
                    1
                );
        }

        uint32_t var_c51d9e2a_a_num = var_c51d9e2a_h0_num;
        uint32_t var_c51d9e2a_b_num = var_c51d9e2a_h1_num;
        uint32_t var_c51d9e2a_c_num = var_c51d9e2a_h2_num;
        uint32_t var_c51d9e2a_d_num = var_c51d9e2a_h3_num;
        uint32_t var_c51d9e2a_e_num = var_c51d9e2a_h4_num;

        for (int var_c51d9e2a_i_num = 0; var_c51d9e2a_i_num < 80; var_c51d9e2a_i_num++) {
            uint32_t var_c51d9e2a_f_num = 0;
            uint32_t var_c51d9e2a_k_num = 0;

            if (var_c51d9e2a_i_num < 20) {
                var_c51d9e2a_f_num = (var_c51d9e2a_b_num & var_c51d9e2a_c_num) | ((~var_c51d9e2a_b_num) & var_c51d9e2a_d_num);
                var_c51d9e2a_k_num = 0x5a827999;
            }
            else if (var_c51d9e2a_i_num < 40) {
                var_c51d9e2a_f_num = var_c51d9e2a_b_num ^ var_c51d9e2a_c_num ^ var_c51d9e2a_d_num;
                var_c51d9e2a_k_num = 0x6ed9eba1;
            }
            else if (var_c51d9e2a_i_num < 60) {
                var_c51d9e2a_f_num =
                    (var_c51d9e2a_b_num & var_c51d9e2a_c_num) |
                    (var_c51d9e2a_b_num & var_c51d9e2a_d_num) |
                    (var_c51d9e2a_c_num & var_c51d9e2a_d_num);
                var_c51d9e2a_k_num = 0x8f1bbcdc;
            }
            else {
                var_c51d9e2a_f_num = var_c51d9e2a_b_num ^ var_c51d9e2a_c_num ^ var_c51d9e2a_d_num;
                var_c51d9e2a_k_num = 0xca62c1d6;
            }

            uint32_t var_c51d9e2a_temp_num =
                fun_c51d9e2a_rotate_left_32_i1778964258_v0_1(var_c51d9e2a_a_num, 5) +
                var_c51d9e2a_f_num +
                var_c51d9e2a_e_num +
                var_c51d9e2a_k_num +
                var_c51d9e2a_w_arr[var_c51d9e2a_i_num];

            var_c51d9e2a_e_num = var_c51d9e2a_d_num;
            var_c51d9e2a_d_num = var_c51d9e2a_c_num;
            var_c51d9e2a_c_num = fun_c51d9e2a_rotate_left_32_i1778964258_v0_1(var_c51d9e2a_b_num, 30);
            var_c51d9e2a_b_num = var_c51d9e2a_a_num;
            var_c51d9e2a_a_num = var_c51d9e2a_temp_num;
        }

        var_c51d9e2a_h0_num += var_c51d9e2a_a_num;
        var_c51d9e2a_h1_num += var_c51d9e2a_b_num;
        var_c51d9e2a_h2_num += var_c51d9e2a_c_num;
        var_c51d9e2a_h3_num += var_c51d9e2a_d_num;
        var_c51d9e2a_h4_num += var_c51d9e2a_e_num;
    }

    std::vector<unsigned char> var_c51d9e2a_output_arr;
    uint32_t var_c51d9e2a_words_arr[5] = {
        var_c51d9e2a_h0_num,
        var_c51d9e2a_h1_num,
        var_c51d9e2a_h2_num,
        var_c51d9e2a_h3_num,
        var_c51d9e2a_h4_num
    };

    for (int var_c51d9e2a_i_num = 0; var_c51d9e2a_i_num < 5; var_c51d9e2a_i_num++) {
        var_c51d9e2a_output_arr.push_back(static_cast<unsigned char>((var_c51d9e2a_words_arr[var_c51d9e2a_i_num] >> 24) & 0xFF));
        var_c51d9e2a_output_arr.push_back(static_cast<unsigned char>((var_c51d9e2a_words_arr[var_c51d9e2a_i_num] >> 16) & 0xFF));
        var_c51d9e2a_output_arr.push_back(static_cast<unsigned char>((var_c51d9e2a_words_arr[var_c51d9e2a_i_num] >> 8) & 0xFF));
        var_c51d9e2a_output_arr.push_back(static_cast<unsigned char>(var_c51d9e2a_words_arr[var_c51d9e2a_i_num] & 0xFF));
    }

    return var_c51d9e2a_output_arr;
}

static void fun_c51d9e2a_print_usage_i1778964258_v0_1() {
    std::cerr
        << "Usage:\n"
        << "  ritcheyandai_hashing_tool_i1778964258_v0.1 "
        << "[--algorithm md5|sha1] "
        << "[--mode raw|hexadecimal] "
        << "[--string \"text\" | --source file] "
        << "[--destination file]\n";
}

int main(int argc, char* argv[]) {
    std::string var_c51d9e2a_algorithm_str = "md5";
    std::string var_c51d9e2a_mode_str = "hexadecimal";
    std::string var_c51d9e2a_input_string_str;
    std::string var_c51d9e2a_source_path_str;
    std::string var_c51d9e2a_destination_path_str;

    bool var_c51d9e2a_has_string_boo = false;
    bool var_c51d9e2a_has_source_boo = false;

    for (int var_c51d9e2a_argument_index_num = 1; var_c51d9e2a_argument_index_num < argc; var_c51d9e2a_argument_index_num++) {
        std::string var_c51d9e2a_current_argument_str = argv[var_c51d9e2a_argument_index_num];

        if (var_c51d9e2a_current_argument_str == "--algorithm" && var_c51d9e2a_argument_index_num + 1 < argc) {
            var_c51d9e2a_argument_index_num++;
            var_c51d9e2a_algorithm_str = argv[var_c51d9e2a_argument_index_num];
        }
        else if (var_c51d9e2a_current_argument_str == "--mode" && var_c51d9e2a_argument_index_num + 1 < argc) {
            var_c51d9e2a_argument_index_num++;
            var_c51d9e2a_mode_str = argv[var_c51d9e2a_argument_index_num];
        }
        else if (var_c51d9e2a_current_argument_str == "--string" && var_c51d9e2a_argument_index_num + 1 < argc) {
            var_c51d9e2a_argument_index_num++;
            var_c51d9e2a_input_string_str = argv[var_c51d9e2a_argument_index_num];
            var_c51d9e2a_has_string_boo = true;
        }
        else if (var_c51d9e2a_current_argument_str == "--source" && var_c51d9e2a_argument_index_num + 1 < argc) {
            var_c51d9e2a_argument_index_num++;
            var_c51d9e2a_source_path_str = argv[var_c51d9e2a_argument_index_num];
            var_c51d9e2a_has_source_boo = true;
        }
        else if (var_c51d9e2a_current_argument_str == "--destination" && var_c51d9e2a_argument_index_num + 1 < argc) {
            var_c51d9e2a_argument_index_num++;
            var_c51d9e2a_destination_path_str = argv[var_c51d9e2a_argument_index_num];
        }
        else {
            fun_c51d9e2a_print_usage_i1778964258_v0_1();
            return 1;
        }
    }

    if (var_c51d9e2a_has_string_boo && var_c51d9e2a_has_source_boo) {
        std::cerr << "Error: Use only one input source.\n";
        return 1;
    }

    if (var_c51d9e2a_mode_str == "hexidecimal") {
        var_c51d9e2a_mode_str = "hexadecimal";
    }

    if (var_c51d9e2a_mode_str != "raw" && var_c51d9e2a_mode_str != "hexadecimal") {
        std::cerr << "Error: Mode must be raw or hexadecimal.\n";
        return 1;
    }

    std::vector<unsigned char> var_c51d9e2a_input_data_arr;

    if (var_c51d9e2a_has_string_boo) {
        var_c51d9e2a_input_data_arr.assign(
            var_c51d9e2a_input_string_str.begin(),
            var_c51d9e2a_input_string_str.end()
        );
    }
    else if (var_c51d9e2a_has_source_boo) {
        bool var_c51d9e2a_file_read_success_boo =
            fun_c51d9e2a_read_file_binary_i1778964258_v0_1(
                var_c51d9e2a_source_path_str,
                var_c51d9e2a_input_data_arr
            );

        if (!var_c51d9e2a_file_read_success_boo) {
            std::cerr << "Error: Could not read source file.\n";
            return 1;
        }
    }
    else {
        var_c51d9e2a_input_data_arr =
            fun_c51d9e2a_read_stdin_binary_i1778964258_v0_1();
    }

    std::vector<unsigned char> var_c51d9e2a_checksum_arr;

    if (var_c51d9e2a_algorithm_str == "md5") {
        var_c51d9e2a_checksum_arr =
            fun_c51d9e2a_md5_i1778964258_v0_1(
                var_c51d9e2a_input_data_arr
            );
    }
    else if (var_c51d9e2a_algorithm_str == "sha1") {
        var_c51d9e2a_checksum_arr =
            fun_c51d9e2a_sha1_i1778964258_v0_1(
                var_c51d9e2a_input_data_arr
            );
    }
    else {
        std::cerr << "Error: Algorithm must be md5 or sha1.\n";
        return 1;
    }

    if (var_c51d9e2a_destination_path_str.empty()) {
        if (var_c51d9e2a_mode_str == "raw") {
            std::cout.write(
                reinterpret_cast<const char*>(var_c51d9e2a_checksum_arr.data()),
                var_c51d9e2a_checksum_arr.size()
            );
        }
        else {
            std::cout
                << fun_c51d9e2a_convert_to_hex_i1778964258_v0_1(
                    var_c51d9e2a_checksum_arr
                )
                << "\n";
        }
    }
    else {
        std::ofstream var_c51d9e2a_output_file_obj(
            var_c51d9e2a_destination_path_str,
            std::ios::binary
        );

        if (!var_c51d9e2a_output_file_obj) {
            std::cerr << "Error: Could not open destination file.\n";
            return 1;
        }

        if (var_c51d9e2a_mode_str == "raw") {
            var_c51d9e2a_output_file_obj.write(
                reinterpret_cast<const char*>(var_c51d9e2a_checksum_arr.data()),
                var_c51d9e2a_checksum_arr.size()
            );
        }
        else {
            var_c51d9e2a_output_file_obj
                << fun_c51d9e2a_convert_to_hex_i1778964258_v0_1(
                    var_c51d9e2a_checksum_arr
                )
                << "\n";
        }
    }

    return 0;
}