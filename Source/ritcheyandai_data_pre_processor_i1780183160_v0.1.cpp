/*
Ritchey&AI Data Pre-Processor i1780183160 v0.1 - C++ Variant

Debian compile:
	g++ 'ritcheyandai_data_pre_processor_i1780183160_v0.1.cpp' -o 'ritcheyandai_data_pre_processor_i1780183160_v0.1' -std=c++17 -O2

Analyze:
	'./ritcheyandai_data_pre_processor_i1780183160_v0.1' \
		--mode analyze \
		--source /path/to/input.txt

Encode:
	'./ritcheyandai_data_pre_processor_i1780183160_v0.1' \
		--mode encode \
		--source /path/to/input.txt \
		--destination /path/to/existing_output_dir \
		--target_segment_size 32 \
		--max_attempts 1000 \
		--min_key_size 8 \
		--max_key_size 64 \
		--keep_best true \
		--keep_current true

Successful encode output examples:
	input.txt.processed.successful
	input.txt.key.successful

Failure output examples, if enabled:
	input.txt.processed.current
	input.txt.key.current
	input.txt.processed.best
	input.txt.key.best

Decode:
	'./ritcheyandai_data_pre_processor_i1780183160_v0.1' \
		--mode decode \
		--source /path/to/input.txt.processed.best \
		--destination /path/to/existing_output_dir \
		--key 123456789

Decode output example:
	input.txt.processed.best.decoded
*/

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct struct_1780183158_stats
{
	std::uint64_t var_1780183158_zero_count_num = 0;
	std::uint64_t var_1780183158_one_count_num = 0;
	std::uint64_t var_1780183158_largest_zero_segment_num = 0;
};

std::map<std::string, std::string> fun_1780183158_parse_arguments_i1_v1(int argc, char* argv[])
{
	std::map<std::string, std::string> var_1780183158_args_map;

	for (int var_1780183158_index_num = 1; var_1780183158_index_num < argc; var_1780183158_index_num++)
	{
		std::string var_1780183158_key_str = argv[var_1780183158_index_num];

		if (var_1780183158_key_str.rfind("--", 0) == 0)
		{
			if (var_1780183158_index_num + 1 < argc)
			{
				var_1780183158_args_map[var_1780183158_key_str] = argv[var_1780183158_index_num + 1];
				var_1780183158_index_num++;
			}
			else
			{
				var_1780183158_args_map[var_1780183158_key_str] = "";
			}
		}
	}

	return var_1780183158_args_map;
}

bool fun_1780183158_string_to_bool_i1_v1(const std::string& var_1780183158_value_str)
{
	return (
		var_1780183158_value_str == "true" ||
		var_1780183158_value_str == "TRUE" ||
		var_1780183158_value_str == "1"
	);
}

bool fun_1780183158_validate_destination_directory_i1_v1(const std::string& var_1780183158_destination_str)
{
	fs::path var_1780183158_destination_path_obj(var_1780183158_destination_str);

	if (fs::exists(var_1780183158_destination_path_obj) == false)
	{
		std::cerr << "Error: Destination directory does not exist: " << var_1780183158_destination_str << "\n";
		return false;
	}

	if (fs::is_directory(var_1780183158_destination_path_obj) == false)
	{
		std::cerr << "Error: Destination is not a directory: " << var_1780183158_destination_str << "\n";
		return false;
	}

	return true;
}

std::string fun_1780183158_get_source_filename_i1_v1(const std::string& var_1780183158_source_str)
{
	return fs::path(var_1780183158_source_str).filename().string();
}

std::vector<unsigned char> fun_1780183158_read_file_i1_v1(const std::string& var_1780183158_path_str)
{
	std::ifstream var_1780183158_file_obj(var_1780183158_path_str, std::ios::binary);

	if (var_1780183158_file_obj.is_open() == false)
	{
		return {};
	}

	return std::vector<unsigned char>(
		std::istreambuf_iterator<char>(var_1780183158_file_obj),
		std::istreambuf_iterator<char>()
	);
}

