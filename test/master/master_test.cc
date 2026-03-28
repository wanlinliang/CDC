#include <gtest/gtest.h>
#include "src/master/master_service.h"
#include <brpc/channel.h>
#include <brpc/server.h>
#include <butil/time.h>

TEST(MasterIntegrationTest, E2E_MDS_Math) {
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

    // We do a (n=3, k=2) code
    request.set_n(3);
    request.set_k(2);

    // Matrix A: 2x2.  [ [2], [4] ]
    cdc::Matrix* a = request.mutable_matrix_a();
    a->set_rows(2);
    a->set_cols(1);
    a->add_data(2.0f);
    a->add_data(4.0f);

    // Matrix B: 1x1.  [ [3] ]
    cdc::Matrix* b = request.mutable_matrix_b();
    b->set_rows(1);
    b->set_cols(1);
    b->add_data(3.0f);

    // Expected Output should be [ [6], [12] ]

    stub.ProcessTask(&cntl, &request, &response, nullptr);

    EXPECT_FALSE(cntl.Failed()) << cntl.ErrorText();
    EXPECT_TRUE(response.success()) << response.error_message();

    if (response.success()) {
        const cdc::Matrix& res = response.result_matrix();
        EXPECT_EQ(res.rows(), 2);
        EXPECT_EQ(res.cols(), 1);
        EXPECT_EQ(res.data_size(), 2);
        if (res.data_size() == 2) {
            EXPECT_NEAR(res.data(0), 6.0f, 0.01f);
            LOG(INFO) << "Result[0]: " << res.data(0);
            EXPECT_NEAR(res.data(1), 12.0f, 0.01f);
        }
    }

    server.Stop(0);
    server.Join();
}
