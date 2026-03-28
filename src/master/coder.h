#pragma once

#include "proto/cdc.pb.h"
#include <vector>
#include <string>
#include <memory>

namespace cdc {

struct EncodeResult {
    int task_id;
    Matrix encoded_a;
    Matrix encoded_b;
};

struct DecodeInput {
    int task_id; // The index matching the task_id from EncodeResult
    Matrix result_matrix;
};

class Coder {
public:
    virtual ~Coder() = default;

    // Encodes matrix_a and matrix_b into n tasks.
    virtual std::vector<EncodeResult> Encode(const Matrix& matrix_a, const Matrix& matrix_b, int n, int k) = 0;

    // Decodes k results to reconstruct the final A*B matrix product.
    // original_rows/cols of matrix A are needed to un-pad the final result.
    virtual Matrix Decode(const std::vector<DecodeInput>& results, int n, int k, int original_a_rows, int original_b_cols) = 0;
};

} // namespace cdc
