load("@com_google_protobuf//bazel:cc_proto_library.bzl", "cc_proto_library")
load("@com_google_protobuf//bazel:py_proto_library.bzl", "py_proto_library")

proto_library(
    name = "cdc_proto",
    srcs = ["cdc.proto"],
    visibility = ["//visibility:public"],
)

cc_proto_library(
    name = "cdc_cc_proto",
    deps = [":cdc_proto"],
    visibility = ["//visibility:public"],
)

py_proto_library(
    name = "cdc_py_pb2",
    deps = [":cdc_proto"],
    visibility = ["//visibility:public"],
)
