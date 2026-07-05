/*
Compilation Instructions (Debian / Linux):

This program requires OpenSSL development libraries.

Install dependencies:
	sudo apt update
	sudo apt install build-essential libssl-dev

Compile:
	g++ -O2 -std=c++17 "ritchey&ai_brute_force_checksums_i1_v0.1.cpp" -lcrypto -o "ritchey&ai_brute_force_checksums"


Usage:

Required arguments:
	--sha256 <64 hex characters>
	--sha512 <128 hex characters>

Optional arguments:
	--minutes <number>
		- Time limit in minutes
		- 0 = no limit
		- If omitted, defaults to 1 minute


Examples:

Run with no starting point:
	"./ritchey&ai_brute_force_checksums" \
		--sha256 0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef \
		--sha512 0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef

Run with a 5 minute limit:
	"./ritchey&ai_brute_force_checksums" \
		--sha256 0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef \
		--sha512 0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef \
		--minutes 5

Run with starting point from stdin:
	printf 'abc' | "./ritchey&ai_brute_force_checksums" \
		--sha256 0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef \
		--sha512 0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef \
		--minutes 1


Behavior:

- If stdin is empty, the program starts from nothing (first generated value is "a")
- If stdin contains data, it is used as the starting base64 string
- The search begins from the next permutation after the starting value

Exit Codes:
	0 = Match found (decoded data written to stdout)
	1 = Invalid arguments or error
	2 = Time limit reached without finding a match


Notes:

- This is a brute-force search and may take extremely long for real checksum targets
- Output is raw binary written to stdout
- Redirect output to a file if needed, for example:
	"./ritchey&ai_brute_force_checksums" ... > output.bin
*/

#include <openssl/sha.h>

#include <chrono>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

std::string fun_e16a0092_read_stdin_all_i1776011659_v1() {
	std::ostringstream var_e16a0092_stdin_stream_obj;
	var_e16a0092_stdin_stream_obj << std::cin.rdbuf();
	return var_e16a0092_stdin_stream_obj.str();
}

bool fun_e16a0092_is_lower_hex_string_i1776011659_v1(const std::string& var_e16a0092_input_str, std::size_t var_e16a0092_required_length_num) {
	std::size_t var_e16a0092_position_num = 0;

	if (var_e16a0092_input_str.size() != var_e16a0092_required_length_num) {
		return false;
	}

	for (var_e16a0092_position_num = 0; var_e16a0092_position_num < var_e16a0092_input_str.size(); var_e16a0092_position_num++) {
		if (
			(var_e16a0092_input_str[var_e16a0092_position_num] >= '0' && var_e16a0092_input_str[var_e16a0092_position_num] <= '9') ||
			(var_e16a0092_input_str[var_e16a0092_position_num] >= 'a' && var_e16a0092_input_str[var_e16a0092_position_num] <= 'f')
		) {
			continue;
		}

		return false;
	}

	return true;
}

std::string fun_e16a0092_convert_to_lowercase_i1776011659_v1(const std::string& var_e16a0092_input_str) {
	std::string var_e16a0092_output_str = var_e16a0092_input_str;
	std::size_t var_e16a0092_position_num = 0;

	for (var_e16a0092_position_num = 0; var_e16a0092_position_num < var_e16a0092_output_str.size(); var_e16a0092_position_num++) {
		var_e16a0092_output_str[var_e16a0092_position_num] = static_cast<char>(std::tolower(static_cast<unsigned char>(var_e16a0092_output_str[var_e16a0092_position_num])));
	}

	return var_e16a0092_output_str;
}

std::string fun_e16a0092_trim_whitespace_i1776011659_v1(const std::string& var_e16a0092_input_str) {
	std::size_t var_e16a0092_start_num = 0;
	std::size_t var_e16a0092_end_num = var_e16a0092_input_str.size();

	while (var_e16a0092_start_num < var_e16a0092_input_str.size() && std::isspace(static_cast<unsigned char>(var_e16a0092_input_str[var_e16a0092_start_num])) != 0) {
		var_e16a0092_start_num++;
	}

	while (var_e16a0092_end_num > var_e16a0092_start_num && std::isspace(static_cast<unsigned char>(var_e16a0092_input_str[var_e16a0092_end_num - 1])) != 0) {
		var_e16a0092_end_num--;
	}

	return var_e16a0092_input_str.substr(var_e16a0092_start_num, var_e16a0092_end_num - var_e16a0092_start_num);
}

