#pragma once

#include "proto/cdc.pb.h"
#include <vector>

namespace cdc {

class MatrixAlgebra {
public:
    // Scale a matrix by a constant
    static Matrix Scale(const Matrix& m, float scalar);

    // Add two matrices (must be same dimensions)
    static Matrix Add(const Matrix& a, const Matrix& b);

    // Extract a contiguous block of rows
    static Matrix ExtractRows(const Matrix& m, int start_row, int num_rows);

    // Concatenate multiple matrices vertically
    static Matrix VConcat(const std::vector<Matrix>& matrices, int target_rows = -1);

    // Invert a square std::vector matrix (Gauss-Jordan)
    static bool Invert(const std::vector<std::vector<float>>& input, std::vector<std::vector<float>>& output);
};

} // namespace cdc
