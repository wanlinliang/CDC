load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library")

cc_library(
    name = "matrix_algebra",
    srcs = ["matrix_algebra.cc"],
    hdrs = ["matrix_algebra.h"],
    deps = [
        "//proto:cdc_cc_proto",
    ],
    visibility = ["//visibility:public"],
)

cc_library(
    name = "simple_mds_coder",
    srcs = ["simple_mds_coder.cc"],
    hdrs = [
        "simple_mds_coder.h",
        "coder.h",
    ],
    deps = [
        ":matrix_algebra",
        "//proto:cdc_cc_proto",
        "@brpc//:brpc",
    ],
    visibility = ["//visibility:public"],
)

cc_library(
    name = "master_service",
    srcs = ["master_service.cc"],
    hdrs = [
        "master_service.h",
        "coder_factory.h",
    ],
    deps = [
        "//proto:cdc_cc_proto",
        ":simple_mds_coder",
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
