load("@rules_cc//cc:defs.bzl", "cc_test")

cc_test(
    name = "worker_test",
    srcs = ["worker_test.cc"],
    size = "small",
    deps = [
        "//src/computing:matrix_math",
        "//src/computing:delay_simulator",
        "@googletest//:gtest_main",
    ],
)