bool fun_1780183158_write_file_safe_i1_v1(
	const std::string& var_1780183158_path_str,
	const std::vector<unsigned char>& var_1780183158_data_arr
) {
	fs::path var_1780183158_path_obj(var_1780183158_path_str);

	if (fs::exists(var_1780183158_path_obj) == true)
	{
		std::cerr << "Error: Refusing to overwrite existing file: " << var_1780183158_path_str << "\n";
		return false;
	}

	if (fs::exists(var_1780183158_path_obj.parent_path()) == false)
	{
		std::cerr << "Error: Parent directory does not exist: " << var_1780183158_path_obj.parent_path() << "\n";
		return false;
	}

	if (fs::is_directory(var_1780183158_path_obj.parent_path()) == false)
	{
		std::cerr << "Error: Parent path is not a directory: " << var_1780183158_path_obj.parent_path() << "\n";
		return false;
	}

	std::ofstream var_1780183158_file_obj(var_1780183158_path_obj, std::ios::binary | std::ios::out);

	if (var_1780183158_file_obj.is_open() == false)
	{
		std::cerr << "Error: Could not open output file: " << var_1780183158_path_str << "\n";
		return false;
	}

	var_1780183158_file_obj.write(
		reinterpret_cast<const char*>(var_1780183158_data_arr.data()),
		static_cast<std::streamsize>(var_1780183158_data_arr.size())
	);

	if (var_1780183158_file_obj.good() == false)
	{
		std::cerr << "Error: Failed while writing file: " << var_1780183158_path_str << "\n";
		return false;
	}

	return true;
}

bool fun_1780183158_write_text_file_safe_i1_v1(
	const std::string& var_1780183158_path_str,
	const std::string& var_1780183158_text_str
) {
	fs::path var_1780183158_path_obj(var_1780183158_path_str);

	if (fs::exists(var_1780183158_path_obj) == true)
	{
		std::cerr << "Error: Refusing to overwrite existing file: " << var_1780183158_path_str << "\n";
		return false;
	}

	if (fs::exists(var_1780183158_path_obj.parent_path()) == false)
	{
		std::cerr << "Error: Parent directory does not exist: " << var_1780183158_path_obj.parent_path() << "\n";
		return false;
	}

	if (fs::is_directory(var_1780183158_path_obj.parent_path()) == false)
	{
		std::cerr << "Error: Parent path is not a directory: " << var_1780183158_path_obj.parent_path() << "\n";
		return false;
	}

	std::ofstream var_1780183158_file_obj(var_1780183158_path_obj, std::ios::out);

	if (var_1780183158_file_obj.is_open() == false)
	{
		std::cerr << "Error: Could not open output file: " << var_1780183158_path_str << "\n";
		return false;
	}

	var_1780183158_file_obj << var_1780183158_text_str;

	if (var_1780183158_file_obj.good() == false)
	{
		std::cerr << "Error: Failed while writing file: " << var_1780183158_path_str << "\n";
		return false;
	}

	return true;
}

std::vector<char> fun_1780183158_bytes_to_bits_i1_v1(const std::vector<unsigned char>& var_1780183158_bytes_arr)
{
	std::vector<char> var_1780183158_bits_arr;
	var_1780183158_bits_arr.reserve(var_1780183158_bytes_arr.size() * 8);

	for (std::size_t var_1780183158_index_num = 0; var_1780183158_index_num < var_1780183158_bytes_arr.size(); var_1780183158_index_num++)
	{
		for (int var_1780183158_bit_num = 7; var_1780183158_bit_num >= 0; var_1780183158_bit_num--)
		{
			if (((var_1780183158_bytes_arr[var_1780183158_index_num] >> var_1780183158_bit_num) & 1) == 1)
			{
				var_1780183158_bits_arr.push_back('1');
			}
			else
			{
				var_1780183158_bits_arr.push_back('0');
			}
		}
	}

	return var_1780183158_bits_arr;
}

