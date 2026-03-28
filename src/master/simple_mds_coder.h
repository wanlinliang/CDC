#pragma once

#include "src/master/coder.h"

namespace cdc {

class SimpleMDSCoder : public Coder {
public:
    virtual std::vector<EncodeResult> Encode(const Matrix& matrix_a, const Matrix& matrix_b, int n, int k) override;
    virtual Matrix Decode(const std::vector<DecodeInput>& results, int n, int k, int original_a_rows, int original_b_cols) override;
};

} // namespace cdc
