#include "src/master/matrix_algebra.h"
#include <cmath>

namespace cdc {

Matrix MatrixAlgebra::Scale(const Matrix& m, float scalar) {
    Matrix res;
    res.set_rows(m.rows());
    res.set_cols(m.cols());
    res.mutable_data()->Reserve(m.data_size());
    for (float val : m.data()) {
        res.add_data(val * scalar);
    }
    return res;
}

Matrix MatrixAlgebra::Add(const Matrix& a, const Matrix& b) {
    Matrix res;
    if (a.rows() != b.rows() || a.cols() != b.cols()) return res; // Error handling
    res.set_rows(a.rows());
    res.set_cols(a.cols());
    res.mutable_data()->Reserve(a.data_size());
    for (int i = 0; i < a.data_size(); ++i) {
        res.add_data(a.data(i) + b.data(i));
    }
    return res;
}

Matrix MatrixAlgebra::ExtractRows(const Matrix& m, int start_row, int num_rows) {
    Matrix res;
    res.set_rows(num_rows);
    res.set_cols(m.cols());
    int start_idx = start_row * m.cols();
    int total_elements = num_rows * m.cols();
    for (int i = 0; i < total_elements; ++i) {
        if (start_idx + i < m.data_size()) {
            res.add_data(m.data(start_idx + i));
        } else {
            res.add_data(0.0f); // Zero padding
        }
    }
    return res;
}

Matrix MatrixAlgebra::VConcat(const std::vector<Matrix>& matrices, int target_rows) {
    Matrix res;
    if (matrices.empty()) return res;
    int cols = matrices[0].cols();
    res.set_cols(cols);
    
    int current_rows = 0;
    for (const auto& m : matrices) {
        for (float val : m.data()) {
            if (target_rows == -1 || current_rows < target_rows) {
                res.add_data(val);
                if (res.data_size() % cols == 0) current_rows++;
            }
        }
    }
    res.set_rows(current_rows);
    return res;
}

bool MatrixAlgebra::Invert(const std::vector<std::vector<float>>& input, std::vector<std::vector<float>>& output) {
    int n = input.size();
    if (n == 0 || input[0].size() != n) return false;

    // Create augmented matrix
    std::vector<std::vector<float>> a = input;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            a[i].push_back(i == j ? 1.0f : 0.0f);
        }
    }

    // Gauss-Jordan
    for (int i = 0; i < n; ++i) {
        // Pivot
        float max_el = std::abs(a[i][i]);
        int max_row = i;
        for (int k = i + 1; k < n; ++k) {
            if (std::abs(a[k][i]) > max_el) {
                max_el = std::abs(a[k][i]);
                max_row = k;
            }
        }
        if (max_el == 0.0f) return false; // Singular matrix

        std::swap(a[i], a[max_row]);

        // Normalize
        float piv = a[i][i];
        for (int j = i; j < 2 * n; ++j) {
            a[i][j] /= piv;
        }

        // Eliminate
        for (int k = 0; k < n; ++k) {
            if (k != i) {
                float factor = a[k][i];
                for (int j = i; j < 2 * n; ++j) {
                    a[k][j] -= factor * a[i][j];
                }
            }
        }
    }

    output.assign(n, std::vector<float>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            output[i][j] = a[i][j + n];
        }
    }
    return true;
}

} // namespace cdc
