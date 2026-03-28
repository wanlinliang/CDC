load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library", "cc_test")

cc_library(
    name = "matrix_math",
    srcs = ["matrix_math.cc"],
    hdrs = ["matrix_math.h"],
    deps = [
        "//proto:cdc_cc_proto",
        "@com_github_gflags_gflags//:gflags",
        "@com_github_google_glog//:glog",
    ],
    visibility = ["//visibility:public"],
)

cc_library(
    name = "delay_simulator",
    srcs = ["delay_simulator.cc"],
    hdrs = ["delay_simulator.h"],
    deps = [
        "@com_github_gflags_gflags//:gflags",
        "@com_github_google_glog//:glog",
    ],
    visibility = ["//visibility:public"],
)

cc_binary(
    name = "computing_node",
    srcs = ["main.cc"],
    deps = [
        "//proto:cdc_cc_proto",
        "@com_github_apache_brpc//:brpc",
        ":matrix_math",
        ":delay_simulator",
        "@com_github_gflags_gflags//:gflags",
        "@com_github_google_glog//:glog",
    ],
)
