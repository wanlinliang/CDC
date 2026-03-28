#pragma once
#include <string>

namespace cdc {

class DelaySimulator {
public:
    // Calculates a simulated delay in microseconds based on the distribution
    // Supported distributions: "exponential", "pareto", "none"
    static long CalculateDelayUs(const std::string& distribution, float param, int seed);
};

} // namespace cdc
