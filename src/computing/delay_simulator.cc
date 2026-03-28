#include "src/computing/delay_simulator.h"
#include <random>
#include <math.h>

namespace cdc {

long DelaySimulator::CalculateDelayUs(const std::string& distribution, float param, int seed) {
    if (distribution == "none") {
        return 0;
    }

    std::mt19937 gen(seed);

    if (distribution == "exponential") {
        // param is lambda (rate). Expected delay = 1/lambda ms
        std::exponential_distribution<double> d(param);
        double delay_ms = d(gen);
        return static_cast<long>(delay_ms * 1000.0);
    } else if (distribution == "pareto") {
        // pareto using inverse transform sampling
        std::uniform_real_distribution<double> d(0.0, 1.0);
        double u = d(gen);
        // param is alpha. scale assumes xm = 10.0 ms base wait time
        double xm = 10.0;
        double delay_ms = xm / std::pow(u, 1.0 / param);
        return static_cast<long>(delay_ms * 1000.0);
    }
    
    return 0; // fallback
}

} // namespace cdc
