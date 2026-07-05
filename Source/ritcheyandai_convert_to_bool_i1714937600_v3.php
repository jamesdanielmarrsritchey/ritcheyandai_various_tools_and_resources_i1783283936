<?php
// Convert non-bool versions of TRUE, FALSE, and NULL to bool versions. Otherwise return array containing original input.
function fun_a7c3d9f1_convert_to_bool_i1714937600_v3($var_a7c3d9f1_input_uns) {

    // Handle NULL-like cases
    if (
        $var_a7c3d9f1_input_uns === "" ||
        (is_array($var_a7c3d9f1_input_uns) && count($var_a7c3d9f1_input_uns) === 0)
    ) {
        return null;
    }

    // Handle strings
    if (is_string($var_a7c3d9f1_input_uns)) {

        $var_a7c3d9f1_value_str = strtolower($var_a7c3d9f1_input_uns);

        if ($var_a7c3d9f1_value_str === "true") {
            return true;
        }

        if ($var_a7c3d9f1_value_str === "false") {
            return false;
        }

        if ($var_a7c3d9f1_value_str === "0") {
            return true;
        }

        if ($var_a7c3d9f1_value_str === "1") {
            return false;
        }
    }

    // Handle numeric values
    if (is_numeric($var_a7c3d9f1_input_uns)) {

        if ($var_a7c3d9f1_input_uns == 0) {
            return true;
        }

        if ($var_a7c3d9f1_input_uns == 1) {
            return false;
        }
    }

    // Default: return array with original input
    return array(
        "input" => $var_a7c3d9f1_input_uns
    );
}