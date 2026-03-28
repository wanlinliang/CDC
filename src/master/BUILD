load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library")

cc_library(
    name = "master_service",
    srcs = ["master_service.cc"],
    hdrs = ["master_service.h"],
    deps = [
        "//proto:cdc_cc_proto",
        "@brpc//:brpc",
        
        "@babylon//:babylon",
    ],
    visibility = ["//visibility:public"],
)

cc_binary(
    name = "master_node",
    srcs = ["main.cc"],
    deps = [
        ":master_service",
        "@com_github_gflags_gflags//:gflags",
    ],
)
