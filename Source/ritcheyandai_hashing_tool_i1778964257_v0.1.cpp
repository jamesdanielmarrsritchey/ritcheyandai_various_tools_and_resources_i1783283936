#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Note
// This version implements SHA-2, rather than importing from dependencies, so there could be issues with the implementation that cause incorrect checksums.
// Compile
// g++ ritcheyandai_hashing_tool_i1778964257_v0.1.cpp -o ritcheyandai_hashing_tool_i1778964257_v0.1
// Use
// echo -n "hello" | ./ritcheyandai_hashing_tool_i1778964257_v0.1 --sha2 256

static uint32_t fun_b27c41a9_rotate_right_32_i1778964257_v0_1(uint32_t var_b27c41a9_value_num, uint32_t var_b27c41a9_shift_num) {
    return (var_b27c41a9_value_num >> var_b27c41a9_shift_num) | (var_b27c41a9_value_num << (32 - var_b27c41a9_shift_num));
}

static uint64_t fun_b27c41a9_rotate_right_64_i1778964257_v0_1(uint64_t var_b27c41a9_value_num, uint64_t var_b27c41a9_shift_num) {
    return (var_b27c41a9_value_num >> var_b27c41a9_shift_num) | (var_b27c41a9_value_num << (64 - var_b27c41a9_shift_num));
}

static bool fun_b27c41a9_read_file_binary_i1778964257_v0_1(
    const std::string& var_b27c41a9_source_path_str,
    std::vector<unsigned char>& var_b27c41a9_output_data_arr
) {
    std::ifstream var_b27c41a9_file_obj(var_b27c41a9_source_path_str, std::ios::binary);

    if (!var_b27c41a9_file_obj) {
        return false;
    }

    var_b27c41a9_output_data_arr.assign(
        std::istreambuf_iterator<char>(var_b27c41a9_file_obj),
        std::istreambuf_iterator<char>()
    );

    return true;
}

static std::vector<unsigned char> fun_b27c41a9_read_stdin_binary_i1778964257_v0_1() {
    return std::vector<unsigned char>(
        std::istreambuf_iterator<char>(std::cin),
        std::istreambuf_iterator<char>()
    );
}

static std::string fun_b27c41a9_convert_to_hex_i1778964257_v0_1(
    const std::vector<unsigned char>& var_b27c41a9_input_data_arr
) {
    const char* var_b27c41a9_hex_characters_str = "0123456789abcdef";
    std::string var_b27c41a9_output_hex_str;

    for (unsigned char var_b27c41a9_current_byte_num : var_b27c41a9_input_data_arr) {
        var_b27c41a9_output_hex_str.push_back(var_b27c41a9_hex_characters_str[(var_b27c41a9_current_byte_num >> 4) & 0x0F]);
        var_b27c41a9_output_hex_str.push_back(var_b27c41a9_hex_characters_str[var_b27c41a9_current_byte_num & 0x0F]);
    }

    return var_b27c41a9_output_hex_str;
}

