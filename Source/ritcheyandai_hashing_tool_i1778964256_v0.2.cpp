#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Note
// This version implements SHA-3, rather than importing from dependencies, so there could be issues with the implementation that cause incorrect checksums.
// Compile
// g++ 'ritcheyandai_hashing_tool_i1778964256_v0.2.cpp' -o 'ritcheyandai_hashing_tool_i1778964256_v0.2'
// Use
// echo -n "hello" | ./ritcheyandai_hashing_tool_i1778964256_v0.2 --sha3 256

static const uint64_t var_a13f92bc_round_constants_arr[24] = {
    0x0000000000000001ULL, 0x0000000000008082ULL,
    0x800000000000808aULL, 0x8000000080008000ULL,
    0x000000000000808bULL, 0x0000000080000001ULL,
    0x8000000080008081ULL, 0x8000000000008009ULL,
    0x000000000000008aULL, 0x0000000000000088ULL,
    0x0000000080008009ULL, 0x000000008000000aULL,
    0x000000008000808bULL, 0x800000000000008bULL,
    0x8000000000008089ULL, 0x8000000000008003ULL,
    0x8000000000008002ULL, 0x8000000000000080ULL,
    0x000000000000800aULL, 0x800000008000000aULL,
    0x8000000080008081ULL, 0x8000000000008080ULL,
    0x0000000080000001ULL, 0x8000000080008008ULL
};

static const int var_a13f92bc_rotation_offsets_arr[25] = {
     0,  1, 62, 28, 27,
    36, 44,  6, 55, 20,
     3, 10, 43, 25, 39,
    41, 45, 15, 21,  8,
    18,  2, 61, 56, 14
};

static uint64_t fun_a13f92bc_rotate_left_i1778964256_v0_1(
    uint64_t var_a13f92bc_value_num,
    int var_a13f92bc_shift_num
) {
    if (var_a13f92bc_shift_num == 0) {
        return var_a13f92bc_value_num;
    }

    return (
        var_a13f92bc_value_num << var_a13f92bc_shift_num
    ) | (
        var_a13f92bc_value_num >> (64 - var_a13f92bc_shift_num)
    );
}

