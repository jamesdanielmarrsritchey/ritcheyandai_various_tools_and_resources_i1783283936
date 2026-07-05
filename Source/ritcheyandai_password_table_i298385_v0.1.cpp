// ritcheyandai_password_table_i298385_v0.1.cpp
//
// Compile:
// sudo apt update
// sudo apt install libboost-all-dev
// g++ -std=c++17 -O2 ritcheyandai_password_table_i298385_v0.1.cpp -o ritcheyandai_password_table_i298385_v0-1
//
// Example:
// ./ritcheyandai_password_table_i298385_v0-1 \
//   --master-key "ExamplePassword123!" \
//   --extra-tables 3 \
//   --destination output.md

#include <boost/multiprecision/cpp_int.hpp>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using boost::multiprecision::cpp_int;

std::string fun_a71f09c2_default_printable_characters_i298385_v1() {
    std::string var_a71f09c2_characters_str = "";

    for (int var_a71f09c2_code_num = 32; var_a71f09c2_code_num <= 126; var_a71f09c2_code_num++) {
        var_a71f09c2_characters_str += static_cast<char>(var_a71f09c2_code_num);
    }

    return var_a71f09c2_characters_str;
}

std::string fun_a71f09c2_unique_characters_i298385_v1(std::string var_a71f09c2_input_str) {
    std::string var_a71f09c2_output_str = "";

    for (char var_a71f09c2_character_uns : var_a71f09c2_input_str) {
        if (var_a71f09c2_output_str.find(var_a71f09c2_character_uns) == std::string::npos) {
            var_a71f09c2_output_str += var_a71f09c2_character_uns;
        }
    }

    return var_a71f09c2_output_str;
}

bool fun_a71f09c2_table_characters_are_valid_i298385_v1(std::string var_a71f09c2_table_characters_str) {
    bool var_a71f09c2_has_lowercase_boo = false;
    bool var_a71f09c2_has_uppercase_boo = false;
    bool var_a71f09c2_has_number_boo = false;
    bool var_a71f09c2_has_special_boo = false;

    for (char var_a71f09c2_character_uns : var_a71f09c2_table_characters_str) {
        unsigned char var_a71f09c2_unsigned_character_uns = static_cast<unsigned char>(var_a71f09c2_character_uns);

        if (std::islower(var_a71f09c2_unsigned_character_uns)) {
            var_a71f09c2_has_lowercase_boo = true;
        } else if (std::isupper(var_a71f09c2_unsigned_character_uns)) {
            var_a71f09c2_has_uppercase_boo = true;
        } else if (std::isdigit(var_a71f09c2_unsigned_character_uns)) {
            var_a71f09c2_has_number_boo = true;
        } else {
            var_a71f09c2_has_special_boo = true;
        }
    }

    return var_a71f09c2_has_lowercase_boo &&
           var_a71f09c2_has_uppercase_boo &&
           var_a71f09c2_has_number_boo &&
           var_a71f09c2_has_special_boo;
}

cpp_int fun_a71f09c2_calculate_decrement_workload_i298385_v1(
    std::string var_a71f09c2_master_key_str,
    std::string var_a71f09c2_master_key_characters_str
) {
    cpp_int var_a71f09c2_base_num = var_a71f09c2_master_key_characters_str.size();
    cpp_int var_a71f09c2_workload_num = 0;
    cpp_int var_a71f09c2_power_num = 1;

    for (size_t var_a71f09c2_length_num = 1; var_a71f09c2_length_num < var_a71f09c2_master_key_str.size(); var_a71f09c2_length_num++) {
        var_a71f09c2_workload_num += var_a71f09c2_power_num * var_a71f09c2_base_num;
        var_a71f09c2_power_num *= var_a71f09c2_base_num;
    }

    cpp_int var_a71f09c2_value_num = 0;

    for (char var_a71f09c2_character_uns : var_a71f09c2_master_key_str) {
        size_t var_a71f09c2_position_num = var_a71f09c2_master_key_characters_str.find(var_a71f09c2_character_uns);

        if (var_a71f09c2_position_num == std::string::npos) {
            var_a71f09c2_position_num = 0;
        }

        var_a71f09c2_value_num *= var_a71f09c2_base_num;
        var_a71f09c2_value_num += var_a71f09c2_position_num;
    }

    if (var_a71f09c2_master_key_str != "") {
        var_a71f09c2_workload_num += var_a71f09c2_value_num + 1;
    }

    return var_a71f09c2_workload_num;
}

