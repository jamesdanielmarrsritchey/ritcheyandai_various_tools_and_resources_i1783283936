// ritcheyandai_balloon_input_i1778949589_v0.1.cpp
//
// Ritchey&AI Balloon Input i1778949589 v0.1
// (ritcheyandai_balloon_input_i1778949589_v0.1)
//
// Compile:
// sudo apt update
// sudo apt install libssl-dev
// g++ -std=c++17 -O2 ritcheyandai_balloon_input_i1778949589_v0.1.cpp -o ritcheyandai_balloon_input_i1778949589_v0.1 -lcrypto

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <openssl/evp.h>

std::vector<unsigned char> fun_a83f91c2_hash_data_i1778949589_v0_1(
    const std::vector<unsigned char>& var_a83f91c2_input_arr,
    const EVP_MD* var_a83f91c2_algorithm_uns
) {
    std::vector<unsigned char> var_a83f91c2_output_arr(
        EVP_MD_size(var_a83f91c2_algorithm_uns)
    );

    EVP_MD_CTX* var_a83f91c2_context_uns = EVP_MD_CTX_new();

    if (var_a83f91c2_context_uns == nullptr) {
        throw std::runtime_error("Failed to create hash context.");
    }

    unsigned int var_a83f91c2_output_length_num = 0;

    if (
        EVP_DigestInit_ex(
            var_a83f91c2_context_uns,
            var_a83f91c2_algorithm_uns,
            nullptr
        ) != 1 ||

        EVP_DigestUpdate(
            var_a83f91c2_context_uns,
            var_a83f91c2_input_arr.data(),
            var_a83f91c2_input_arr.size()
        ) != 1 ||

        EVP_DigestFinal_ex(
            var_a83f91c2_context_uns,
            var_a83f91c2_output_arr.data(),
            &var_a83f91c2_output_length_num
        ) != 1
    ) {
        EVP_MD_CTX_free(var_a83f91c2_context_uns);

        throw std::runtime_error("Hashing failed.");
    }

    EVP_MD_CTX_free(var_a83f91c2_context_uns);

    var_a83f91c2_output_arr.resize(
        var_a83f91c2_output_length_num
    );

    return var_a83f91c2_output_arr;
}

std::vector<std::vector<unsigned char>>
fun_a83f91c2_split_into_chunks_i1778949589_v0_1(
    const std::vector<unsigned char>& var_a83f91c2_input_arr,
    size_t var_a83f91c2_chunk_count_num
) {
    std::vector<std::vector<unsigned char>>
        var_a83f91c2_chunks_arr;

    size_t var_a83f91c2_base_size_num =
        var_a83f91c2_input_arr.size() /
        var_a83f91c2_chunk_count_num;

    size_t var_a83f91c2_remainder_num =
        var_a83f91c2_input_arr.size() %
        var_a83f91c2_chunk_count_num;

    size_t var_a83f91c2_position_num = 0;

    for (
        size_t var_a83f91c2_index_num = 0;
        var_a83f91c2_index_num < var_a83f91c2_chunk_count_num;
        var_a83f91c2_index_num++
    ) {
        size_t var_a83f91c2_current_size_num =
            var_a83f91c2_base_size_num;

        if (
            var_a83f91c2_index_num <
            var_a83f91c2_remainder_num
        ) {
            var_a83f91c2_current_size_num++;
        }

        std::vector<unsigned char>
            var_a83f91c2_chunk_arr(
                var_a83f91c2_input_arr.begin() +
                    var_a83f91c2_position_num,

                var_a83f91c2_input_arr.begin() +
                    var_a83f91c2_position_num +
                    var_a83f91c2_current_size_num
            );

        var_a83f91c2_chunks_arr.push_back(
            var_a83f91c2_chunk_arr
        );

        var_a83f91c2_position_num +=
            var_a83f91c2_current_size_num;
    }

    return var_a83f91c2_chunks_arr;
}

void fun_a83f91c2_show_help_i1778949589_v0_1() {
    std::cerr
        << "Ritchey&AI Balloon Input i1778949589 v0.1\n\n"

        << "Usage:\n"
        << "  ./ritcheyandai_balloon_input_i1778949589_v0.1 "
        << "--algorithm sha256|sha512 "
        << "--expansions NUMBER\n\n"

        << "Reads input from stdin.\n"
        << "Writes raw binary output to stdout.\n\n"

        << "Example:\n"
        << "  echo -n \"hello\" | "
        << "./ritcheyandai_balloon_input_i1778949589_v0.1 "
        << "--algorithm sha256 "
        << "--expansions 3 "
        << "> output.bin\n";
}

