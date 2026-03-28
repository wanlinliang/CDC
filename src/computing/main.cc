#include <iostream>
#include <brpc/server.h>
#include "proto/cdc.pb.h"
#include <bthread/bthread.h>

namespace cdc {
class WorkerNodeServiceImpl : public WorkerNodeService {
public:
    void ComputeSubtask(::google::protobuf::RpcController* controller,
                       const ::cdc::WorkerComputeRequest* request,
                       ::cdc::WorkerComputeResponse* response,
                       ::google::protobuf::Closure* done) override {
        brpc::ClosureGuard done_guard(done);
        
        std::cout << "WorkerNode received subtask with seed " 
                  << request->delay_seed() << " and distribution " 
                  << request->delay_distribution() << std::endl;
        
        // Phase 1 Mock up. E.g., block the thread for random delay
        // bthread_usleep(1000 * params);
        
        response->set_success(true);
    }
};
}  // namespace cdc

int main(int argc, char* argv[]) {
    brpc::Server server;
    cdc::WorkerNodeServiceImpl worker_service_impl;
    
    if (server.AddService(&worker_service_impl, brpc::SERVER_DOESNT_OWN_SERVICE) != 0) {
        std::cerr << "Fail to add Worker service" << std::endl;
        return -1;
    }
    
    brpc::ServerOptions options;
    if (server.Start(8001, &options) != 0) {
        std::cerr << "Fail to start Worker Server" << std::endl;
        return -1;
    }
    
    std::cout << "Worker Node started on port 8001" << std::endl;
    server.RunUntilAskedToQuit();
    return 0;
}
