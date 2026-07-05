// ritcheyandai_list_items_i298384_v0.1.cpp
// Compile:
// sudo apt update
// sudo apt install libssl-dev
// g++ -std=c++17 ritcheyandai_list_items_i298384_v0.1.cpp -o ritcheyandai_list_items_i298384_v0.1 -lssl -lcrypto

#include <openssl/evp.h>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct struct_e16a0092_item_obj {
    fs::path var_e16a0092_path_obj;
    std::string var_e16a0092_type_str;
    std::string var_e16a0092_directory_level_str;
};

int fun_e16a0092_sort_char_rank_i1776011660_v1(char var_e16a0092_char_uns) {
    unsigned char var_e16a0092_unsigned_char_uns = static_cast<unsigned char>(var_e16a0092_char_uns);

    if (std::isdigit(var_e16a0092_unsigned_char_uns)) {
        return 1;
    }

    if (std::isalpha(var_e16a0092_unsigned_char_uns)) {
        return 2;
    }

    return 0;
}

bool fun_e16a0092_special_path_compare_i1776011661_v1(const struct_e16a0092_item_obj& var_e16a0092_a_obj, const struct_e16a0092_item_obj& var_e16a0092_b_obj) {
    std::string var_e16a0092_a_str = var_e16a0092_a_obj.var_e16a0092_path_obj.string();
    std::string var_e16a0092_b_str = var_e16a0092_b_obj.var_e16a0092_path_obj.string();

    size_t var_e16a0092_max_num = std::max(var_e16a0092_a_str.size(), var_e16a0092_b_str.size());

    for (size_t var_e16a0092_i_num = 0; var_e16a0092_i_num < var_e16a0092_max_num; var_e16a0092_i_num++) {
        char var_e16a0092_a_char_uns = ' ';
        char var_e16a0092_b_char_uns = ' ';

        if (var_e16a0092_i_num < var_e16a0092_a_str.size()) {
            var_e16a0092_a_char_uns = var_e16a0092_a_str[var_e16a0092_i_num];
        }

        if (var_e16a0092_i_num < var_e16a0092_b_str.size()) {
            var_e16a0092_b_char_uns = var_e16a0092_b_str[var_e16a0092_i_num];
        }

        int var_e16a0092_a_rank_num = fun_e16a0092_sort_char_rank_i1776011660_v1(var_e16a0092_a_char_uns);
        int var_e16a0092_b_rank_num = fun_e16a0092_sort_char_rank_i1776011660_v1(var_e16a0092_b_char_uns);

        if (var_e16a0092_a_rank_num != var_e16a0092_b_rank_num) {
            return var_e16a0092_a_rank_num < var_e16a0092_b_rank_num;
        }

        if (var_e16a0092_a_char_uns != var_e16a0092_b_char_uns) {
            return var_e16a0092_a_char_uns < var_e16a0092_b_char_uns;
        }
    }

    return false;
}

std::string fun_e16a0092_md5_from_bytes_i1776011657_v2(const unsigned char* var_e16a0092_data_uns, size_t var_e16a0092_size_num) {
    unsigned char var_e16a0092_hash_arr[EVP_MAX_MD_SIZE];
    unsigned int var_e16a0092_hash_len_num = 0;

    EVP_MD_CTX* var_e16a0092_ctx_obj = EVP_MD_CTX_new();

    if (var_e16a0092_ctx_obj == nullptr) {
        return "";
    }

    EVP_DigestInit_ex(var_e16a0092_ctx_obj, EVP_md5(), nullptr);
    EVP_DigestUpdate(var_e16a0092_ctx_obj, var_e16a0092_data_uns, var_e16a0092_size_num);
    EVP_DigestFinal_ex(var_e16a0092_ctx_obj, var_e16a0092_hash_arr, &var_e16a0092_hash_len_num);
    EVP_MD_CTX_free(var_e16a0092_ctx_obj);

    std::ostringstream var_e16a0092_output_obj;

    for (unsigned int var_e16a0092_i_num = 0; var_e16a0092_i_num < var_e16a0092_hash_len_num; var_e16a0092_i_num++) {
        var_e16a0092_output_obj << std::hex << std::setw(2) << std::setfill('0') << (int)var_e16a0092_hash_arr[var_e16a0092_i_num];
    }

    return var_e16a0092_output_obj.str();
}

std::string fun_e16a0092_md5_from_string_i1776011658_v2(const std::string& var_e16a0092_text_str) {
    return fun_e16a0092_md5_from_bytes_i1776011657_v2(
        reinterpret_cast<const unsigned char*>(var_e16a0092_text_str.data()),
        var_e16a0092_text_str.size()
    );
}

