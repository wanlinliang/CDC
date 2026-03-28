#pragma once

#include "src/master/simple_mds_coder.h"
#include <memory>
#include <string>

namespace cdc {

class CoderFactory {
public:
    static std::unique_ptr<Coder> Create(const std::string& name) {
        if (name == "simpleMDS") {
            return std::make_unique<SimpleMDSCoder>();
        }
        return nullptr;
    }
};

} // namespace cdc
