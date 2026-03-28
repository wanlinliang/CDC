#pragma once

#include "proto/cdc.pb.h"
#include <brpc/server.h>
#include <bthread/bthread.h>
#include "babylon/any.h"
#include "babylon/concurrent/transient_topic.h"

namespace cdc {

class MasterNodeServiceImpl : public MasterNodeService {
public:
    MasterNodeServiceImpl() {}
    virtual ~MasterNodeServiceImpl() {}

    virtual void ProcessTask(google::protobuf::RpcController* cntl_base,
                             const MasterComputeRequest* request,
                             MasterComputeResponse* response,
                             google::protobuf::Closure* done) override;
};

} // namespace cdc
