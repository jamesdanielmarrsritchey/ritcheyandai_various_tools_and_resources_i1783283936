#include <openssl/evp.h>

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Compile
// sudo apt update
// sudo apt install libssl-dev
// g++ ritcheyandai_hashing_tool_i1778964256_v0.1.cpp -o ritcheyandai_hashing_tool_i1778964256_v0.1 -lcrypto
// Use
// ./ritcheyandai_hashing_tool_i1778964256_v0.1 --string "hello" --sha3 256

static void fun_a13f92bc_print_usage_i1778964256_v0_1() {
    std::cerr
        << "Usage:\n"
        << "  ritcheyandai_hashing_tool_i1778964256_v0.1 "
        << "[--sha3 224|256|384|512] "
        << "[--mode raw|hexadecimal] "
        << "[--string \"text\" | --source file] "
        << "[--destination file]\n";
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

static const EVP_MD*
fun_a13f92bc_get_sha3_algorithm_i1778964256_v0_1(
    const std::string& var_a13f92bc_sha3_bits_str
) {
    if (var_a13f92bc_sha3_bits_str == "224") {
        return EVP_sha3_224();
    }

    if (var_a13f92bc_sha3_bits_str == "256") {
        return EVP_sha3_256();
    }

    if (var_a13f92bc_sha3_bits_str == "384") {
        return EVP_sha3_384();
    }

    if (var_a13f92bc_sha3_bits_str == "512") {
        return EVP_sha3_512();
    }

    return nullptr;
}

static bool fun_a13f92bc_sha3_hash_i1778964256_v0_1(
    const std::vector<unsigned char>& var_a13f92bc_input_data_arr,
    const EVP_MD* var_a13f92bc_algorithm_uns,
    std::vector<unsigned char>& var_a13f92bc_output_checksum_arr
) {
    EVP_MD_CTX* var_a13f92bc_context_obj = EVP_MD_CTX_new();

    if (var_a13f92bc_context_obj == nullptr) {
        return false;
    }

    unsigned char var_a13f92bc_digest_arr[EVP_MAX_MD_SIZE];
    unsigned int var_a13f92bc_digest_length_num = 0;

    bool var_a13f92bc_success_boo =
        EVP_DigestInit_ex(
            var_a13f92bc_context_obj,
            var_a13f92bc_algorithm_uns,
            nullptr
        ) == 1
        &&
        EVP_DigestUpdate(
            var_a13f92bc_context_obj,
            var_a13f92bc_input_data_arr.data(),
            var_a13f92bc_input_data_arr.size()
        ) == 1
        &&
        EVP_DigestFinal_ex(
            var_a13f92bc_context_obj,
            var_a13f92bc_digest_arr,
            &var_a13f92bc_digest_length_num
        ) == 1;

    EVP_MD_CTX_free(var_a13f92bc_context_obj);

    if (!var_a13f92bc_success_boo) {
        return false;
    }

    var_a13f92bc_output_checksum_arr.assign(
        var_a13f92bc_digest_arr,
        var_a13f92bc_digest_arr + var_a13f92bc_digest_length_num
    );

    return true;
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
            var_a13f92bc_sha3_bits_str =
                argv[++var_a13f92bc_argument_index_num];
        }
        else if (
            var_a13f92bc_current_argument_str == "--mode"
            &&
            var_a13f92bc_argument_index_num + 1 < argc
        ) {
            var_a13f92bc_mode_str =
                argv[++var_a13f92bc_argument_index_num];
        }
        else if (
            var_a13f92bc_current_argument_str == "--string"
            &&
            var_a13f92bc_argument_index_num + 1 < argc
        ) {
            var_a13f92bc_input_string_str =
                argv[++var_a13f92bc_argument_index_num];

            var_a13f92bc_has_string_boo = true;
        }
        else if (
            var_a13f92bc_current_argument_str == "--source"
            &&
            var_a13f92bc_argument_index_num + 1 < argc
        ) {
            var_a13f92bc_source_path_str =
                argv[++var_a13f92bc_argument_index_num];

            var_a13f92bc_has_source_boo = true;
        }
        else if (
            var_a13f92bc_current_argument_str == "--destination"
            &&
            var_a13f92bc_argument_index_num + 1 < argc
        ) {
            var_a13f92bc_destination_path_str =
                argv[++var_a13f92bc_argument_index_num];
        }
        else {
            fun_a13f92bc_print_usage_i1778964256_v0_1();
            return 1;
        }
    }

    if (
        var_a13f92bc_has_string_boo
        &&
        var_a13f92bc_has_source_boo
    ) {
        std::cerr
            << "Error: Use only one input source.\n";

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
        std::cerr
            << "Error: Mode must be raw or hexadecimal.\n";

        return 1;
    }

    const EVP_MD* var_a13f92bc_algorithm_uns =
        fun_a13f92bc_get_sha3_algorithm_i1778964256_v0_1(
            var_a13f92bc_sha3_bits_str
        );

    if (var_a13f92bc_algorithm_uns == nullptr) {
        std::cerr
            << "Error: SHA3 size must be 224, 256, 384, or 512.\n";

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
            std::cerr
                << "Error: Could not read source file.\n";

            return 1;
        }
    }
    else {

        var_a13f92bc_input_data_arr =
            fun_a13f92bc_read_stdin_binary_i1778964256_v0_1();
    }

    std::vector<unsigned char> var_a13f92bc_checksum_arr;

    bool var_a13f92bc_hash_success_boo =
        fun_a13f92bc_sha3_hash_i1778964256_v0_1(
            var_a13f92bc_input_data_arr,
            var_a13f92bc_algorithm_uns,
            var_a13f92bc_checksum_arr
        );

    if (!var_a13f92bc_hash_success_boo) {
        std::cerr
            << "Error: SHA3 hashing failed.\n";

        return 1;
    }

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
            std::cerr
                << "Error: Could not open destination file.\n";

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