std::vector<unsigned char> fun_1780183158_bits_to_bytes_i1_v1(const std::vector<char>& var_1780183158_bits_arr)
{
	std::size_t var_1780183158_byte_count_num = var_1780183158_bits_arr.size() / 8;
	std::vector<unsigned char> var_1780183158_bytes_arr(var_1780183158_byte_count_num, 0);

	for (std::size_t var_1780183158_index_num = 0; var_1780183158_index_num < var_1780183158_byte_count_num; var_1780183158_index_num++)
	{
		unsigned char var_1780183158_value_num = 0;

		for (int var_1780183158_bit_num = 0; var_1780183158_bit_num < 8; var_1780183158_bit_num++)
		{
			var_1780183158_value_num = static_cast<unsigned char>(var_1780183158_value_num << 1);

			if (var_1780183158_bits_arr[(var_1780183158_index_num * 8) + var_1780183158_bit_num] == '1')
			{
				var_1780183158_value_num = static_cast<unsigned char>(var_1780183158_value_num | 1);
			}
		}

		var_1780183158_bytes_arr[var_1780183158_index_num] = var_1780183158_value_num;
	}

	return var_1780183158_bytes_arr;
}

struct_1780183158_stats fun_1780183158_get_bit_stats_i1_v1(const std::vector<char>& var_1780183158_bits_arr)
{
	struct_1780183158_stats var_1780183158_stats_obj;
	std::uint64_t var_1780183158_current_zero_run_num = 0;

	for (std::size_t var_1780183158_index_num = 0; var_1780183158_index_num < var_1780183158_bits_arr.size(); var_1780183158_index_num++)
	{
		if (var_1780183158_bits_arr[var_1780183158_index_num] == '0')
		{
			var_1780183158_stats_obj.var_1780183158_zero_count_num++;
			var_1780183158_current_zero_run_num++;

			if (var_1780183158_current_zero_run_num > var_1780183158_stats_obj.var_1780183158_largest_zero_segment_num)
			{
				var_1780183158_stats_obj.var_1780183158_largest_zero_segment_num = var_1780183158_current_zero_run_num;
			}
		}
		else
		{
			var_1780183158_stats_obj.var_1780183158_one_count_num++;
			var_1780183158_current_zero_run_num = 0;
		}
	}

	return var_1780183158_stats_obj;
}

std::uint64_t fun_1780183158_decimal_string_modulo_i1_v1(const std::string& var_1780183158_decimal_str, std::uint64_t var_1780183158_divisor_num)
{
	std::uint64_t var_1780183158_result_num = 0;

	for (char var_1780183158_char_chr : var_1780183158_decimal_str)
	{
		if (var_1780183158_char_chr >= '0' && var_1780183158_char_chr <= '9')
		{
			std::uint64_t var_1780183158_digit_num = static_cast<std::uint64_t>(var_1780183158_char_chr - '0');
			var_1780183158_result_num = ((var_1780183158_result_num * 10) + var_1780183158_digit_num) % var_1780183158_divisor_num;
		}
	}

	return var_1780183158_result_num;
}

std::uint64_t fun_1780183158_positive_mod_i1_v1(std::int64_t var_1780183158_value_num, std::uint64_t var_1780183158_length_num)
{
	std::int64_t var_1780183158_length_signed_num = static_cast<std::int64_t>(var_1780183158_length_num);
	std::int64_t var_1780183158_result_num = var_1780183158_value_num % var_1780183158_length_signed_num;

	if (var_1780183158_result_num < 0)
	{
		var_1780183158_result_num += var_1780183158_length_signed_num;
	}

	return static_cast<std::uint64_t>(var_1780183158_result_num);
}