std::string fun_e16a0092_md5_from_file_i1776011659_v2(const fs::path& var_e16a0092_path_obj) {
    std::ifstream var_e16a0092_file_obj(var_e16a0092_path_obj, std::ios::binary);

    if (!var_e16a0092_file_obj) {
        return fun_e16a0092_md5_from_string_i1776011658_v2("unreadable:" + var_e16a0092_path_obj.string());
    }

    unsigned char var_e16a0092_hash_arr[EVP_MAX_MD_SIZE];
    unsigned int var_e16a0092_hash_len_num = 0;

    EVP_MD_CTX* var_e16a0092_ctx_obj = EVP_MD_CTX_new();

    if (var_e16a0092_ctx_obj == nullptr) {
        return "";
    }

    EVP_DigestInit_ex(var_e16a0092_ctx_obj, EVP_md5(), nullptr);

    char var_e16a0092_buffer_arr[8192];

    while (var_e16a0092_file_obj.good()) {
        var_e16a0092_file_obj.read(var_e16a0092_buffer_arr, sizeof(var_e16a0092_buffer_arr));
        std::streamsize var_e16a0092_bytes_read_num = var_e16a0092_file_obj.gcount();

        if (var_e16a0092_bytes_read_num > 0) {
            EVP_DigestUpdate(var_e16a0092_ctx_obj, var_e16a0092_buffer_arr, var_e16a0092_bytes_read_num);
        }
    }

    EVP_DigestFinal_ex(var_e16a0092_ctx_obj, var_e16a0092_hash_arr, &var_e16a0092_hash_len_num);
    EVP_MD_CTX_free(var_e16a0092_ctx_obj);

    std::ostringstream var_e16a0092_output_obj;

    for (unsigned int var_e16a0092_i_num = 0; var_e16a0092_i_num < var_e16a0092_hash_len_num; var_e16a0092_i_num++) {
        var_e16a0092_output_obj << std::hex << std::setw(2) << std::setfill('0') << (int)var_e16a0092_hash_arr[var_e16a0092_i_num];
    }

    return var_e16a0092_output_obj.str();
}

bool fun_e16a0092_destination_inside_source_i1776011662_v1(const fs::path& var_e16a0092_source_path_obj, const fs::path& var_e16a0092_destination_path_obj) {
    std::error_code var_e16a0092_error_obj;

    fs::path var_e16a0092_source_check_obj = fs::weakly_canonical(var_e16a0092_source_path_obj, var_e16a0092_error_obj);

    if (var_e16a0092_error_obj) {
        return true;
    }

    fs::path var_e16a0092_destination_check_obj = fs::weakly_canonical(var_e16a0092_destination_path_obj, var_e16a0092_error_obj);

    if (var_e16a0092_error_obj) {
        var_e16a0092_destination_check_obj = fs::absolute(var_e16a0092_destination_path_obj, var_e16a0092_error_obj);
    }

    auto var_e16a0092_source_it_obj = var_e16a0092_source_check_obj.begin();
    auto var_e16a0092_destination_it_obj = var_e16a0092_destination_check_obj.begin();

    for (; var_e16a0092_source_it_obj != var_e16a0092_source_check_obj.end(); ++var_e16a0092_source_it_obj, ++var_e16a0092_destination_it_obj) {
        if (var_e16a0092_destination_it_obj == var_e16a0092_destination_check_obj.end()) {
            return false;
        }

        if (*var_e16a0092_source_it_obj != *var_e16a0092_destination_it_obj) {
            return false;
        }
    }

    return true;
}