bool fun_e16a0092_parse_unsigned_long_long_i1776011659_v1(const std::string& var_e16a0092_input_str, unsigned long long& var_e16a0092_output_num) {
	char* var_e16a0092_end_pointer_uns = nullptr;
	unsigned long long var_e16a0092_value_num = 0;

	if (var_e16a0092_input_str.empty() == true) {
		return false;
	}

	var_e16a0092_value_num = std::strtoull(var_e16a0092_input_str.c_str(), &var_e16a0092_end_pointer_uns, 10);

	if (var_e16a0092_end_pointer_uns == nullptr || *var_e16a0092_end_pointer_uns != '\0') {
		return false;
	}

	var_e16a0092_output_num = var_e16a0092_value_num;
	return true;
}

bool fun_e16a0092_is_valid_base64_without_padding_i1776011659_v1(const std::string& var_e16a0092_input_str) {
	std::size_t var_e16a0092_position_num = 0;
	char var_e16a0092_character_str = '\0';

	for (var_e16a0092_position_num = 0; var_e16a0092_position_num < var_e16a0092_input_str.size(); var_e16a0092_position_num++) {
		var_e16a0092_character_str = var_e16a0092_input_str[var_e16a0092_position_num];

		if (
			(var_e16a0092_character_str >= 'a' && var_e16a0092_character_str <= 'z') ||
			(var_e16a0092_character_str >= 'A' && var_e16a0092_character_str <= 'Z') ||
			(var_e16a0092_character_str >= '0' && var_e16a0092_character_str <= '9') ||
			var_e16a0092_character_str == '+' ||
			var_e16a0092_character_str == '/'
		) {
			continue;
		}

		return false;
	}

	return true;
}

std::string fun_e16a0092_base64_permutation_next_i1776011658_v1(const std::string& var_e16a0092_input_str) {
	std::string var_e16a0092_base64_characters_str = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789+/";
	std::string var_e16a0092_working_string_str = var_e16a0092_input_str;
	long long var_e16a0092_position_num = 0;
	std::size_t var_e16a0092_character_index_num = 0;

	if (var_e16a0092_working_string_str.empty() == true) {
		return "a";
	}

	for (var_e16a0092_position_num = static_cast<long long>(var_e16a0092_working_string_str.size()) - 1; var_e16a0092_position_num >= 0; var_e16a0092_position_num--) {
		var_e16a0092_character_index_num = var_e16a0092_base64_characters_str.find(var_e16a0092_working_string_str[static_cast<std::size_t>(var_e16a0092_position_num)]);

		if (var_e16a0092_character_index_num == std::string::npos) {
			return "";
		}

		if (var_e16a0092_character_index_num < (var_e16a0092_base64_characters_str.size() - 1)) {
			var_e16a0092_working_string_str[static_cast<std::size_t>(var_e16a0092_position_num)] = var_e16a0092_base64_characters_str[var_e16a0092_character_index_num + 1];
			return var_e16a0092_working_string_str;
		}

		var_e16a0092_working_string_str[static_cast<std::size_t>(var_e16a0092_position_num)] = var_e16a0092_base64_characters_str[0];
	}

	return std::string("a") + var_e16a0092_working_string_str;
}

