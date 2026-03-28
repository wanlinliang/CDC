#include "src/master/simple_mds_coder.h"
#include "src/master/matrix_algebra.h"
#include <cmath>
#include <butil/logging.h>

namespace cdc {

std::vector<EncodeResult> SimpleMDSCoder::Encode(const Matrix& matrix_a, const Matrix& matrix_b, int n, int k) {
    std::vector<EncodeResult> output;
    
    int sub_rows = std::ceil(static_cast<float>(matrix_a.rows()) / k);
    std::vector<Matrix> sub_matrices;
    
    for (int i = 0; i < k; ++i) {
        sub_matrices.push_back(MatrixAlgebra::ExtractRows(matrix_a, i * sub_rows, sub_rows));
    }

    // Encoding: A_i = sum( j=(1..k) ) of (i+1)^(j-1) * sub_A_j
    for (int i = 1; i <= n; ++i) {
        Matrix encoded_a = MatrixAlgebra::Scale(sub_matrices[0], 1.0f); // j=1, (idx 0), power=0 -> 1.0
        for (int j = 2; j <= k; ++j) {
            float coeff = std::pow(i, j - 1);
            Matrix scaled = MatrixAlgebra::Scale(sub_matrices[j - 1], coeff);
            encoded_a = MatrixAlgebra::Add(encoded_a, scaled);
        }

        EncodeResult res;
        res.task_id = i;
        res.encoded_a = encoded_a;
        res.encoded_b = matrix_b;
        output.push_back(res);
    }
    return output;
}

Matrix SimpleMDSCoder::Decode(const std::vector<DecodeInput>& results, int n, int k, int original_a_rows, int original_b_cols) {
    if (results.size() < k) {
        LOG(ERROR) << "Not enough results for decoding!";
        return Matrix();
    }

    std::vector<std::vector<float>> v_sub(k, std::vector<float>(k));
    for (int r = 0; r < k; ++r) {
        int x = results[r].task_id;
        for (int c = 0; c < k; ++c) {
            v_sub[r][c] = std::pow(x, c);
        }
    }

    std::vector<std::vector<float>> v_inv;
    if (!MatrixAlgebra::Invert(v_sub, v_inv)) {
        LOG(ERROR) << "Matrix inversion failed! Submatrix is singular.";
        return Matrix();
    }

    std::vector<Matrix> decoded_blocks;
    for (int r = 0; r < k; ++r) {
        Matrix block = MatrixAlgebra::Scale(results[0].result_matrix, v_inv[r][0]);
        for (int c = 1; c < k; ++c) {
            Matrix scaled = MatrixAlgebra::Scale(results[c].result_matrix, v_inv[r][c]);
            block = MatrixAlgebra::Add(block, scaled);
        }
        decoded_blocks.push_back(block);
    }

    Matrix final_result = MatrixAlgebra::VConcat(decoded_blocks, original_a_rows);
    final_result.set_cols(original_b_cols);
    return final_result;
}

} // namespace cdc