std::vector<char> fun_1780183158_encode_bits_i1_v1(const std::vector<char>& var_1780183158_bits_arr, const std::string& var_1780183158_key_str)
{
	std::vector<char> var_1780183158_current_bits_arr = var_1780183158_bits_arr;
	std::uint64_t var_1780183158_length_num = static_cast<std::uint64_t>(var_1780183158_current_bits_arr.size());
	std::uint64_t var_1780183158_shift_num = fun_1780183158_decimal_string_modulo_i1_v1(var_1780183158_key_str, var_1780183158_length_num);

	for (std::uint64_t var_1780183158_index_num = 0; var_1780183158_index_num < var_1780183158_length_num; var_1780183158_index_num++)
	{
		std::uint64_t var_1780183158_target_index_num =
			fun_1780183158_positive_mod_i1_v1(
				static_cast<std::int64_t>(var_1780183158_index_num) - static_cast<std::int64_t>(var_1780183158_shift_num),
				var_1780183158_length_num
			);

		char var_1780183158_character_chr = var_1780183158_current_bits_arr[var_1780183158_index_num];

		var_1780183158_current_bits_arr.erase(var_1780183158_current_bits_arr.begin() + static_cast<std::ptrdiff_t>(var_1780183158_index_num));
		var_1780183158_current_bits_arr.insert(var_1780183158_current_bits_arr.begin() + static_cast<std::ptrdiff_t>(var_1780183158_target_index_num), var_1780183158_character_chr);
	}

	return var_1780183158_current_bits_arr;
}

std::vector<char> fun_1780183158_decode_bits_i1_v1(const std::vector<char>& var_1780183158_bits_arr, const std::string& var_1780183158_key_str)
{
	std::vector<char> var_1780183158_current_bits_arr = var_1780183158_bits_arr;
	std::uint64_t var_1780183158_length_num = static_cast<std::uint64_t>(var_1780183158_current_bits_arr.size());
	std::uint64_t var_1780183158_shift_num = fun_1780183158_decimal_string_modulo_i1_v1(var_1780183158_key_str, var_1780183158_length_num);

	for (std::int64_t var_1780183158_index_num = static_cast<std::int64_t>(var_1780183158_length_num) - 1; var_1780183158_index_num >= 0; var_1780183158_index_num--)
	{
		std::uint64_t var_1780183158_encoded_index_num =
			fun_1780183158_positive_mod_i1_v1(
				var_1780183158_index_num - static_cast<std::int64_t>(var_1780183158_shift_num),
				var_1780183158_length_num
			);

		char var_1780183158_character_chr = var_1780183158_current_bits_arr[var_1780183158_encoded_index_num];

		var_1780183158_current_bits_arr.erase(var_1780183158_current_bits_arr.begin() + static_cast<std::ptrdiff_t>(var_1780183158_encoded_index_num));
		var_1780183158_current_bits_arr.insert(var_1780183158_current_bits_arr.begin() + static_cast<std::ptrdiff_t>(var_1780183158_index_num), var_1780183158_character_chr);
	}

	return var_1780183158_current_bits_arr;
}

std::string fun_1780183158_generate_random_decimal_key_i1_v1(std::uint64_t var_1780183158_min_size_num, std::uint64_t var_1780183158_max_size_num)
{
	static std::random_device var_1780183158_random_device_obj;
	static std::mt19937_64 var_1780183158_generator_obj(var_1780183158_random_device_obj());

	std::uniform_int_distribution<std::uint64_t> var_1780183158_length_distribution_obj(var_1780183158_min_size_num, var_1780183158_max_size_num);
	std::uint64_t var_1780183158_length_num = var_1780183158_length_distribution_obj(var_1780183158_generator_obj);

	std::uniform_int_distribution<int> var_1780183158_digit_distribution_obj(0, 9);
	std::uniform_int_distribution<int> var_1780183158_first_digit_distribution_obj(1, 9);

	std::string var_1780183158_key_str;

	for (std::uint64_t var_1780183158_index_num = 0; var_1780183158_index_num < var_1780183158_length_num; var_1780183158_index_num++)
	{
		if (var_1780183158_index_num == 0)
		{
			var_1780183158_key_str += static_cast<char>('0' + var_1780183158_first_digit_distribution_obj(var_1780183158_generator_obj));
		}
		else
		{
			var_1780183158_key_str += static_cast<char>('0' + var_1780183158_digit_distribution_obj(var_1780183158_generator_obj));
		}
	}

	return var_1780183158_key_str;
}

double fun_1780183158_expected_segments_i1_v1(double var_1780183158_bit_count_num, double var_1780183158_size_num)
{
	if (var_1780183158_size_num > var_1780183158_bit_count_num)
	{
		return 0.0;
	}

	return std::max(0.0, var_1780183158_bit_count_num - var_1780183158_size_num + 1.0) / std::pow(2.0, var_1780183158_size_num);
}

