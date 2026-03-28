#include <gtest/gtest.h>
#include "src/master/master_service.h"
#include <brpc/channel.h>
#include <brpc/server.h>

TEST(MasterServiceTest, BasicRequest) {
    brpc::Server server;
    cdc::MasterNodeServiceImpl service;
    EXPECT_EQ(server.AddService(&service, brpc::SERVER_DOESNT_OWN_SERVICE), 0);
    
    brpc::ServerOptions options;
    EXPECT_EQ(server.Start(8002, &options), 0);

    brpc::Channel channel;
    brpc::ChannelOptions coptions;
    EXPECT_EQ(channel.Init("0.0.0.0:8002", &coptions), 0);

    cdc::MasterNodeService_Stub stub(&channel);
    cdc::MasterComputeRequest request;
    cdc::MasterComputeResponse response;
    brpc::Controller cntl;

    request.set_n(5);
    request.set_k(3);

    stub.ProcessTask(&cntl, &request, &response, nullptr);

    EXPECT_FALSE(cntl.Failed());
    EXPECT_TRUE(response.success());

    server.Stop(0);
    server.Join();
}