static void fun_a13f92bc_keccak_permute_i1778964256_v0_1(
    uint64_t var_a13f92bc_state_arr[25]
) {
    for (int var_a13f92bc_round_num = 0;
         var_a13f92bc_round_num < 24;
         var_a13f92bc_round_num++) {

        uint64_t var_a13f92bc_c_arr[5];
        uint64_t var_a13f92bc_d_arr[5];
        uint64_t var_a13f92bc_b_arr[25];

        for (int var_a13f92bc_x_num = 0;
             var_a13f92bc_x_num < 5;
             var_a13f92bc_x_num++) {

            var_a13f92bc_c_arr[var_a13f92bc_x_num] =
                var_a13f92bc_state_arr[var_a13f92bc_x_num] ^
                var_a13f92bc_state_arr[var_a13f92bc_x_num + 5] ^
                var_a13f92bc_state_arr[var_a13f92bc_x_num + 10] ^
                var_a13f92bc_state_arr[var_a13f92bc_x_num + 15] ^
                var_a13f92bc_state_arr[var_a13f92bc_x_num + 20];
        }

        for (int var_a13f92bc_x_num = 0;
             var_a13f92bc_x_num < 5;
             var_a13f92bc_x_num++) {

            var_a13f92bc_d_arr[var_a13f92bc_x_num] =
                var_a13f92bc_c_arr[(var_a13f92bc_x_num + 4) % 5] ^
                fun_a13f92bc_rotate_left_i1778964256_v0_1(
                    var_a13f92bc_c_arr[(var_a13f92bc_x_num + 1) % 5],
                    1
                );
        }

        for (int var_a13f92bc_x_num = 0;
             var_a13f92bc_x_num < 5;
             var_a13f92bc_x_num++) {

            for (int var_a13f92bc_y_num = 0;
                 var_a13f92bc_y_num < 5;
                 var_a13f92bc_y_num++) {

                var_a13f92bc_state_arr[
                    var_a13f92bc_x_num + 5 * var_a13f92bc_y_num
                ] ^= var_a13f92bc_d_arr[var_a13f92bc_x_num];
            }
        }

        for (int var_a13f92bc_x_num = 0;
             var_a13f92bc_x_num < 5;
             var_a13f92bc_x_num++) {

            for (int var_a13f92bc_y_num = 0;
                 var_a13f92bc_y_num < 5;
                 var_a13f92bc_y_num++) {

                int var_a13f92bc_source_index_num =
                    var_a13f92bc_x_num + 5 * var_a13f92bc_y_num;

                int var_a13f92bc_destination_x_num =
                    var_a13f92bc_y_num;

                int var_a13f92bc_destination_y_num =
                    (2 * var_a13f92bc_x_num + 3 * var_a13f92bc_y_num) % 5;

                int var_a13f92bc_destination_index_num =
                    var_a13f92bc_destination_x_num +
                    5 * var_a13f92bc_destination_y_num;

                var_a13f92bc_b_arr[var_a13f92bc_destination_index_num] =
                    fun_a13f92bc_rotate_left_i1778964256_v0_1(
                        var_a13f92bc_state_arr[var_a13f92bc_source_index_num],
                        var_a13f92bc_rotation_offsets_arr[
                            var_a13f92bc_source_index_num
                        ]
                    );
            }
        }

        for (int var_a13f92bc_x_num = 0;
             var_a13f92bc_x_num < 5;
             var_a13f92bc_x_num++) {

            for (int var_a13f92bc_y_num = 0;
                 var_a13f92bc_y_num < 5;
                 var_a13f92bc_y_num++) {

                var_a13f92bc_state_arr[
                    var_a13f92bc_x_num + 5 * var_a13f92bc_y_num
                ] =
                    var_a13f92bc_b_arr[
                        var_a13f92bc_x_num + 5 * var_a13f92bc_y_num
                    ] ^
                    (
                        ~var_a13f92bc_b_arr[
                            ((var_a13f92bc_x_num + 1) % 5) +
                            5 * var_a13f92bc_y_num
                        ]
                        &
                        var_a13f92bc_b_arr[
                            ((var_a13f92bc_x_num + 2) % 5) +
                            5 * var_a13f92bc_y_num
                        ]
                    );
            }
        }

        var_a13f92bc_state_arr[0] ^=
            var_a13f92bc_round_constants_arr[var_a13f92bc_round_num];
    }
}

static bool fun_a13f92bc_read_file_binary_i1778964256_v0_1(
    const std::string& var_a13f92bc_source_path_str,
    std::vector<unsigned char>& var_a13f92bc_output_data_arr
) {
    std::ifstream var_a13f92bc_file_obj(
        var_a13f92bc_source_path_str,
        std::ios::binary
    );

    if (!var_a13f92bc_file_obj) {
        return false;
    }

    var_a13f92bc_output_data_arr.assign(
        std::istreambuf_iterator<char>(var_a13f92bc_file_obj),
        std::istreambuf_iterator<char>()
    );

    return true;
}

static std::vector<unsigned char>
fun_a13f92bc_read_stdin_binary_i1778964256_v0_1() {
    return std::vector<unsigned char>(
        std::istreambuf_iterator<char>(std::cin),
        std::istreambuf_iterator<char>()
    );
}

static bool fun_a13f92bc_get_sha3_settings_i1778964256_v0_1(
    const std::string& var_a13f92bc_sha3_bits_str,
    size_t& var_a13f92bc_rate_bytes_num,
    size_t& var_a13f92bc_output_bytes_num
) {
    if (var_a13f92bc_sha3_bits_str == "224") {
        var_a13f92bc_rate_bytes_num = 144;
        var_a13f92bc_output_bytes_num = 28;
        return true;
    }

    if (var_a13f92bc_sha3_bits_str == "256") {
        var_a13f92bc_rate_bytes_num = 136;
        var_a13f92bc_output_bytes_num = 32;
        return true;
    }

    if (var_a13f92bc_sha3_bits_str == "384") {
        var_a13f92bc_rate_bytes_num = 104;
        var_a13f92bc_output_bytes_num = 48;
        return true;
    }

    if (var_a13f92bc_sha3_bits_str == "512") {
        var_a13f92bc_rate_bytes_num = 72;
        var_a13f92bc_output_bytes_num = 64;
        return true;
    }

    return false;
}