int main(int argc, char* argv[]) {
    std::string var_e16a0092_source_str;
    std::string var_e16a0092_destination_str;
    std::string var_e16a0092_delimiter_id_str;

    for (int var_e16a0092_i_num = 1; var_e16a0092_i_num < argc; var_e16a0092_i_num++) {
        std::string var_e16a0092_arg_str = argv[var_e16a0092_i_num];

        if (var_e16a0092_arg_str == "--source" && var_e16a0092_i_num + 1 < argc) {
            var_e16a0092_source_str = argv[++var_e16a0092_i_num];
        } else if (var_e16a0092_arg_str == "--destination" && var_e16a0092_i_num + 1 < argc) {
            var_e16a0092_destination_str = argv[++var_e16a0092_i_num];
        } else if (var_e16a0092_arg_str == "--delimiter-id" && var_e16a0092_i_num + 1 < argc) {
            var_e16a0092_delimiter_id_str = argv[++var_e16a0092_i_num];
        } else {
            std::cerr << "Unknown or incomplete argument: " << var_e16a0092_arg_str << "\n";
            return 1;
        }
    }

    if (var_e16a0092_source_str.empty()) {
        std::cerr << "Error: --source is required.\n";
        return 1;
    }

    std::error_code var_e16a0092_error_obj;

    fs::path var_e16a0092_source_path_obj = fs::weakly_canonical(fs::absolute(var_e16a0092_source_str), var_e16a0092_error_obj);

    if (var_e16a0092_error_obj || !fs::exists(var_e16a0092_source_path_obj, var_e16a0092_error_obj) || !fs::is_directory(var_e16a0092_source_path_obj, var_e16a0092_error_obj)) {
        std::cerr << "Error: source must be an existing directory.\n";
        return 1;
    }

    fs::path var_e16a0092_destination_path_obj;

    if (!var_e16a0092_destination_str.empty()) {
        var_e16a0092_destination_path_obj = fs::absolute(var_e16a0092_destination_str, var_e16a0092_error_obj);

        if (var_e16a0092_error_obj) {
            std::cerr << "Error: could not resolve destination path.\n";
            return 1;
        }

        if (fun_e16a0092_destination_inside_source_i1776011662_v1(var_e16a0092_source_path_obj, var_e16a0092_destination_path_obj)) {
            std::cerr << "Error: destination cannot be inside the source directory.\n";
            return 1;
        }
    }

    std::string var_e16a0092_delimiter_str = "|";

    if (!var_e16a0092_delimiter_id_str.empty()) {
        var_e16a0092_delimiter_str = "|" + var_e16a0092_delimiter_id_str + "|";
    }

    std::vector<struct_e16a0092_item_obj> var_e16a0092_items_arr;

    fs::recursive_directory_iterator var_e16a0092_iterator_obj(
        var_e16a0092_source_path_obj,
        fs::directory_options::skip_permission_denied,
        var_e16a0092_error_obj
    );

    fs::recursive_directory_iterator var_e16a0092_end_obj;

    while (var_e16a0092_iterator_obj != var_e16a0092_end_obj) {
        if (var_e16a0092_error_obj) {
            var_e16a0092_error_obj.clear();
            var_e16a0092_iterator_obj.increment(var_e16a0092_error_obj);
            continue;
        }

        fs::directory_entry var_e16a0092_entry_obj = *var_e16a0092_iterator_obj;
        fs::path var_e16a0092_item_path_obj = fs::absolute(var_e16a0092_entry_obj.path(), var_e16a0092_error_obj);

        if (!var_e16a0092_error_obj) {
            std::string var_e16a0092_type_str = "special";

            if (var_e16a0092_entry_obj.is_regular_file(var_e16a0092_error_obj) && !var_e16a0092_error_obj) {
                var_e16a0092_type_str = "file";
            } else {
                var_e16a0092_error_obj.clear();

                if (var_e16a0092_entry_obj.is_directory(var_e16a0092_error_obj) && !var_e16a0092_error_obj) {
                    var_e16a0092_type_str = "folder";
                }
            }

            var_e16a0092_error_obj.clear();

            std::string var_e16a0092_directory_level_str = "Sub Directory";

            if (var_e16a0092_item_path_obj.parent_path() == var_e16a0092_source_path_obj) {
                var_e16a0092_directory_level_str = "Source Directory";
            }

            struct_e16a0092_item_obj var_e16a0092_item_obj;
            var_e16a0092_item_obj.var_e16a0092_path_obj = var_e16a0092_item_path_obj;
            var_e16a0092_item_obj.var_e16a0092_type_str = var_e16a0092_type_str;
            var_e16a0092_item_obj.var_e16a0092_directory_level_str = var_e16a0092_directory_level_str;

            var_e16a0092_items_arr.push_back(var_e16a0092_item_obj);
        }

        var_e16a0092_error_obj.clear();
        var_e16a0092_iterator_obj.increment(var_e16a0092_error_obj);
    }

    std::sort(
        var_e16a0092_items_arr.begin(),
        var_e16a0092_items_arr.end(),
        fun_e16a0092_special_path_compare_i1776011661_v1
    );

    std::ofstream var_e16a0092_destination_file_obj;
    std::ostream* var_e16a0092_output_obj = &std::cout;

    if (!var_e16a0092_destination_str.empty()) {
        var_e16a0092_destination_file_obj.open(var_e16a0092_destination_path_obj);

        if (!var_e16a0092_destination_file_obj) {
            std::cerr << "Error: could not open destination file.\n";
            return 1;
        }

        var_e16a0092_output_obj = &var_e16a0092_destination_file_obj;
    }

    for (const auto& var_e16a0092_item_obj : var_e16a0092_items_arr) {
        std::string var_e16a0092_checksum_str;

        if (var_e16a0092_item_obj.var_e16a0092_type_str == "file") {
            var_e16a0092_checksum_str = fun_e16a0092_md5_from_file_i1776011659_v2(var_e16a0092_item_obj.var_e16a0092_path_obj);
        } else {
            var_e16a0092_checksum_str = fun_e16a0092_md5_from_string_i1776011658_v2(var_e16a0092_item_obj.var_e16a0092_path_obj.string());
        }

        *var_e16a0092_output_obj
            << var_e16a0092_checksum_str << var_e16a0092_delimiter_str
            << var_e16a0092_item_obj.var_e16a0092_path_obj.string() << var_e16a0092_delimiter_str
            << var_e16a0092_item_obj.var_e16a0092_type_str << var_e16a0092_delimiter_str
            << var_e16a0092_item_obj.var_e16a0092_directory_level_str
            << "\n";
    }

    return 0;
}