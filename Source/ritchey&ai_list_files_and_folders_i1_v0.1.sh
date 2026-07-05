#!/bin/bash
# Description: Lists files, their SHA-256, and folders, recursively for a specified directory. Results can be limited to those containing keywords.
# Dependencies: find, sha256sum
# Usage: bash ritchey&ai_list_files_and_folders_i1_v0.1.sh --source '/source' --keywords 'test,example'

set -u

var_e16a0092_source_directory_str=""
var_e16a0092_keywords_raw_str=""
var_e16a0092_keywords_arr=()

fun_e16a0092_show_usage_i1_v1() {
    echo "Usage: $0 --source /path/to/directory [--keywords keyword1,keyword2,keyword3]" >&2
}

fun_e16a0092_check_dependency_i1_v1() {
    local var_e16a0092_command_name_str="$1"
    local var_e16a0092_package_name_str="$2"

    if ! command -v "$var_e16a0092_command_name_str" >/dev/null 2>&1; then
        echo "Error: Required command not found: $var_e16a0092_command_name_str" >&2
        echo "On Debian 12, try installing package: $var_e16a0092_package_name_str" >&2
        return 1
    fi

    return 0
}

fun_e16a0092_trim_string_i1_v1() {
    local var_e16a0092_input_str="$1"

    var_e16a0092_input_str="${var_e16a0092_input_str#"${var_e16a0092_input_str%%[![:space:]]*}"}"
    var_e16a0092_input_str="${var_e16a0092_input_str%"${var_e16a0092_input_str##*[![:space:]]}"}"

    printf '%s' "$var_e16a0092_input_str"
}

fun_e16a0092_path_matches_all_keywords_i1_v1() {
    local var_e16a0092_test_string_str="$1"
    local var_e16a0092_keyword_str=""
    local var_e16a0092_keyword_trimmed_str=""

    for var_e16a0092_keyword_str in "${var_e16a0092_keywords_arr[@]}"; do
        var_e16a0092_keyword_trimmed_str="$(fun_e16a0092_trim_string_i1_v1 "$var_e16a0092_keyword_str")"

        if [[ -n "$var_e16a0092_keyword_trimmed_str" ]]; then
            if [[ "$var_e16a0092_test_string_str" != *"$var_e16a0092_keyword_trimmed_str"* ]]; then
                return 1
            fi
        fi
    done

    return 0
}

fun_e16a0092_get_sha256_checksum_i1_v1() {
    local var_e16a0092_file_path_str="$1"
    local var_e16a0092_checksum_line_str=""

    var_e16a0092_checksum_line_str="$(sha256sum "$var_e16a0092_file_path_str" 2>/dev/null)"
    printf '%s\n' "${var_e16a0092_checksum_line_str%% *}"
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --source)
            shift
            if [[ $# -eq 0 ]]; then
                echo "Error: --source requires a directory path." >&2
                fun_e16a0092_show_usage_i1_v1
                exit 1
            fi
            var_e16a0092_source_directory_str="$1"
            shift
            ;;
        --keywords)
            shift
            if [[ $# -eq 0 ]]; then
                echo "Error: --keywords requires a comma-separated value." >&2
                fun_e16a0092_show_usage_i1_v1
                exit 1
            fi
            var_e16a0092_keywords_raw_str="$1"
            shift
            ;;
        *)
            echo "Error: Unknown argument: $1" >&2
            fun_e16a0092_show_usage_i1_v1
            exit 1
            ;;
    esac
done

if [[ -z "$var_e16a0092_source_directory_str" ]]; then
    echo "Error: --source is required." >&2
    fun_e16a0092_show_usage_i1_v1
    exit 1
fi

if [[ ! -d "$var_e16a0092_source_directory_str" ]]; then
    echo "Error: Directory does not exist: $var_e16a0092_source_directory_str" >&2
    exit 1
fi

fun_e16a0092_check_dependency_i1_v1 "find" "findutils" || exit 1
fun_e16a0092_check_dependency_i1_v1 "sha256sum" "coreutils" || exit 1

if [[ -n "$var_e16a0092_keywords_raw_str" ]]; then
    IFS=',' read -r -a var_e16a0092_keywords_arr <<< "$var_e16a0092_keywords_raw_str"
fi

find "$var_e16a0092_source_directory_str" -mindepth 1 \( -type f -o -type d \) -print0 | while IFS= read -r -d '' var_e16a0092_item_path_str; do
    if ! fun_e16a0092_path_matches_all_keywords_i1_v1 "$var_e16a0092_item_path_str"; then
        continue
    fi

    if [[ -d "$var_e16a0092_item_path_str" ]]; then
        printf 'Type: Folder, Path: %s\n' "$var_e16a0092_item_path_str"
    elif [[ -f "$var_e16a0092_item_path_str" ]]; then
        var_e16a0092_sha256_checksum_str="$(fun_e16a0092_get_sha256_checksum_i1_v1 "$var_e16a0092_item_path_str")"
        printf 'Type: File, Path: %s, SHA-256: %s\n' "$var_e16a0092_item_path_str" "$var_e16a0092_sha256_checksum_str"
    fi
done