std::string fun_1780183158_get_category_i1_v1(double var_1780183158_expected_num)
{
	if (var_1780183158_expected_num >= 10.0)
	{
		return "likely";
	}

	if (var_1780183158_expected_num >= 0.1)
	{
		return "might happen";
	}

	return "unlikely";
}

void fun_1780183158_print_analysis_i1_v1(const std::string& var_1780183158_source_str)
{
	std::vector<unsigned char> var_1780183158_bytes_arr = fun_1780183158_read_file_i1_v1(var_1780183158_source_str);

	if (var_1780183158_bytes_arr.empty() == true)
	{
		std::cerr << "Error: Could not read file, or file is empty.\n";
		return;
	}

	std::vector<char> var_1780183158_bits_arr = fun_1780183158_bytes_to_bits_i1_v1(var_1780183158_bytes_arr);
	struct_1780183158_stats var_1780183158_stats_obj = fun_1780183158_get_bit_stats_i1_v1(var_1780183158_bits_arr);

	std::cout << "File analysis\n";
	std::cout << "Source: " << var_1780183158_source_str << "\n";
	std::cout << "Bytes: " << var_1780183158_bytes_arr.size() << "\n";
	std::cout << "Bits: " << var_1780183158_bits_arr.size() << "\n";
	std::cout << "Zeros: " << var_1780183158_stats_obj.var_1780183158_zero_count_num << "\n";
	std::cout << "Ones: " << var_1780183158_stats_obj.var_1780183158_one_count_num << "\n";
	std::cout << "Starting largest zero segment: " << var_1780183158_stats_obj.var_1780183158_largest_zero_segment_num << "\n\n";

	std::cout << "Target guidance\n";

	for (int var_1780183158_size_num : {4, 8, 12, 16, 20, 24, 32, 40, 48, 64})
	{
		double var_1780183158_expected_num = fun_1780183158_expected_segments_i1_v1(
			static_cast<double>(var_1780183158_bits_arr.size()),
			static_cast<double>(var_1780183158_size_num)
		);

		std::cout
			<< var_1780183158_size_num
			<< " zeros: "
			<< fun_1780183158_get_category_i1_v1(var_1780183158_expected_num)
			<< " | expected positions: "
			<< std::fixed << std::setprecision(6)
			<< var_1780183158_expected_num
			<< "\n";
	}

	std::uint64_t var_1780183158_log_num = static_cast<std::uint64_t>(std::log2(static_cast<double>(var_1780183158_bits_arr.size())));

	std::cout << "\nEstimated practical range: ";
	std::cout << var_1780183158_log_num;
	std::cout << " to ";
	std::cout << var_1780183158_log_num * 2;
	std::cout << " zeros\n";
}

std::string fun_1780183158_elapsed_string_i1_v1(std::chrono::steady_clock::time_point var_1780183158_start_time_obj)
{
	auto var_1780183158_now_obj = std::chrono::steady_clock::now();
	auto var_1780183158_seconds_num = std::chrono::duration_cast<std::chrono::seconds>(var_1780183158_now_obj - var_1780183158_start_time_obj).count();

	std::uint64_t var_1780183158_hours_num = static_cast<std::uint64_t>(var_1780183158_seconds_num / 3600);
	std::uint64_t var_1780183158_minutes_num = static_cast<std::uint64_t>((var_1780183158_seconds_num % 3600) / 60);
	std::uint64_t var_1780183158_seconds_remaining_num = static_cast<std::uint64_t>(var_1780183158_seconds_num % 60);

	std::ostringstream var_1780183158_output_stream_obj;
	var_1780183158_output_stream_obj
		<< std::setw(2) << std::setfill('0') << var_1780183158_hours_num
		<< ":"
		<< std::setw(2) << std::setfill('0') << var_1780183158_minutes_num
		<< ":"
		<< std::setw(2) << std::setfill('0') << var_1780183158_seconds_remaining_num;

	return var_1780183158_output_stream_obj.str();
}