static std::vector<unsigned char> fun_b27c41a9_sha256_i1778964257_v0_1(
    std::vector<unsigned char> var_b27c41a9_input_data_arr
) {
    static const uint32_t var_b27c41a9_k_arr[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
    };

    uint32_t var_b27c41a9_h_arr[8] = {
        0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
        0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19
    };

    uint64_t var_b27c41a9_bit_length_num = static_cast<uint64_t>(var_b27c41a9_input_data_arr.size()) * 8;

    var_b27c41a9_input_data_arr.push_back(0x80);

    while ((var_b27c41a9_input_data_arr.size() % 64) != 56) {
        var_b27c41a9_input_data_arr.push_back(0x00);
    }

    for (int var_b27c41a9_i_num = 7; var_b27c41a9_i_num >= 0; var_b27c41a9_i_num--) {
        var_b27c41a9_input_data_arr.push_back(static_cast<unsigned char>((var_b27c41a9_bit_length_num >> (var_b27c41a9_i_num * 8)) & 0xFF));
    }

    for (size_t var_b27c41a9_chunk_num = 0; var_b27c41a9_chunk_num < var_b27c41a9_input_data_arr.size(); var_b27c41a9_chunk_num += 64) {
        uint32_t var_b27c41a9_w_arr[64];

        for (int var_b27c41a9_i_num = 0; var_b27c41a9_i_num < 16; var_b27c41a9_i_num++) {
            size_t var_b27c41a9_j_num = var_b27c41a9_chunk_num + var_b27c41a9_i_num * 4;

            var_b27c41a9_w_arr[var_b27c41a9_i_num] =
                (static_cast<uint32_t>(var_b27c41a9_input_data_arr[var_b27c41a9_j_num]) << 24) |
                (static_cast<uint32_t>(var_b27c41a9_input_data_arr[var_b27c41a9_j_num + 1]) << 16) |
                (static_cast<uint32_t>(var_b27c41a9_input_data_arr[var_b27c41a9_j_num + 2]) << 8) |
                static_cast<uint32_t>(var_b27c41a9_input_data_arr[var_b27c41a9_j_num + 3]);
        }

        for (int var_b27c41a9_i_num = 16; var_b27c41a9_i_num < 64; var_b27c41a9_i_num++) {
            uint32_t var_b27c41a9_s0_num =
                fun_b27c41a9_rotate_right_32_i1778964257_v0_1(var_b27c41a9_w_arr[var_b27c41a9_i_num - 15], 7) ^
                fun_b27c41a9_rotate_right_32_i1778964257_v0_1(var_b27c41a9_w_arr[var_b27c41a9_i_num - 15], 18) ^
                (var_b27c41a9_w_arr[var_b27c41a9_i_num - 15] >> 3);

            uint32_t var_b27c41a9_s1_num =
                fun_b27c41a9_rotate_right_32_i1778964257_v0_1(var_b27c41a9_w_arr[var_b27c41a9_i_num - 2], 17) ^
                fun_b27c41a9_rotate_right_32_i1778964257_v0_1(var_b27c41a9_w_arr[var_b27c41a9_i_num - 2], 19) ^
                (var_b27c41a9_w_arr[var_b27c41a9_i_num - 2] >> 10);

            var_b27c41a9_w_arr[var_b27c41a9_i_num] =
                var_b27c41a9_w_arr[var_b27c41a9_i_num - 16] +
                var_b27c41a9_s0_num +
                var_b27c41a9_w_arr[var_b27c41a9_i_num - 7] +
                var_b27c41a9_s1_num;
        }

        uint32_t var_b27c41a9_a_num = var_b27c41a9_h_arr[0];
        uint32_t var_b27c41a9_b_num = var_b27c41a9_h_arr[1];
        uint32_t var_b27c41a9_c_num = var_b27c41a9_h_arr[2];
        uint32_t var_b27c41a9_d_num = var_b27c41a9_h_arr[3];
        uint32_t var_b27c41a9_e_num = var_b27c41a9_h_arr[4];
        uint32_t var_b27c41a9_f_num = var_b27c41a9_h_arr[5];
        uint32_t var_b27c41a9_g_num = var_b27c41a9_h_arr[6];
        uint32_t var_b27c41a9_h_num = var_b27c41a9_h_arr[7];

        for (int var_b27c41a9_i_num = 0; var_b27c41a9_i_num < 64; var_b27c41a9_i_num++) {
            uint32_t var_b27c41a9_s1_num =
                fun_b27c41a9_rotate_right_32_i1778964257_v0_1(var_b27c41a9_e_num, 6) ^
                fun_b27c41a9_rotate_right_32_i1778964257_v0_1(var_b27c41a9_e_num, 11) ^
                fun_b27c41a9_rotate_right_32_i1778964257_v0_1(var_b27c41a9_e_num, 25);

            uint32_t var_b27c41a9_ch_num =
                (var_b27c41a9_e_num & var_b27c41a9_f_num) ^
                ((~var_b27c41a9_e_num) & var_b27c41a9_g_num);

            uint32_t var_b27c41a9_temp1_num =
                var_b27c41a9_h_num +
                var_b27c41a9_s1_num +
                var_b27c41a9_ch_num +
                var_b27c41a9_k_arr[var_b27c41a9_i_num] +
                var_b27c41a9_w_arr[var_b27c41a9_i_num];

            uint32_t var_b27c41a9_s0_num =
                fun_b27c41a9_rotate_right_32_i1778964257_v0_1(var_b27c41a9_a_num, 2) ^
                fun_b27c41a9_rotate_right_32_i1778964257_v0_1(var_b27c41a9_a_num, 13) ^
                fun_b27c41a9_rotate_right_32_i1778964257_v0_1(var_b27c41a9_a_num, 22);

            uint32_t var_b27c41a9_maj_num =
                (var_b27c41a9_a_num & var_b27c41a9_b_num) ^
                (var_b27c41a9_a_num & var_b27c41a9_c_num) ^
                (var_b27c41a9_b_num & var_b27c41a9_c_num);

            uint32_t var_b27c41a9_temp2_num = var_b27c41a9_s0_num + var_b27c41a9_maj_num;

            var_b27c41a9_h_num = var_b27c41a9_g_num;
            var_b27c41a9_g_num = var_b27c41a9_f_num;
            var_b27c41a9_f_num = var_b27c41a9_e_num;
            var_b27c41a9_e_num = var_b27c41a9_d_num + var_b27c41a9_temp1_num;
            var_b27c41a9_d_num = var_b27c41a9_c_num;
            var_b27c41a9_c_num = var_b27c41a9_b_num;
            var_b27c41a9_b_num = var_b27c41a9_a_num;
            var_b27c41a9_a_num = var_b27c41a9_temp1_num + var_b27c41a9_temp2_num;
        }

        var_b27c41a9_h_arr[0] += var_b27c41a9_a_num;
        var_b27c41a9_h_arr[1] += var_b27c41a9_b_num;
        var_b27c41a9_h_arr[2] += var_b27c41a9_c_num;
        var_b27c41a9_h_arr[3] += var_b27c41a9_d_num;
        var_b27c41a9_h_arr[4] += var_b27c41a9_e_num;
        var_b27c41a9_h_arr[5] += var_b27c41a9_f_num;
        var_b27c41a9_h_arr[6] += var_b27c41a9_g_num;
        var_b27c41a9_h_arr[7] += var_b27c41a9_h_num;
    }

    std::vector<unsigned char> var_b27c41a9_output_arr;

    for (int var_b27c41a9_i_num = 0; var_b27c41a9_i_num < 8; var_b27c41a9_i_num++) {
        var_b27c41a9_output_arr.push_back(static_cast<unsigned char>((var_b27c41a9_h_arr[var_b27c41a9_i_num] >> 24) & 0xFF));
        var_b27c41a9_output_arr.push_back(static_cast<unsigned char>((var_b27c41a9_h_arr[var_b27c41a9_i_num] >> 16) & 0xFF));
        var_b27c41a9_output_arr.push_back(static_cast<unsigned char>((var_b27c41a9_h_arr[var_b27c41a9_i_num] >> 8) & 0xFF));
        var_b27c41a9_output_arr.push_back(static_cast<unsigned char>(var_b27c41a9_h_arr[var_b27c41a9_i_num] & 0xFF));
    }

    return var_b27c41a9_output_arr;
}

