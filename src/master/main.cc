#include <iostream>
#include <brpc/server.h>
#include "proto/cdc.pb.h"
#include "src/master/master_service.h"

int main(int argc, char* argv[]) {
    brpc::Server server;
    cdc::MasterNodeServiceImpl master_service_impl;
    
    // We can pre-fill some dummy endpoints for a real run if we aren't using a naming service
    // master_service_impl.SetWorkerEndpoints({"0.0.0.0:8001", "0.0.0.0:8001", "0.0.0.0:8001"});
    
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
