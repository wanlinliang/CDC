load("@rules_cc//cc:defs.bzl", "cc_binary")

cc_binary(
    name = "cdc_master",
    srcs = ["main.cc"],
    deps = [
        "//proto:cdc_cc_proto",
        "@brpc//:brpc",
    ],
    visibility = ["//visibility:public"],
)