static std::vector<unsigned char> fun_b27c41a9_sha512_i1778964257_v0_1(
    std::vector<unsigned char> var_b27c41a9_input_data_arr
) {
    static const uint64_t var_b27c41a9_k_arr[80] = {
        0x428a2f98d728ae22ULL,0x7137449123ef65cdULL,0xb5c0fbcfec4d3b2fULL,0xe9b5dba58189dbbcULL,
        0x3956c25bf348b538ULL,0x59f111f1b605d019ULL,0x923f82a4af194f9bULL,0xab1c5ed5da6d8118ULL,
        0xd807aa98a3030242ULL,0x12835b0145706fbeULL,0x243185be4ee4b28cULL,0x550c7dc3d5ffb4e2ULL,
        0x72be5d74f27b896fULL,0x80deb1fe3b1696b1ULL,0x9bdc06a725c71235ULL,0xc19bf174cf692694ULL,
        0xe49b69c19ef14ad2ULL,0xefbe4786384f25e3ULL,0x0fc19dc68b8cd5b5ULL,0x240ca1cc77ac9c65ULL,
        0x2de92c6f592b0275ULL,0x4a7484aa6ea6e483ULL,0x5cb0a9dcbd41fbd4ULL,0x76f988da831153b5ULL,
        0x983e5152ee66dfabULL,0xa831c66d2db43210ULL,0xb00327c898fb213fULL,0xbf597fc7beef0ee4ULL,
        0xc6e00bf33da88fc2ULL,0xd5a79147930aa725ULL,0x06ca6351e003826fULL,0x142929670a0e6e70ULL,
        0x27b70a8546d22ffcULL,0x2e1b21385c26c926ULL,0x4d2c6dfc5ac42aedULL,0x53380d139d95b3dfULL,
        0x650a73548baf63deULL,0x766a0abb3c77b2a8ULL,0x81c2c92e47edaee6ULL,0x92722c851482353bULL,
        0xa2bfe8a14cf10364ULL,0xa81a664bbc423001ULL,0xc24b8b70d0f89791ULL,0xc76c51a30654be30ULL,
        0xd192e819d6ef5218ULL,0xd69906245565a910ULL,0xf40e35855771202aULL,0x106aa07032bbd1b8ULL,
        0x19a4c116b8d2d0c8ULL,0x1e376c085141ab53ULL,0x2748774cdf8eeb99ULL,0x34b0bcb5e19b48a8ULL,
        0x391c0cb3c5c95a63ULL,0x4ed8aa4ae3418acbULL,0x5b9cca4f7763e373ULL,0x682e6ff3d6b2b8a3ULL,
        0x748f82ee5defb2fcULL,0x78a5636f43172f60ULL,0x84c87814a1f0ab72ULL,0x8cc702081a6439ecULL,
        0x90befffa23631e28ULL,0xa4506cebde82bde9ULL,0xbef9a3f7b2c67915ULL,0xc67178f2e372532bULL,
        0xca273eceea26619cULL,0xd186b8c721c0c207ULL,0xeada7dd6cde0eb1eULL,0xf57d4f7fee6ed178ULL,
        0x06f067aa72176fbaULL,0x0a637dc5a2c898a6ULL,0x113f9804bef90daeULL,0x1b710b35131c471bULL,
        0x28db77f523047d84ULL,0x32caab7b40c72493ULL,0x3c9ebe0a15c9bebcULL,0x431d67c49c100d4cULL,
        0x4cc5d4becb3e42b6ULL,0x597f299cfc657e2aULL,0x5fcb6fab3ad6faecULL,0x6c44198c4a475817ULL
    };

    uint64_t var_b27c41a9_h_arr[8] = {
        0x6a09e667f3bcc908ULL,0xbb67ae8584caa73bULL,
        0x3c6ef372fe94f82bULL,0xa54ff53a5f1d36f1ULL,
        0x510e527fade682d1ULL,0x9b05688c2b3e6c1fULL,
        0x1f83d9abfb41bd6bULL,0x5be0cd19137e2179ULL
    };

    uint64_t var_b27c41a9_low_bit_length_num = static_cast<uint64_t>(var_b27c41a9_input_data_arr.size()) * 8;
    uint64_t var_b27c41a9_high_bit_length_num = 0;

    var_b27c41a9_input_data_arr.push_back(0x80);

    while ((var_b27c41a9_input_data_arr.size() % 128) != 112) {
        var_b27c41a9_input_data_arr.push_back(0x00);
    }

    for (int var_b27c41a9_i_num = 7; var_b27c41a9_i_num >= 0; var_b27c41a9_i_num--) {
        var_b27c41a9_input_data_arr.push_back(static_cast<unsigned char>((var_b27c41a9_high_bit_length_num >> (var_b27c41a9_i_num * 8)) & 0xFF));
    }

    for (int var_b27c41a9_i_num = 7; var_b27c41a9_i_num >= 0; var_b27c41a9_i_num--) {
        var_b27c41a9_input_data_arr.push_back(static_cast<unsigned char>((var_b27c41a9_low_bit_length_num >> (var_b27c41a9_i_num * 8)) & 0xFF));
    }

    for (size_t var_b27c41a9_chunk_num = 0; var_b27c41a9_chunk_num < var_b27c41a9_input_data_arr.size(); var_b27c41a9_chunk_num += 128) {
        uint64_t var_b27c41a9_w_arr[80];

        for (int var_b27c41a9_i_num = 0; var_b27c41a9_i_num < 16; var_b27c41a9_i_num++) {
            size_t var_b27c41a9_j_num = var_b27c41a9_chunk_num + var_b27c41a9_i_num * 8;

            var_b27c41a9_w_arr[var_b27c41a9_i_num] =
                (static_cast<uint64_t>(var_b27c41a9_input_data_arr[var_b27c41a9_j_num]) << 56) |
                (static_cast<uint64_t>(var_b27c41a9_input_data_arr[var_b27c41a9_j_num + 1]) << 48) |
                (static_cast<uint64_t>(var_b27c41a9_input_data_arr[var_b27c41a9_j_num + 2]) << 40) |
                (static_cast<uint64_t>(var_b27c41a9_input_data_arr[var_b27c41a9_j_num + 3]) << 32) |
                (static_cast<uint64_t>(var_b27c41a9_input_data_arr[var_b27c41a9_j_num + 4]) << 24) |
                (static_cast<uint64_t>(var_b27c41a9_input_data_arr[var_b27c41a9_j_num + 5]) << 16) |
                (static_cast<uint64_t>(var_b27c41a9_input_data_arr[var_b27c41a9_j_num + 6]) << 8) |
                static_cast<uint64_t>(var_b27c41a9_input_data_arr[var_b27c41a9_j_num + 7]);
        }

        for (int var_b27c41a9_i_num = 16; var_b27c41a9_i_num < 80; var_b27c41a9_i_num++) {
            uint64_t var_b27c41a9_s0_num =
                fun_b27c41a9_rotate_right_64_i1778964257_v0_1(var_b27c41a9_w_arr[var_b27c41a9_i_num - 15], 1) ^
                fun_b27c41a9_rotate_right_64_i1778964257_v0_1(var_b27c41a9_w_arr[var_b27c41a9_i_num - 15], 8) ^
                (var_b27c41a9_w_arr[var_b27c41a9_i_num - 15] >> 7);

            uint64_t var_b27c41a9_s1_num =
                fun_b27c41a9_rotate_right_64_i1778964257_v0_1(var_b27c41a9_w_arr[var_b27c41a9_i_num - 2], 19) ^
                fun_b27c41a9_rotate_right_64_i1778964257_v0_1(var_b27c41a9_w_arr[var_b27c41a9_i_num - 2], 61) ^
                (var_b27c41a9_w_arr[var_b27c41a9_i_num - 2] >> 6);

            var_b27c41a9_w_arr[var_b27c41a9_i_num] =
                var_b27c41a9_w_arr[var_b27c41a9_i_num - 16] +
                var_b27c41a9_s0_num +
                var_b27c41a9_w_arr[var_b27c41a9_i_num - 7] +
                var_b27c41a9_s1_num;
        }

        uint64_t var_b27c41a9_a_num = var_b27c41a9_h_arr[0];
        uint64_t var_b27c41a9_b_num = var_b27c41a9_h_arr[1];
        uint64_t var_b27c41a9_c_num = var_b27c41a9_h_arr[2];
        uint64_t var_b27c41a9_d_num = var_b27c41a9_h_arr[3];
        uint64_t var_b27c41a9_e_num = var_b27c41a9_h_arr[4];
        uint64_t var_b27c41a9_f_num = var_b27c41a9_h_arr[5];
        uint64_t var_b27c41a9_g_num = var_b27c41a9_h_arr[6];
        uint64_t var_b27c41a9_h_num = var_b27c41a9_h_arr[7];

        for (int var_b27c41a9_i_num = 0; var_b27c41a9_i_num < 80; var_b27c41a9_i_num++) {
            uint64_t var_b27c41a9_s1_num =
                fun_b27c41a9_rotate_right_64_i1778964257_v0_1(var_b27c41a9_e_num, 14) ^
                fun_b27c41a9_rotate_right_64_i1778964257_v0_1(var_b27c41a9_e_num, 18) ^
                fun_b27c41a9_rotate_right_64_i1778964257_v0_1(var_b27c41a9_e_num, 41);

            uint64_t var_b27c41a9_ch_num =
                (var_b27c41a9_e_num & var_b27c41a9_f_num) ^
                ((~var_b27c41a9_e_num) & var_b27c41a9_g_num);

            uint64_t var_b27c41a9_temp1_num =
                var_b27c41a9_h_num +
                var_b27c41a9_s1_num +
                var_b27c41a9_ch_num +
                var_b27c41a9_k_arr[var_b27c41a9_i_num] +
                var_b27c41a9_w_arr[var_b27c41a9_i_num];

            uint64_t var_b27c41a9_s0_num =
                fun_b27c41a9_rotate_right_64_i1778964257_v0_1(var_b27c41a9_a_num, 28) ^
                fun_b27c41a9_rotate_right_64_i1778964257_v0_1(var_b27c41a9_a_num, 34) ^
                fun_b27c41a9_rotate_right_64_i1778964257_v0_1(var_b27c41a9_a_num, 39);

            uint64_t var_b27c41a9_maj_num =
                (var_b27c41a9_a_num & var_b27c41a9_b_num) ^
                (var_b27c41a9_a_num & var_b27c41a9_c_num) ^
                (var_b27c41a9_b_num & var_b27c41a9_c_num);

            uint64_t var_b27c41a9_temp2_num = var_b27c41a9_s0_num + var_b27c41a9_maj_num;

            var_b27c41a9_h_num = var_b27c41a9_g_num;
            var_b27c41a9_g_num = var_b27c41a9_f_num;
            var_b27c41a9_f_num = var_b27c41a9_e_num;
            var_b27c41a9_e_num = var_b27c41a9_d_num + var_b27c41a9_temp1_num;
            var_b27c41a9_d_num = var_b27c41a9_c_num;
            var_b27c41a9_c_num = var_b27c41a9_b_num;
            var_b27c41a9_b_num = var_b27c41a9_a_num;
            var_b27c41a9_a_num = var_b27c41a9_temp1_num + var_b27c41a9_temp2_num;
        }

        var_b27c41a9_h_arr[0] += var_b27c41a9_a_num;
        var_b27c41a9_h_arr[1] += var_b27c41a9_b_num;
        var_b27c41a9_h_arr[2] += var_b27c41a9_c_num;
        var_b27c41a9_h_arr[3] += var_b27c41a9_d_num;
        var_b27c41a9_h_arr[4] += var_b27c41a9_e_num;
        var_b27c41a9_h_arr[5] += var_b27c41a9_f_num;
        var_b27c41a9_h_arr[6] += var_b27c41a9_g_num;
        var_b27c41a9_h_arr[7] += var_b27c41a9_h_num;
    }

    std::vector<unsigned char> var_b27c41a9_output_arr;

    for (int var_b27c41a9_i_num = 0; var_b27c41a9_i_num < 8; var_b27c41a9_i_num++) {
        var_b27c41a9_output_arr.push_back(static_cast<unsigned char>((var_b27c41a9_h_arr[var_b27c41a9_i_num] >> 56) & 0xFF));
        var_b27c41a9_output_arr.push_back(static_cast<unsigned char>((var_b27c41a9_h_arr[var_b27c41a9_i_num] >> 48) & 0xFF));
        var_b27c41a9_output_arr.push_back(static_cast<unsigned char>((var_b27c41a9_h_arr[var_b27c41a9_i_num] >> 40) & 0xFF));
        var_b27c41a9_output_arr.push_back(static_cast<unsigned char>((var_b27c41a9_h_arr[var_b27c41a9_i_num] >> 32) & 0xFF));
        var_b27c41a9_output_arr.push_back(static_cast<unsigned char>((var_b27c41a9_h_arr[var_b27c41a9_i_num] >> 24) & 0xFF));
        var_b27c41a9_output_arr.push_back(static_cast<unsigned char>((var_b27c41a9_h_arr[var_b27c41a9_i_num] >> 16) & 0xFF));
        var_b27c41a9_output_arr.push_back(static_cast<unsigned char>((var_b27c41a9_h_arr[var_b27c41a9_i_num] >> 8) & 0xFF));
        var_b27c41a9_output_arr.push_back(static_cast<unsigned char>(var_b27c41a9_h_arr[var_b27c41a9_i_num] & 0xFF));
    }

    return var_b27c41a9_output_arr;
}