static std::vector<unsigned char> fun_a13f92bc_sha3_hash_i1778964256_v0_1(
    const std::vector<unsigned char>& var_a13f92bc_input_data_arr,
    size_t var_a13f92bc_rate_bytes_num,
    size_t var_a13f92bc_output_bytes_num
) {
    uint64_t var_a13f92bc_state_arr[25] = {0};

    size_t var_a13f92bc_input_offset_num = 0;

    while (
        var_a13f92bc_input_offset_num + var_a13f92bc_rate_bytes_num
        <= var_a13f92bc_input_data_arr.size()
    ) {
        for (size_t var_a13f92bc_i_num = 0;
             var_a13f92bc_i_num < var_a13f92bc_rate_bytes_num;
             var_a13f92bc_i_num++) {

            size_t var_a13f92bc_lane_index_num =
                var_a13f92bc_i_num / 8;

            size_t var_a13f92bc_lane_shift_num =
                (var_a13f92bc_i_num % 8) * 8;

            var_a13f92bc_state_arr[var_a13f92bc_lane_index_num] ^=
                static_cast<uint64_t>(
                    var_a13f92bc_input_data_arr[
                        var_a13f92bc_input_offset_num +
                        var_a13f92bc_i_num
                    ]
                ) << var_a13f92bc_lane_shift_num;
        }

        fun_a13f92bc_keccak_permute_i1778964256_v0_1(
            var_a13f92bc_state_arr
        );

        var_a13f92bc_input_offset_num += var_a13f92bc_rate_bytes_num;
    }

    std::vector<unsigned char> var_a13f92bc_final_block_arr(
        var_a13f92bc_rate_bytes_num,
        0
    );

    size_t var_a13f92bc_remaining_bytes_num =
        var_a13f92bc_input_data_arr.size() - var_a13f92bc_input_offset_num;

    for (size_t var_a13f92bc_i_num = 0;
         var_a13f92bc_i_num < var_a13f92bc_remaining_bytes_num;
         var_a13f92bc_i_num++) {

        var_a13f92bc_final_block_arr[var_a13f92bc_i_num] =
            var_a13f92bc_input_data_arr[
                var_a13f92bc_input_offset_num + var_a13f92bc_i_num
            ];
    }

    var_a13f92bc_final_block_arr[var_a13f92bc_remaining_bytes_num] ^= 0x06;
    var_a13f92bc_final_block_arr[var_a13f92bc_rate_bytes_num - 1] ^= 0x80;

    for (size_t var_a13f92bc_i_num = 0;
         var_a13f92bc_i_num < var_a13f92bc_rate_bytes_num;
         var_a13f92bc_i_num++) {

        size_t var_a13f92bc_lane_index_num =
            var_a13f92bc_i_num / 8;

        size_t var_a13f92bc_lane_shift_num =
            (var_a13f92bc_i_num % 8) * 8;

        var_a13f92bc_state_arr[var_a13f92bc_lane_index_num] ^=
            static_cast<uint64_t>(
                var_a13f92bc_final_block_arr[var_a13f92bc_i_num]
            ) << var_a13f92bc_lane_shift_num;
    }

    fun_a13f92bc_keccak_permute_i1778964256_v0_1(
        var_a13f92bc_state_arr
    );

    std::vector<unsigned char> var_a13f92bc_output_arr;

    while (var_a13f92bc_output_arr.size() < var_a13f92bc_output_bytes_num) {

        for (size_t var_a13f92bc_i_num = 0;
             var_a13f92bc_i_num < var_a13f92bc_rate_bytes_num;
             var_a13f92bc_i_num++) {

            if (var_a13f92bc_output_arr.size()
                >= var_a13f92bc_output_bytes_num) {

                break;
            }

            size_t var_a13f92bc_lane_index_num =
                var_a13f92bc_i_num / 8;

            size_t var_a13f92bc_lane_shift_num =
                (var_a13f92bc_i_num % 8) * 8;

            unsigned char var_a13f92bc_byte_num =
                static_cast<unsigned char>(
                    (
                        var_a13f92bc_state_arr[
                            var_a13f92bc_lane_index_num
                        ] >> var_a13f92bc_lane_shift_num
                    ) & 0xFF
                );

            var_a13f92bc_output_arr.push_back(var_a13f92bc_byte_num);
        }

        if (var_a13f92bc_output_arr.size() < var_a13f92bc_output_bytes_num) {
            fun_a13f92bc_keccak_permute_i1778964256_v0_1(
                var_a13f92bc_state_arr
            );
        }
    }

    return var_a13f92bc_output_arr;
}

