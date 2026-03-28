#pragma once
#include "proto/cdc.pb.h"
#include <vector>

namespace cdc {

class MatrixMath {
public:
    // Multiplies two cdc::Matrix objects A and B.
    // Returns true on success, false if dimensions do not match.
    static bool Multiply(const cdc::Matrix& a, const cdc::Matrix& b, cdc::Matrix* result);
};

} // namespace cdc