void fun_1780183158_encode_file_i1_v1(
	const std::string& var_1780183158_source_str,
	const std::string& var_1780183158_destination_str,
	std::uint64_t var_1780183158_target_segment_size_num,
	std::uint64_t var_1780183158_max_attempts_num,
	bool var_1780183158_has_max_attempts_bool,
	std::uint64_t var_1780183158_min_key_size_num,
	std::uint64_t var_1780183158_max_key_size_num,
	bool var_1780183158_keep_best_bool,
	bool var_1780183158_keep_current_bool
)
{
	if (fun_1780183158_validate_destination_directory_i1_v1(var_1780183158_destination_str) == false)
	{
		return;
	}

	std::string var_1780183158_source_filename_str = fun_1780183158_get_source_filename_i1_v1(var_1780183158_source_str);

	std::vector<unsigned char> var_1780183158_bytes_arr = fun_1780183158_read_file_i1_v1(var_1780183158_source_str);

	if (var_1780183158_bytes_arr.empty() == true)
	{
		std::cerr << "Error: Could not read source file, or file is empty.\n";
		return;
	}

	std::vector<char> var_1780183158_bits_arr = fun_1780183158_bytes_to_bits_i1_v1(var_1780183158_bytes_arr);

	std::uint64_t var_1780183158_attempt_num = 0;
	std::string var_1780183158_current_key_str = "";
	std::string var_1780183158_best_key_str = "";

	std::vector<char> var_1780183158_current_bits_arr;
	std::vector<char> var_1780183158_best_bits_arr = var_1780183158_bits_arr;

	std::uint64_t var_1780183158_current_segment_num = 0;
	std::uint64_t var_1780183158_best_segment_num = fun_1780183158_get_bit_stats_i1_v1(var_1780183158_bits_arr).var_1780183158_largest_zero_segment_num;

	auto var_1780183158_start_time_obj = std::chrono::steady_clock::now();

	std::cout << "Processing...\n";

	while (true)
	{
		var_1780183158_attempt_num++;

		var_1780183158_current_key_str = fun_1780183158_generate_random_decimal_key_i1_v1(
			var_1780183158_min_key_size_num,
			var_1780183158_max_key_size_num
		);

		var_1780183158_current_bits_arr = fun_1780183158_encode_bits_i1_v1(
			var_1780183158_bits_arr,
			var_1780183158_current_key_str
		);

		var_1780183158_current_segment_num =
			fun_1780183158_get_bit_stats_i1_v1(var_1780183158_current_bits_arr).var_1780183158_largest_zero_segment_num;

		if (var_1780183158_current_segment_num > var_1780183158_best_segment_num || var_1780183158_best_key_str.empty() == true)
		{
			var_1780183158_best_segment_num = var_1780183158_current_segment_num;
			var_1780183158_best_key_str = var_1780183158_current_key_str;
			var_1780183158_best_bits_arr = var_1780183158_current_bits_arr;
		}

		auto var_1780183158_now_obj = std::chrono::steady_clock::now();
		double var_1780183158_elapsed_minutes_num =
			std::chrono::duration<double>(var_1780183158_now_obj - var_1780183158_start_time_obj).count() / 60.0;

		double var_1780183158_attempts_per_minute_num = 0.0;

		if (var_1780183158_elapsed_minutes_num > 0.0)
		{
			var_1780183158_attempts_per_minute_num = static_cast<double>(var_1780183158_attempt_num) / var_1780183158_elapsed_minutes_num;
		}

		std::cout
			<< "\rAttempt: " << var_1780183158_attempt_num
			<< " | Current segment: " << var_1780183158_current_segment_num
			<< " | Best segment: " << var_1780183158_best_segment_num
			<< " | Attempts/min: " << std::fixed << std::setprecision(2) << var_1780183158_attempts_per_minute_num
			<< " | Elapsed: " << fun_1780183158_elapsed_string_i1_v1(var_1780183158_start_time_obj)
			<< std::flush;

		if (var_1780183158_current_segment_num >= var_1780183158_target_segment_size_num)
		{
			std::cout << "\nSuccess.\n";
			std::cout << "Key: " << var_1780183158_current_key_str << "\n";

			std::string var_1780183158_file_path_str =
				(fs::path(var_1780183158_destination_str) / (var_1780183158_source_filename_str + ".processed.successful")).string();

			std::string var_1780183158_key_path_str =
				(fs::path(var_1780183158_destination_str) / (var_1780183158_source_filename_str + ".key.successful")).string();

			bool var_1780183158_file_written_bool = fun_1780183158_write_file_safe_i1_v1(
				var_1780183158_file_path_str,
				fun_1780183158_bits_to_bytes_i1_v1(var_1780183158_current_bits_arr)
			);

			bool var_1780183158_key_written_bool = fun_1780183158_write_text_file_safe_i1_v1(
				var_1780183158_key_path_str,
				var_1780183158_current_key_str
			);

			if (var_1780183158_file_written_bool == true && var_1780183158_key_written_bool == true)
			{
				std::cout << "Saved: " << var_1780183158_file_path_str << "\n";
				std::cout << "Saved: " << var_1780183158_key_path_str << "\n";
			}

			return;
		}

		if (var_1780183158_has_max_attempts_bool == true && var_1780183158_attempt_num >= var_1780183158_max_attempts_num)
		{
			break;
		}
	}

	std::cout << "\nFailure.\n";
	std::cout << "No successful file found.\n";
	std::cout << "Current key: " << var_1780183158_current_key_str << "\n";
	std::cout << "Current zero segment: " << var_1780183158_current_segment_num << "\n";
	std::cout << "Best key: " << var_1780183158_best_key_str << "\n";
	std::cout << "Best zero segment: " << var_1780183158_best_segment_num << "\n";

	if (var_1780183158_keep_current_bool == true)
	{
		fun_1780183158_write_file_safe_i1_v1(
			(fs::path(var_1780183158_destination_str) / (var_1780183158_source_filename_str + ".processed.current")).string(),
			fun_1780183158_bits_to_bytes_i1_v1(var_1780183158_current_bits_arr)
		);

		fun_1780183158_write_text_file_safe_i1_v1(
			(fs::path(var_1780183158_destination_str) / (var_1780183158_source_filename_str + ".key.current")).string(),
			var_1780183158_current_key_str
		);
	}

	if (var_1780183158_keep_best_bool == true && var_1780183158_best_key_str != var_1780183158_current_key_str)
	{
		fun_1780183158_write_file_safe_i1_v1(
			(fs::path(var_1780183158_destination_str) / (var_1780183158_source_filename_str + ".processed.best")).string(),
			fun_1780183158_bits_to_bytes_i1_v1(var_1780183158_best_bits_arr)
		);

		fun_1780183158_write_text_file_safe_i1_v1(
			(fs::path(var_1780183158_destination_str) / (var_1780183158_source_filename_str + ".key.best")).string(),
			var_1780183158_best_key_str
		);
	}
}