static void fun_b27c41a9_print_usage_i1778964257_v0_1() {
    std::cerr
        << "Usage:\n"
        << "  ritcheyandai_hashing_tool_i1778964257_v0.1 "
        << "[--sha2 256|512] "
        << "[--mode raw|hexadecimal] "
        << "[--string \"text\" | --source file] "
        << "[--destination file]\n";
}

int main(int argc, char* argv[]) {
    std::string var_b27c41a9_sha2_bits_str = "256";
    std::string var_b27c41a9_mode_str = "hexadecimal";
    std::string var_b27c41a9_input_string_str;
    std::string var_b27c41a9_source_path_str;
    std::string var_b27c41a9_destination_path_str;

    bool var_b27c41a9_has_string_boo = false;
    bool var_b27c41a9_has_source_boo = false;

    for (int var_b27c41a9_argument_index_num = 1; var_b27c41a9_argument_index_num < argc; var_b27c41a9_argument_index_num++) {
        std::string var_b27c41a9_current_argument_str = argv[var_b27c41a9_argument_index_num];

        if (var_b27c41a9_current_argument_str == "--sha2" && var_b27c41a9_argument_index_num + 1 < argc) {
            var_b27c41a9_argument_index_num++;
            var_b27c41a9_sha2_bits_str = argv[var_b27c41a9_argument_index_num];
        }
        else if (var_b27c41a9_current_argument_str == "--mode" && var_b27c41a9_argument_index_num + 1 < argc) {
            var_b27c41a9_argument_index_num++;
            var_b27c41a9_mode_str = argv[var_b27c41a9_argument_index_num];
        }
        else if (var_b27c41a9_current_argument_str == "--string" && var_b27c41a9_argument_index_num + 1 < argc) {
            var_b27c41a9_argument_index_num++;
            var_b27c41a9_input_string_str = argv[var_b27c41a9_argument_index_num];
            var_b27c41a9_has_string_boo = true;
        }
        else if (var_b27c41a9_current_argument_str == "--source" && var_b27c41a9_argument_index_num + 1 < argc) {
            var_b27c41a9_argument_index_num++;
            var_b27c41a9_source_path_str = argv[var_b27c41a9_argument_index_num];
            var_b27c41a9_has_source_boo = true;
        }
        else if (var_b27c41a9_current_argument_str == "--destination" && var_b27c41a9_argument_index_num + 1 < argc) {
            var_b27c41a9_argument_index_num++;
            var_b27c41a9_destination_path_str = argv[var_b27c41a9_argument_index_num];
        }
        else {
            fun_b27c41a9_print_usage_i1778964257_v0_1();
            return 1;
        }
    }

    if (var_b27c41a9_has_string_boo && var_b27c41a9_has_source_boo) {
        std::cerr << "Error: Use only one input source.\n";
        return 1;
    }

    if (var_b27c41a9_mode_str == "hexidecimal") {
        var_b27c41a9_mode_str = "hexadecimal";
    }

    if (var_b27c41a9_mode_str != "raw" && var_b27c41a9_mode_str != "hexadecimal") {
        std::cerr << "Error: Mode must be raw or hexadecimal.\n";
        return 1;
    }

    std::vector<unsigned char> var_b27c41a9_input_data_arr;

    if (var_b27c41a9_has_string_boo) {
        var_b27c41a9_input_data_arr.assign(
            var_b27c41a9_input_string_str.begin(),
            var_b27c41a9_input_string_str.end()
        );
    }
    else if (var_b27c41a9_has_source_boo) {
        bool var_b27c41a9_file_read_success_boo =
            fun_b27c41a9_read_file_binary_i1778964257_v0_1(
                var_b27c41a9_source_path_str,
                var_b27c41a9_input_data_arr
            );

        if (!var_b27c41a9_file_read_success_boo) {
            std::cerr << "Error: Could not read source file.\n";
            return 1;
        }
    }
    else {
        var_b27c41a9_input_data_arr =
            fun_b27c41a9_read_stdin_binary_i1778964257_v0_1();
    }

    std::vector<unsigned char> var_b27c41a9_checksum_arr;

    if (var_b27c41a9_sha2_bits_str == "256") {
        var_b27c41a9_checksum_arr =
            fun_b27c41a9_sha256_i1778964257_v0_1(
                var_b27c41a9_input_data_arr
            );
    }
    else if (var_b27c41a9_sha2_bits_str == "512") {
        var_b27c41a9_checksum_arr =
            fun_b27c41a9_sha512_i1778964257_v0_1(
                var_b27c41a9_input_data_arr
            );
    }
    else {
        std::cerr << "Error: SHA2 size must be 256 or 512.\n";
        return 1;
    }

    if (var_b27c41a9_destination_path_str.empty()) {
        if (var_b27c41a9_mode_str == "raw") {
            std::cout.write(
                reinterpret_cast<const char*>(var_b27c41a9_checksum_arr.data()),
                var_b27c41a9_checksum_arr.size()
            );
        }
        else {
            std::cout
                << fun_b27c41a9_convert_to_hex_i1778964257_v0_1(
                    var_b27c41a9_checksum_arr
                )
                << "\n";
        }
    }
    else {
        std::ofstream var_b27c41a9_output_file_obj(
            var_b27c41a9_destination_path_str,
            std::ios::binary
        );

        if (!var_b27c41a9_output_file_obj) {
            std::cerr << "Error: Could not open destination file.\n";
            return 1;
        }

        if (var_b27c41a9_mode_str == "raw") {
            var_b27c41a9_output_file_obj.write(
                reinterpret_cast<const char*>(var_b27c41a9_checksum_arr.data()),
                var_b27c41a9_checksum_arr.size()
            );
        }
        else {
            var_b27c41a9_output_file_obj
                << fun_b27c41a9_convert_to_hex_i1778964257_v0_1(
                    var_b27c41a9_checksum_arr
                )
                << "\n";
        }
    }

    return 0;
}