bool fun_e16a0092_base64_decode_i1776011659_v1(const std::string& var_e16a0092_input_str, std::vector<unsigned char>& var_e16a0092_output_arr) {
	static int var_e16a0092_base64_lookup_arr[256];
	static bool var_e16a0092_initialized_boo = false;
	std::string var_e16a0092_padded_input_str = var_e16a0092_input_str;
	std::size_t var_e16a0092_padding_needed_num = 0;
	std::size_t var_e16a0092_position_num = 0;
	unsigned int var_e16a0092_value_num = 0;
	int var_e16a0092_character_value_num = 0;

	if (var_e16a0092_initialized_boo == false) {
		std::size_t var_e16a0092_index_num = 0;
		std::string var_e16a0092_base64_characters_str = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

		for (var_e16a0092_index_num = 0; var_e16a0092_index_num < 256; var_e16a0092_index_num++) {
			var_e16a0092_base64_lookup_arr[var_e16a0092_index_num] = -1;
		}

		for (var_e16a0092_index_num = 0; var_e16a0092_index_num < var_e16a0092_base64_characters_str.size(); var_e16a0092_index_num++) {
			var_e16a0092_base64_lookup_arr[static_cast<unsigned char>(var_e16a0092_base64_characters_str[var_e16a0092_index_num])] = static_cast<int>(var_e16a0092_index_num);
		}

		var_e16a0092_initialized_boo = true;
	}

	var_e16a0092_output_arr.clear();

	if (fun_e16a0092_is_valid_base64_without_padding_i1776011659_v1(var_e16a0092_input_str) == false) {
		return false;
	}

	var_e16a0092_padding_needed_num = (4 - (var_e16a0092_padded_input_str.size() % 4)) % 4;
	var_e16a0092_padded_input_str.append(var_e16a0092_padding_needed_num, '=');

	if (var_e16a0092_padded_input_str.size() % 4 != 0) {
		return false;
	}

	for (var_e16a0092_position_num = 0; var_e16a0092_position_num < var_e16a0092_padded_input_str.size(); var_e16a0092_position_num += 4) {
		char var_e16a0092_character_a_str = var_e16a0092_padded_input_str[var_e16a0092_position_num];
		char var_e16a0092_character_b_str = var_e16a0092_padded_input_str[var_e16a0092_position_num + 1];
		char var_e16a0092_character_c_str = var_e16a0092_padded_input_str[var_e16a0092_position_num + 2];
		char var_e16a0092_character_d_str = var_e16a0092_padded_input_str[var_e16a0092_position_num + 3];

		if (var_e16a0092_character_a_str == '=' || var_e16a0092_character_b_str == '=') {
			return false;
		}

		var_e16a0092_value_num = 0;

		var_e16a0092_character_value_num = var_e16a0092_base64_lookup_arr[static_cast<unsigned char>(var_e16a0092_character_a_str)];
		if (var_e16a0092_character_value_num < 0) {
			return false;
		}
		var_e16a0092_value_num |= static_cast<unsigned int>(var_e16a0092_character_value_num) << 18;

		var_e16a0092_character_value_num = var_e16a0092_base64_lookup_arr[static_cast<unsigned char>(var_e16a0092_character_b_str)];
		if (var_e16a0092_character_value_num < 0) {
			return false;
		}
		var_e16a0092_value_num |= static_cast<unsigned int>(var_e16a0092_character_value_num) << 12;

		if (var_e16a0092_character_c_str != '=') {
			var_e16a0092_character_value_num = var_e16a0092_base64_lookup_arr[static_cast<unsigned char>(var_e16a0092_character_c_str)];
			if (var_e16a0092_character_value_num < 0) {
				return false;
			}
			var_e16a0092_value_num |= static_cast<unsigned int>(var_e16a0092_character_value_num) << 6;
		}

		if (var_e16a0092_character_d_str != '=') {
			var_e16a0092_character_value_num = var_e16a0092_base64_lookup_arr[static_cast<unsigned char>(var_e16a0092_character_d_str)];
			if (var_e16a0092_character_value_num < 0) {
				return false;
			}
			var_e16a0092_value_num |= static_cast<unsigned int>(var_e16a0092_character_value_num);
		}

		var_e16a0092_output_arr.push_back(static_cast<unsigned char>((var_e16a0092_value_num >> 16) & 0xFF));

		if (var_e16a0092_character_c_str != '=') {
			var_e16a0092_output_arr.push_back(static_cast<unsigned char>((var_e16a0092_value_num >> 8) & 0xFF));
		}

		if (var_e16a0092_character_d_str != '=') {
			var_e16a0092_output_arr.push_back(static_cast<unsigned char>(var_e16a0092_value_num & 0xFF));
		}
	}

	return true;
}