std::string fun_a71f09c2_string_from_increment_count_i298385_v1(
    cpp_int var_a71f09c2_increment_count_num,
    std::string var_a71f09c2_table_characters_str
) {
    if (var_a71f09c2_increment_count_num == 0) {
        return "";
    }

    cpp_int var_a71f09c2_base_num = var_a71f09c2_table_characters_str.size();
    cpp_int var_a71f09c2_remaining_num = var_a71f09c2_increment_count_num;
    cpp_int var_a71f09c2_strings_at_length_num = var_a71f09c2_base_num;
    int var_a71f09c2_length_num = 1;

    while (var_a71f09c2_remaining_num > var_a71f09c2_strings_at_length_num) {
        var_a71f09c2_remaining_num -= var_a71f09c2_strings_at_length_num;
        var_a71f09c2_strings_at_length_num *= var_a71f09c2_base_num;
        var_a71f09c2_length_num++;
    }

    cpp_int var_a71f09c2_value_num = var_a71f09c2_remaining_num - 1;
    std::string var_a71f09c2_output_str(var_a71f09c2_length_num, var_a71f09c2_table_characters_str[0]);

    for (int var_a71f09c2_index_num = var_a71f09c2_length_num - 1; var_a71f09c2_index_num >= 0; var_a71f09c2_index_num--) {
        cpp_int var_a71f09c2_digit_num = var_a71f09c2_value_num % var_a71f09c2_base_num;
        var_a71f09c2_value_num /= var_a71f09c2_base_num;
        var_a71f09c2_output_str[var_a71f09c2_index_num] = var_a71f09c2_table_characters_str[static_cast<size_t>(var_a71f09c2_digit_num)];
    }

    return var_a71f09c2_output_str;
}

bool fun_a71f09c2_section_is_valid_i298385_v1(std::string var_a71f09c2_section_str) {
    bool var_a71f09c2_has_uppercase_boo = false;
    bool var_a71f09c2_has_number_boo = false;
    bool var_a71f09c2_has_special_boo = false;

    if (var_a71f09c2_section_str.size() != 4) {
        return false;
    }

    if (!std::islower(static_cast<unsigned char>(var_a71f09c2_section_str[0]))) {
        return false;
    }

    for (char var_a71f09c2_character_uns : var_a71f09c2_section_str) {
        unsigned char var_a71f09c2_unsigned_character_uns = static_cast<unsigned char>(var_a71f09c2_character_uns);

        if (std::isupper(var_a71f09c2_unsigned_character_uns)) {
            var_a71f09c2_has_uppercase_boo = true;
        } else if (std::isdigit(var_a71f09c2_unsigned_character_uns)) {
            var_a71f09c2_has_number_boo = true;
        } else if (!std::islower(var_a71f09c2_unsigned_character_uns)) {
            var_a71f09c2_has_special_boo = true;
        }
    }

    return var_a71f09c2_has_uppercase_boo &&
           var_a71f09c2_has_number_boo &&
           var_a71f09c2_has_special_boo;
}

bool fun_a71f09c2_table_string_is_valid_i298385_v1(std::string var_a71f09c2_table_string_str) {
    for (size_t var_a71f09c2_index_num = 0; var_a71f09c2_index_num + 4 <= var_a71f09c2_table_string_str.size(); var_a71f09c2_index_num += 4) {
        if (!fun_a71f09c2_section_is_valid_i298385_v1(var_a71f09c2_table_string_str.substr(var_a71f09c2_index_num, 4))) {
            return false;
        }
    }

    return true;
}

void fun_a71f09c2_write_markdown_table_i298385_v1(
    std::ofstream& var_a71f09c2_output_file_obj,
    std::string var_a71f09c2_title_str,
    std::string var_a71f09c2_table_string_str,
    cpp_int var_a71f09c2_additional_increments_num
) {
    std::string var_a71f09c2_alphabet_str = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    var_a71f09c2_output_file_obj << "## " << var_a71f09c2_title_str << "\n\n";
    var_a71f09c2_output_file_obj << "| Letter | Code |\n";
    var_a71f09c2_output_file_obj << "|---|---|\n";

    for (int var_a71f09c2_index_num = 0; var_a71f09c2_index_num < 26; var_a71f09c2_index_num++) {
        std::string var_a71f09c2_section_str = "";

        if ((var_a71f09c2_index_num * 4) + 4 <= static_cast<int>(var_a71f09c2_table_string_str.size())) {
            var_a71f09c2_section_str = var_a71f09c2_table_string_str.substr(var_a71f09c2_index_num * 4, 4);
        }

        var_a71f09c2_output_file_obj << "| " << var_a71f09c2_alphabet_str[var_a71f09c2_index_num] << " | `" << var_a71f09c2_section_str << "` |\n";
    }

    var_a71f09c2_output_file_obj << "\nAdditional increments after decrementing finished: " << var_a71f09c2_additional_increments_num << "\n\n";
}