void fun_1780183158_decode_file_i1_v1(
	const std::string& var_1780183158_source_str,
	const std::string& var_1780183158_destination_str,
	const std::string& var_1780183158_key_str
)
{
	if (fun_1780183158_validate_destination_directory_i1_v1(var_1780183158_destination_str) == false)
	{
		return;
	}

	std::string var_1780183158_source_filename_str = fun_1780183158_get_source_filename_i1_v1(var_1780183158_source_str);

	std::vector<unsigned char> var_1780183158_bytes_arr = fun_1780183158_read_file_i1_v1(var_1780183158_source_str);

	if (var_1780183158_bytes_arr.empty() == true)
	{
		std::cerr << "Error: Could not read source file, or file is empty.\n";
		return;
	}

	std::vector<char> var_1780183158_bits_arr = fun_1780183158_bytes_to_bits_i1_v1(var_1780183158_bytes_arr);
	std::vector<char> var_1780183158_decoded_bits_arr = fun_1780183158_decode_bits_i1_v1(var_1780183158_bits_arr, var_1780183158_key_str);

	std::string var_1780183158_file_path_str =
		(fs::path(var_1780183158_destination_str) / (var_1780183158_source_filename_str + ".decoded")).string();

	if (fun_1780183158_write_file_safe_i1_v1(var_1780183158_file_path_str, fun_1780183158_bits_to_bytes_i1_v1(var_1780183158_decoded_bits_arr)) == true)
	{
		std::cout << "Decode complete.\n";
		std::cout << "Saved: " << var_1780183158_file_path_str << "\n";
	}
}