std::string fun_e16a0092_sha256_hex_i1776011659_v1(const std::vector<unsigned char>& var_e16a0092_input_arr) {
	unsigned char var_e16a0092_hash_arr[SHA256_DIGEST_LENGTH];
	const char* var_e16a0092_hex_characters_str = "0123456789abcdef";
	std::string var_e16a0092_output_str;
	std::size_t var_e16a0092_position_num = 0;

	SHA256(var_e16a0092_input_arr.data(), var_e16a0092_input_arr.size(), var_e16a0092_hash_arr);

	var_e16a0092_output_str.reserve(SHA256_DIGEST_LENGTH * 2);

	for (var_e16a0092_position_num = 0; var_e16a0092_position_num < SHA256_DIGEST_LENGTH; var_e16a0092_position_num++) {
		var_e16a0092_output_str.push_back(var_e16a0092_hex_characters_str[(var_e16a0092_hash_arr[var_e16a0092_position_num] >> 4) & 0x0F]);
		var_e16a0092_output_str.push_back(var_e16a0092_hex_characters_str[var_e16a0092_hash_arr[var_e16a0092_position_num] & 0x0F]);
	}

	return var_e16a0092_output_str;
}

std::string fun_e16a0092_sha512_hex_i1776011659_v1(const std::vector<unsigned char>& var_e16a0092_input_arr) {
	unsigned char var_e16a0092_hash_arr[SHA512_DIGEST_LENGTH];
	const char* var_e16a0092_hex_characters_str = "0123456789abcdef";
	std::string var_e16a0092_output_str;
	std::size_t var_e16a0092_position_num = 0;

	SHA512(var_e16a0092_input_arr.data(), var_e16a0092_input_arr.size(), var_e16a0092_hash_arr);

	var_e16a0092_output_str.reserve(SHA512_DIGEST_LENGTH * 2);

	for (var_e16a0092_position_num = 0; var_e16a0092_position_num < SHA512_DIGEST_LENGTH; var_e16a0092_position_num++) {
		var_e16a0092_output_str.push_back(var_e16a0092_hex_characters_str[(var_e16a0092_hash_arr[var_e16a0092_position_num] >> 4) & 0x0F]);
		var_e16a0092_output_str.push_back(var_e16a0092_hex_characters_str[var_e16a0092_hash_arr[var_e16a0092_position_num] & 0x0F]);
	}

	return var_e16a0092_output_str;
}

