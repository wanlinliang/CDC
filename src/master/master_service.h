#pragma once

#include "proto/cdc.pb.h"
#include <brpc/server.h>
#include <bthread/bthread.h>
#include <atomic>
#include <string>
#include <vector>

namespace cdc {

class MasterNodeServiceImpl : public MasterNodeService {
public:
    MasterNodeServiceImpl() {}
    virtual ~MasterNodeServiceImpl() {}

    virtual void ProcessTask(google::protobuf::RpcController* cntl_base,
                             const MasterComputeRequest* request,
                             MasterComputeResponse* response,
                             google::protobuf::Closure* done) override;

    // A helper method or configure to inject worker endpoints.
    // For now we assume a static list or discovery mechanism.
    void SetWorkerEndpoints(const std::vector<std::string>& endpoints) {
        worker_endpoints_ = endpoints;
    }

private:
    std::vector<std::string> worker_endpoints_;
};

} // namespace cdc
