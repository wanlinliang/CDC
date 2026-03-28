#include "src/computing/matrix_math.h"

namespace cdc {

bool MatrixMath::Multiply(const cdc::Matrix& a, const cdc::Matrix& b, cdc::Matrix* result) {
    if (a.cols() != b.rows()) {
        return false;
    }
    
    result->set_rows(a.rows());
    result->set_cols(b.cols());
    result->clear_data();
    result->mutable_data()->Reserve(a.rows() * b.cols());

    // Simple O(N^3) Matrix Multiplication
    for (int i = 0; i < a.rows(); ++i) {
        for (int j = 0; j < b.cols(); ++j) {
            float sum = 0.0f;
            for (int k = 0; k < a.cols(); ++k) {
                float a_val = a.data(i * a.cols() + k);
                float b_val = b.data(k * b.cols() + j);
                sum += a_val * b_val;
            }
            result->add_data(sum);
        }
    }
    return true;
}

} // namespace cdc