int main(int argc, char* argv[]) {
	std::string var_e16a0092_sha256_target_str = "";
	std::string var_e16a0092_sha512_target_str = "";
	unsigned long long var_e16a0092_minutes_num = 1;
	bool var_e16a0092_sha256_found_boo = false;
	bool var_e16a0092_sha512_found_boo = false;
	bool var_e16a0092_minutes_found_boo = false;
	std::string var_e16a0092_starting_base64_str = "";
	std::string var_e16a0092_current_base64_str = "";
	std::vector<unsigned char> var_e16a0092_decoded_bytes_arr;
	std::string var_e16a0092_sha256_result_str = "";
	std::string var_e16a0092_sha512_result_str = "";
	int var_e16a0092_argument_position_num = 1;

	for (var_e16a0092_argument_position_num = 1; var_e16a0092_argument_position_num < argc; var_e16a0092_argument_position_num++) {
		std::string var_e16a0092_argument_str = argv[var_e16a0092_argument_position_num];

		if (var_e16a0092_argument_str == "--sha256") {
			if ((var_e16a0092_argument_position_num + 1) >= argc) {
				std::cerr << "Missing value for --sha256\n";
				return 1;
			}

			var_e16a0092_sha256_target_str = fun_e16a0092_convert_to_lowercase_i1776011659_v1(argv[var_e16a0092_argument_position_num + 1]);
			var_e16a0092_sha256_found_boo = true;
			var_e16a0092_argument_position_num++;
			continue;
		}

		if (var_e16a0092_argument_str == "--sha512") {
			if ((var_e16a0092_argument_position_num + 1) >= argc) {
				std::cerr << "Missing value for --sha512\n";
				return 1;
			}

			var_e16a0092_sha512_target_str = fun_e16a0092_convert_to_lowercase_i1776011659_v1(argv[var_e16a0092_argument_position_num + 1]);
			var_e16a0092_sha512_found_boo = true;
			var_e16a0092_argument_position_num++;
			continue;
		}

		if (var_e16a0092_argument_str == "--minutes") {
			std::string var_e16a0092_minutes_str = "";

			if ((var_e16a0092_argument_position_num + 1) >= argc) {
				std::cerr << "Missing value for --minutes\n";
				return 1;
			}

			var_e16a0092_minutes_str = argv[var_e16a0092_argument_position_num + 1];

			if (fun_e16a0092_parse_unsigned_long_long_i1776011659_v1(var_e16a0092_minutes_str, var_e16a0092_minutes_num) == false) {
				std::cerr << "Invalid value for --minutes\n";
				return 1;
			}

			var_e16a0092_minutes_found_boo = true;
			var_e16a0092_argument_position_num++;
			continue;
		}

		std::cerr << "Unknown argument: " << var_e16a0092_argument_str << "\n";
		return 1;
	}

	if (var_e16a0092_sha256_found_boo == false || var_e16a0092_sha512_found_boo == false) {
		std::cerr << "Both --sha256 and --sha512 are required\n";
		return 1;
	}

	if (fun_e16a0092_is_lower_hex_string_i1776011659_v1(var_e16a0092_sha256_target_str, 64) == false) {
		std::cerr << "Invalid SHA-256 checksum\n";
		return 1;
	}

	if (fun_e16a0092_is_lower_hex_string_i1776011659_v1(var_e16a0092_sha512_target_str, 128) == false) {
		std::cerr << "Invalid SHA-512 checksum\n";
		return 1;
	}

	var_e16a0092_starting_base64_str = fun_e16a0092_trim_whitespace_i1776011659_v1(fun_e16a0092_read_stdin_all_i1776011659_v1());

	if (var_e16a0092_starting_base64_str.empty() == false) {
		if (fun_e16a0092_is_valid_base64_without_padding_i1776011659_v1(var_e16a0092_starting_base64_str) == false) {
			std::cerr << "Invalid starting base64 from stdin\n";
			return 1;
		}
	}

	var_e16a0092_current_base64_str = var_e16a0092_starting_base64_str;

	auto var_e16a0092_start_time_obj = std::chrono::steady_clock::now();

	while (true) {
		bool var_e16a0092_decode_success_boo = false;
		bool var_e16a0092_time_limit_reached_boo = false;

		var_e16a0092_current_base64_str = fun_e16a0092_base64_permutation_next_i1776011658_v1(var_e16a0092_current_base64_str);

		if (var_e16a0092_current_base64_str.empty() == true) {
			std::cerr << "Failed to generate next base64 permutation\n";
			return 1;
		}

		var_e16a0092_decode_success_boo = fun_e16a0092_base64_decode_i1776011659_v1(var_e16a0092_current_base64_str, var_e16a0092_decoded_bytes_arr);

		if (var_e16a0092_decode_success_boo == true) {
			var_e16a0092_sha256_result_str = fun_e16a0092_sha256_hex_i1776011659_v1(var_e16a0092_decoded_bytes_arr);
			var_e16a0092_sha512_result_str = fun_e16a0092_sha512_hex_i1776011659_v1(var_e16a0092_decoded_bytes_arr);

			if (
				var_e16a0092_sha256_result_str == var_e16a0092_sha256_target_str &&
				var_e16a0092_sha512_result_str == var_e16a0092_sha512_target_str
			) {
				if (var_e16a0092_decoded_bytes_arr.empty() == false) {
					std::cout.write(reinterpret_cast<const char*>(var_e16a0092_decoded_bytes_arr.data()), static_cast<std::streamsize>(var_e16a0092_decoded_bytes_arr.size()));
				}
				return 0;
			}
		}

		if (var_e16a0092_minutes_num != 0) {
			auto var_e16a0092_now_time_obj = std::chrono::steady_clock::now();
			auto var_e16a0092_elapsed_time_obj = std::chrono::duration_cast<std::chrono::seconds>(var_e16a0092_now_time_obj - var_e16a0092_start_time_obj);

			if (var_e16a0092_elapsed_time_obj.count() >= static_cast<long long>(var_e16a0092_minutes_num * 60ULL)) {
				var_e16a0092_time_limit_reached_boo = true;
			}
		}

		if (var_e16a0092_time_limit_reached_boo == true) {
			return 2;
		}
	}

	return 0;
}