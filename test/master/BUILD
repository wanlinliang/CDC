load("@rules_cc//cc:defs.bzl", "cc_test")

cc_test(
    name = "master_test",
    size = "small",
    srcs = ["master_test.cc"],
    deps = [
        "//src/master:master_service",
        "@googletest//:gtest_main",
        "@brpc//:brpc",
    ],
)