int main(
    int var_a83f91c2_argument_count_num,
    char* var_a83f91c2_argument_values_arr[]
) {
    std::string var_a83f91c2_algorithm_name_str =
        "sha256";

    int var_a83f91c2_expansions_num = 1;

    for (
        int var_a83f91c2_index_num = 1;
        var_a83f91c2_index_num <
            var_a83f91c2_argument_count_num;
        var_a83f91c2_index_num++
    ) {
        std::string var_a83f91c2_argument_str =
            var_a83f91c2_argument_values_arr[
                var_a83f91c2_index_num
            ];

        if (
            var_a83f91c2_argument_str ==
                "--algorithm" &&
            var_a83f91c2_index_num + 1 <
                var_a83f91c2_argument_count_num
        ) {
            var_a83f91c2_algorithm_name_str =
                var_a83f91c2_argument_values_arr[
                    ++var_a83f91c2_index_num
                ];
        }

        else if (
            var_a83f91c2_argument_str ==
                "--expansions" &&
            var_a83f91c2_index_num + 1 <
                var_a83f91c2_argument_count_num
        ) {
            var_a83f91c2_expansions_num =
                std::stoi(
                    var_a83f91c2_argument_values_arr[
                        ++var_a83f91c2_index_num
                    ]
                );
        }

        else if (
            var_a83f91c2_argument_str ==
            "--help"
        ) {
            fun_a83f91c2_show_help_i1778949589_v0_1();

            return 0;
        }

        else {
            std::cerr
                << "Unknown or incomplete argument: "
                << var_a83f91c2_argument_str
                << "\n";

            fun_a83f91c2_show_help_i1778949589_v0_1();

            return 1;
        }
    }

    if (
        var_a83f91c2_expansions_num < 1
    ) {
        std::cerr
            << "Error: --expansions must be "
            << "1 or greater.\n";

        return 1;
    }

    const EVP_MD* var_a83f91c2_algorithm_uns =
        nullptr;

    if (
        var_a83f91c2_algorithm_name_str ==
        "sha256"
    ) {
        var_a83f91c2_algorithm_uns =
            EVP_sha256();
    }

    else if (
        var_a83f91c2_algorithm_name_str ==
        "sha512"
    ) {
        var_a83f91c2_algorithm_uns =
            EVP_sha512();
    }

    else {
        std::cerr
            << "Error: --algorithm must be "
            << "sha256 or sha512.\n";

        return 1;
    }

    try {
        std::vector<unsigned char>
            var_a83f91c2_input_arr(
                std::istreambuf_iterator<char>(
                    std::cin
                ),
                std::istreambuf_iterator<char>()
            );

        std::vector<unsigned char>
            var_a83f91c2_current_arr =
                fun_a83f91c2_hash_data_i1778949589_v0_1(
                    var_a83f91c2_input_arr,
                    var_a83f91c2_algorithm_uns
                );

        for (
            int var_a83f91c2_expansion_num = 1;
            var_a83f91c2_expansion_num <=
                var_a83f91c2_expansions_num;
            var_a83f91c2_expansion_num++
        ) {
            size_t var_a83f91c2_chunk_count_num =
                static_cast<size_t>(
                    var_a83f91c2_expansion_num * 2
                );

            std::vector<
                std::vector<unsigned char>
            >
            var_a83f91c2_chunks_arr =
                fun_a83f91c2_split_into_chunks_i1778949589_v0_1(
                    var_a83f91c2_current_arr,
                    var_a83f91c2_chunk_count_num
                );

            std::vector<unsigned char>
                var_a83f91c2_expanded_arr;

            for (
                size_t var_a83f91c2_chunk_index_num = 0;
                var_a83f91c2_chunk_index_num <
                    var_a83f91c2_chunks_arr.size();
                var_a83f91c2_chunk_index_num++
            ) {
                std::vector<unsigned char>
                    var_a83f91c2_chunk_hash_arr =
                        fun_a83f91c2_hash_data_i1778949589_v0_1(
                            var_a83f91c2_chunks_arr[
                                var_a83f91c2_chunk_index_num
                            ],
                            var_a83f91c2_algorithm_uns
                        );

                var_a83f91c2_expanded_arr.insert(
                    var_a83f91c2_expanded_arr.end(),
                    var_a83f91c2_chunk_hash_arr.begin(),
                    var_a83f91c2_chunk_hash_arr.end()
                );
            }

            var_a83f91c2_current_arr =
                var_a83f91c2_expanded_arr;
        }

        std::cout.write(
            reinterpret_cast<const char*>(
                var_a83f91c2_current_arr.data()
            ),
            var_a83f91c2_current_arr.size()
        );

        return 0;
    }

    catch (
        const std::exception&
            var_a83f91c2_error_obj
    ) {
        std::cerr
            << "Error: "
            << var_a83f91c2_error_obj.what()
            << "\n";

        return 1;
    }
}