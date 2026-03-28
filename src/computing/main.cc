#include <iostream>
#include <brpc/server.h>
#include "proto/cdc.pb.h"
#include <bthread/bthread.h>
#include "src/computing/matrix_math.h"
#include "src/computing/delay_simulator.h"
#include <chrono>

namespace cdc {
class WorkerNodeServiceImpl : public WorkerNodeService {
public:
    void ComputeSubtask(::google::protobuf::RpcController* controller,
                       const ::cdc::WorkerComputeRequest* request,
                       ::cdc::WorkerComputeResponse* response,
                       ::google::protobuf::Closure* done) override {
        brpc::ClosureGuard done_guard(done);
        
        long delay_us = DelaySimulator::CalculateDelayUs(
            request->delay_distribution().empty() ? "none" : request->delay_distribution(),
            request->delay_param() > 0 ? request->delay_param() : 1.0f,
            request->delay_seed()
        );
        
        if (delay_us > 0) {
            bthread_usleep(delay_us);
        }

        auto start = std::chrono::steady_clock::now();

        cdc::Matrix result;
        bool success = MatrixMath::Multiply(request->encoded_a(), request->encoded_b(), &result);
        
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double, std::milli> timer = end - start;

        if (success) {
            *response->mutable_result_matrix() = result;
            response->set_success(true);
        } else {
            response->set_success(false);
            response->set_error_message("Matrix multiplication failed (dimension mismatch?)");
        }
        response->set_elapsed_time_ms(timer.count());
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