int main(int argc, char* argv[])
{
	std::map<std::string, std::string> var_1780183158_args_map = fun_1780183158_parse_arguments_i1_v1(argc, argv);

	if (var_1780183158_args_map.count("--mode") == 0 || var_1780183158_args_map.count("--source") == 0)
	{
		std::cerr << "Required: --mode analyze|encode|decode --source /path/to/file\n";
		return 1;
	}

	std::string var_1780183158_mode_str = var_1780183158_args_map["--mode"];
	std::string var_1780183158_source_str = var_1780183158_args_map["--source"];

	if (var_1780183158_mode_str == "analyze")
	{
		fun_1780183158_print_analysis_i1_v1(var_1780183158_source_str);
		return 0;
	}

	if (var_1780183158_mode_str == "encode")
	{
		if (
			var_1780183158_args_map.count("--destination") == 0 ||
			var_1780183158_args_map.count("--target_segment_size") == 0 ||
			var_1780183158_args_map.count("--min_key_size") == 0 ||
			var_1780183158_args_map.count("--max_key_size") == 0
		)
		{
			std::cerr << "Encode requires --destination, --target_segment_size, --min_key_size, --max_key_size\n";
			return 1;
		}

		std::uint64_t var_1780183158_target_segment_size_num = std::stoull(var_1780183158_args_map["--target_segment_size"]);
		std::uint64_t var_1780183158_min_key_size_num = std::stoull(var_1780183158_args_map["--min_key_size"]);
		std::uint64_t var_1780183158_max_key_size_num = std::stoull(var_1780183158_args_map["--max_key_size"]);

		bool var_1780183158_has_max_attempts_bool = false;
		std::uint64_t var_1780183158_max_attempts_num = 0;

		if (var_1780183158_args_map.count("--max_attempts") > 0)
		{
			var_1780183158_has_max_attempts_bool = true;
			var_1780183158_max_attempts_num = std::stoull(var_1780183158_args_map["--max_attempts"]);
		}

		bool var_1780183158_keep_best_bool = false;
		bool var_1780183158_keep_current_bool = false;

		if (var_1780183158_args_map.count("--keep_best") > 0)
		{
			var_1780183158_keep_best_bool = fun_1780183158_string_to_bool_i1_v1(var_1780183158_args_map["--keep_best"]);
		}

		if (var_1780183158_args_map.count("--keep_current") > 0)
		{
			var_1780183158_keep_current_bool = fun_1780183158_string_to_bool_i1_v1(var_1780183158_args_map["--keep_current"]);
		}

		fun_1780183158_encode_file_i1_v1(
			var_1780183158_source_str,
			var_1780183158_args_map["--destination"],
			var_1780183158_target_segment_size_num,
			var_1780183158_max_attempts_num,
			var_1780183158_has_max_attempts_bool,
			var_1780183158_min_key_size_num,
			var_1780183158_max_key_size_num,
			var_1780183158_keep_best_bool,
			var_1780183158_keep_current_bool
		);

		return 0;
	}

	if (var_1780183158_mode_str == "decode")
	{
		if (
			var_1780183158_args_map.count("--destination") == 0 ||
			var_1780183158_args_map.count("--key") == 0
		)
		{
			std::cerr << "Decode requires --destination and --key\n";
			return 1;
		}

		fun_1780183158_decode_file_i1_v1(
			var_1780183158_source_str,
			var_1780183158_args_map["--destination"],
			var_1780183158_args_map["--key"]
		);

		return 0;
	}

	std::cerr << "Unknown mode. Use analyze, encode, or decode.\n";
	return 1;
}