int main(int var_a71f09c2_argument_count_num, char* var_a71f09c2_argument_values_arr[]) {
    std::string var_a71f09c2_master_key_str = "";
    std::string var_a71f09c2_master_key_characters_str = fun_a71f09c2_default_printable_characters_i298385_v1();
    std::string var_a71f09c2_table_characters_str = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@!#$&";
    std::string var_a71f09c2_destination_str = "";
    int var_a71f09c2_extra_tables_num = 0;

    for (int var_a71f09c2_index_num = 1; var_a71f09c2_index_num < var_a71f09c2_argument_count_num; var_a71f09c2_index_num++) {
        std::string var_a71f09c2_argument_str = var_a71f09c2_argument_values_arr[var_a71f09c2_index_num];

        if (var_a71f09c2_argument_str == "--master-key" && var_a71f09c2_index_num + 1 < var_a71f09c2_argument_count_num) {
            var_a71f09c2_master_key_str = var_a71f09c2_argument_values_arr[++var_a71f09c2_index_num];
        } else if (var_a71f09c2_argument_str == "--master-key-chars" && var_a71f09c2_index_num + 1 < var_a71f09c2_argument_count_num) {
            var_a71f09c2_master_key_characters_str = var_a71f09c2_argument_values_arr[++var_a71f09c2_index_num];
        } else if (var_a71f09c2_argument_str == "--table-chars" && var_a71f09c2_index_num + 1 < var_a71f09c2_argument_count_num) {
            var_a71f09c2_table_characters_str = var_a71f09c2_argument_values_arr[++var_a71f09c2_index_num];
        } else if (var_a71f09c2_argument_str == "--extra-tables" && var_a71f09c2_index_num + 1 < var_a71f09c2_argument_count_num) {
            var_a71f09c2_extra_tables_num = std::stoi(var_a71f09c2_argument_values_arr[++var_a71f09c2_index_num]);
        } else if (var_a71f09c2_argument_str == "--destination" && var_a71f09c2_index_num + 1 < var_a71f09c2_argument_count_num) {
            var_a71f09c2_destination_str = var_a71f09c2_argument_values_arr[++var_a71f09c2_index_num];
        }
    }

    var_a71f09c2_master_key_characters_str = fun_a71f09c2_unique_characters_i298385_v1(var_a71f09c2_master_key_characters_str);
    var_a71f09c2_table_characters_str = fun_a71f09c2_unique_characters_i298385_v1(var_a71f09c2_table_characters_str);

    if (var_a71f09c2_master_key_str == "" || var_a71f09c2_destination_str == "") {
        std::cerr << "Error: --master-key and --destination are required.\n";
        return 1;
    }

    if (var_a71f09c2_master_key_characters_str == "") {
        std::cerr << "Error: --master-key-chars cannot be empty.\n";
        return 1;
    }

    if (!fun_a71f09c2_table_characters_are_valid_i298385_v1(var_a71f09c2_table_characters_str)) {
        std::cerr << "Error: --table-chars must include at least one lowercase letter, uppercase letter, number, and special character.\n";
        return 1;
    }

    if (var_a71f09c2_extra_tables_num < 0) {
        std::cerr << "Error: --extra-tables cannot be negative.\n";
        return 1;
    }

    std::ofstream var_a71f09c2_output_file_obj(var_a71f09c2_destination_str);

    if (!var_a71f09c2_output_file_obj) {
        std::cerr << "Error: Could not open destination file.\n";
        return 1;
    }

    int var_a71f09c2_total_tables_num = var_a71f09c2_extra_tables_num + 1;

    for (int var_a71f09c2_table_index_num = 0; var_a71f09c2_table_index_num < var_a71f09c2_total_tables_num; var_a71f09c2_table_index_num++) {
        std::string var_a71f09c2_current_master_key_str = var_a71f09c2_master_key_str;

        if (var_a71f09c2_table_index_num > 0) {
            var_a71f09c2_current_master_key_str += std::to_string(var_a71f09c2_table_index_num);
        }

        cpp_int var_a71f09c2_increment_count_num = fun_a71f09c2_calculate_decrement_workload_i298385_v1(
            var_a71f09c2_current_master_key_str,
            var_a71f09c2_master_key_characters_str
        );

        cpp_int var_a71f09c2_additional_increments_num = 0;
        std::string var_a71f09c2_table_string_str = fun_a71f09c2_string_from_increment_count_i298385_v1(
            var_a71f09c2_increment_count_num,
            var_a71f09c2_table_characters_str
        );

        while (!fun_a71f09c2_table_string_is_valid_i298385_v1(var_a71f09c2_table_string_str)) {
            var_a71f09c2_increment_count_num++;
            var_a71f09c2_additional_increments_num++;

            var_a71f09c2_table_string_str = fun_a71f09c2_string_from_increment_count_i298385_v1(
                var_a71f09c2_increment_count_num,
                var_a71f09c2_table_characters_str
            );
        }

        std::string var_a71f09c2_title_str = "Main Table";

        if (var_a71f09c2_table_index_num > 0) {
            var_a71f09c2_title_str = "Extra Table " + std::to_string(var_a71f09c2_table_index_num);
        }

        fun_a71f09c2_write_markdown_table_i298385_v1(
            var_a71f09c2_output_file_obj,
            var_a71f09c2_title_str,
            var_a71f09c2_table_string_str,
            var_a71f09c2_additional_increments_num
        );
    }

    return 0;
}