static std::string fun_a13f92bc_convert_to_hex_i1778964256_v0_1(
    const std::vector<unsigned char>& var_a13f92bc_input_data_arr
) {
    const char* var_a13f92bc_hex_characters_str =
        "0123456789abcdef";

    std::string var_a13f92bc_output_hex_str;

    for (unsigned char var_a13f92bc_current_byte_num
         : var_a13f92bc_input_data_arr) {

        var_a13f92bc_output_hex_str.push_back(
            var_a13f92bc_hex_characters_str[
                (var_a13f92bc_current_byte_num >> 4) & 0x0F
            ]
        );

        var_a13f92bc_output_hex_str.push_back(
            var_a13f92bc_hex_characters_str[
                var_a13f92bc_current_byte_num & 0x0F
            ]
        );
    }

    return var_a13f92bc_output_hex_str;
}

static void fun_a13f92bc_print_usage_i1778964256_v0_1() {
    std::cerr
        << "Usage:\n"
        << "  ritcheyandai_hashing_tool_i1778964256_v0.2 "
        << "[--sha3 224|256|384|512] "
        << "[--mode raw|hexadecimal] "
        << "[--string \"text\" | --source file] "
        << "[--destination file]\n";
}

int main(int argc, char* argv[]) {
    std::string var_a13f92bc_sha3_bits_str = "256";
    std::string var_a13f92bc_mode_str = "hexadecimal";
    std::string var_a13f92bc_input_string_str;
    std::string var_a13f92bc_source_path_str;
    std::string var_a13f92bc_destination_path_str;

    bool var_a13f92bc_has_string_boo = false;
    bool var_a13f92bc_has_source_boo = false;

    for (int var_a13f92bc_argument_index_num = 1;
         var_a13f92bc_argument_index_num < argc;
         var_a13f92bc_argument_index_num++) {

        std::string var_a13f92bc_current_argument_str =
            argv[var_a13f92bc_argument_index_num];

        if (
            var_a13f92bc_current_argument_str == "--sha3"
            &&
            var_a13f92bc_argument_index_num + 1 < argc
        ) {
            var_a13f92bc_argument_index_num++;
            var_a13f92bc_sha3_bits_str =
                argv[var_a13f92bc_argument_index_num];
        }
        else if (
            var_a13f92bc_current_argument_str == "--mode"
            &&
            var_a13f92bc_argument_index_num + 1 < argc
        ) {
            var_a13f92bc_argument_index_num++;
            var_a13f92bc_mode_str =
                argv[var_a13f92bc_argument_index_num];
        }
        else if (
            var_a13f92bc_current_argument_str == "--string"
            &&
            var_a13f92bc_argument_index_num + 1 < argc
        ) {
            var_a13f92bc_argument_index_num++;
            var_a13f92bc_input_string_str =
                argv[var_a13f92bc_argument_index_num];

            var_a13f92bc_has_string_boo = true;
        }
        else if (
            var_a13f92bc_current_argument_str == "--source"
            &&
            var_a13f92bc_argument_index_num + 1 < argc
        ) {
            var_a13f92bc_argument_index_num++;
            var_a13f92bc_source_path_str =
                argv[var_a13f92bc_argument_index_num];

            var_a13f92bc_has_source_boo = true;
        }
        else if (
            var_a13f92bc_current_argument_str == "--destination"
            &&
            var_a13f92bc_argument_index_num + 1 < argc
        ) {
            var_a13f92bc_argument_index_num++;
            var_a13f92bc_destination_path_str =
                argv[var_a13f92bc_argument_index_num];
        }
        else {
            fun_a13f92bc_print_usage_i1778964256_v0_1();
            return 1;
        }
    }

    if (var_a13f92bc_has_string_boo && var_a13f92bc_has_source_boo) {
        std::cerr << "Error: Use only one input source.\n";
        return 1;
    }

    if (var_a13f92bc_mode_str == "hexidecimal") {
        var_a13f92bc_mode_str = "hexadecimal";
    }

    if (
        var_a13f92bc_mode_str != "raw"
        &&
        var_a13f92bc_mode_str != "hexadecimal"
    ) {
        std::cerr << "Error: Mode must be raw or hexadecimal.\n";
        return 1;
    }

    size_t var_a13f92bc_rate_bytes_num = 0;
    size_t var_a13f92bc_output_bytes_num = 0;

    bool var_a13f92bc_settings_success_boo =
        fun_a13f92bc_get_sha3_settings_i1778964256_v0_1(
            var_a13f92bc_sha3_bits_str,
            var_a13f92bc_rate_bytes_num,
            var_a13f92bc_output_bytes_num
        );

    if (!var_a13f92bc_settings_success_boo) {
        std::cerr << "Error: SHA3 size must be 224, 256, 384, or 512.\n";
        return 1;
    }

    std::vector<unsigned char> var_a13f92bc_input_data_arr;

    if (var_a13f92bc_has_string_boo) {
        var_a13f92bc_input_data_arr.assign(
            var_a13f92bc_input_string_str.begin(),
            var_a13f92bc_input_string_str.end()
        );
    }
    else if (var_a13f92bc_has_source_boo) {
        bool var_a13f92bc_file_read_success_boo =
            fun_a13f92bc_read_file_binary_i1778964256_v0_1(
                var_a13f92bc_source_path_str,
                var_a13f92bc_input_data_arr
            );

        if (!var_a13f92bc_file_read_success_boo) {
            std::cerr << "Error: Could not read source file.\n";
            return 1;
        }
    }
    else {
        var_a13f92bc_input_data_arr =
            fun_a13f92bc_read_stdin_binary_i1778964256_v0_1();
    }

    std::vector<unsigned char> var_a13f92bc_checksum_arr =
        fun_a13f92bc_sha3_hash_i1778964256_v0_1(
            var_a13f92bc_input_data_arr,
            var_a13f92bc_rate_bytes_num,
            var_a13f92bc_output_bytes_num
        );

    if (var_a13f92bc_destination_path_str.empty()) {
        if (var_a13f92bc_mode_str == "raw") {
            std::cout.write(
                reinterpret_cast<const char*>(
                    var_a13f92bc_checksum_arr.data()
                ),
                var_a13f92bc_checksum_arr.size()
            );
        }
        else {
            std::cout
                << fun_a13f92bc_convert_to_hex_i1778964256_v0_1(
                    var_a13f92bc_checksum_arr
                )
                << "\n";
        }
    }
    else {
        std::ofstream var_a13f92bc_output_file_obj(
            var_a13f92bc_destination_path_str,
            std::ios::binary
        );

        if (!var_a13f92bc_output_file_obj) {
            std::cerr << "Error: Could not open destination file.\n";
            return 1;
        }

        if (var_a13f92bc_mode_str == "raw") {
            var_a13f92bc_output_file_obj.write(
                reinterpret_cast<const char*>(
                    var_a13f92bc_checksum_arr.data()
                ),
                var_a13f92bc_checksum_arr.size()
            );
        }
        else {
            var_a13f92bc_output_file_obj
                << fun_a13f92bc_convert_to_hex_i1778964256_v0_1(
                    var_a13f92bc_checksum_arr
                )
                << "\n";
        }
    }

    return 0;
}