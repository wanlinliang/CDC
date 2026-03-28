#include <iostream>
#include <brpc/server.h>
#include "proto/cdc.pb.h"

namespace cdc {
class MasterNodeServiceImpl : public MasterNodeService {
public:
    void ProcessTask(::google::protobuf::RpcController* controller,
                     const ::cdc::MasterComputeRequest* request,
                     ::cdc::MasterComputeResponse* response,
                     ::google::protobuf::Closure* done) override {
        brpc::ClosureGuard done_guard(done);
        
        std::cout << "MasterNode received task with coding params n=" 
                  << request->n() << ", k=" << request->k() << std::endl;
        
        // Phase 1 Mock up
        response->set_success(true);
    }
};
}  // namespace cdc

int main(int argc, char* argv[]) {
    brpc::Server server;
    cdc::MasterNodeServiceImpl master_service_impl;
    
    if (server.AddService(&master_service_impl, brpc::SERVER_DOESNT_OWN_SERVICE) != 0) {
        std::cerr << "Fail to add Master service" << std::endl;
        return -1;
    }
    
    brpc::ServerOptions options;
    if (server.Start(8000, &options) != 0) {
        std::cerr << "Fail to start Master Server" << std::endl;
        return -1;
    }
    
    std::cout << "Master Node started on port 8000" << std::endl;
    server.RunUntilAskedToQuit();
    return 0;
}
