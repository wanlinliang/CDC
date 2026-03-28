load("@bazel_tools//tools/build_defs/repo:git.bzl", "git_repository")
load("@bazel_tools//tools/build_defs/repo:http.bzl", "http_archive")

def _non_module_deps_impl(ctx):
    git_repository(
        name = "brpc",
        remote = "https://github.com/apache/brpc.git",
        tag = "1.16.0",
        patch_cmds = [
            "sed -i 's|@bazel_tools//tools/osx:darwin|@platforms//os:macos|g' BUILD.bazel",
            "sed -i 's|@com_google_protobuf//:protoc_lib|@com_google_protobuf//src/google/protobuf/compiler:protoc_lib|g' BUILD.bazel",
        ],
    )

    git_repository(
        name = "babylon",
        remote = "https://github.com/baidu/babylon.git",
        commit = "67cd1491ae46527f9c29565e937f23cf238c3747",
        patch_cmds = [
            "sed -i 's|@boost//:preprocessor|@boost.preprocessor//:boost.preprocessor|g' BUILD.bazel",
            "sed -i 's|@boost//:spirit|@boost.spirit//:boost.spirit|g' BUILD.bazel",
        ],
    )

    http_archive(
        name = "com_github_google_leveldb",
        build_file_content = """
package(default_visibility = ["//visibility:public"])

config_setting(
    name = "darwin",
    values = {"cpu": "darwin"},
    visibility = ["//visibility:public"],
)

SOURCES = [
    "db/builder.cc",
    "db/c.cc",
    "db/dbformat.cc",
    "db/db_impl.cc",
    "db/db_iter.cc",
    "db/dumpfile.cc",
    "db/filename.cc",
    "db/log_reader.cc",
    "db/log_writer.cc",
    "db/memtable.cc",
    "db/repair.cc",
    "db/table_cache.cc",
    "db/version_edit.cc",
    "db/version_set.cc",
    "db/write_batch.cc",
    "table/block_builder.cc",
    "table/block.cc",
    "table/filter_block.cc",
    "table/format.cc",
    "table/iterator.cc",
    "table/merger.cc",
    "table/table_builder.cc",
    "table/table.cc",
    "table/two_level_iterator.cc",
    "util/arena.cc",
    "util/bloom.cc",
    "util/cache.cc",
    "util/coding.cc",
    "util/comparator.cc",
    "util/crc32c.cc",
    "util/env.cc",
    "util/env_posix.cc",
    "util/filter_policy.cc",
    "util/hash.cc",
    "util/histogram.cc",
    "util/logging.cc",
    "util/options.cc",
    "util/status.cc",
    "port/port_posix.cc",
    "port/port_posix_sse.cc",
    "helpers/memenv/memenv.cc",
]

cc_library(
    name = "leveldb",
    srcs = SOURCES,
    hdrs = glob([ 
        "helpers/memenv/*.h",
        "util/*.h",
        "port/*.h",
        "port/win/*.h",
        "table/*.h",
        "db/*.h",
        "include/leveldb/*.h"
    ],
    exclude = [
            "**/*test.*",
    ]),
    includes = [
        "include/",
    ],
    copts = [
        "-fno-builtin-memcmp",
        "-DLEVELDB_PLATFORM_POSIX=1",
        "-DLEVELDB_ATOMIC_PRESENT",
    ],
    defines = [
        "LEVELDB_PLATFORM_POSIX",
    ] + select({
        ":darwin": ["OS_MACOSX"],
        "//conditions:default": [],
    }),
)

""",
        strip_prefix = "leveldb-a53934a3ae1244679f812d998a4f16f2c7f309a6",
        urls = ["https://github.com/google/leveldb/archive/a53934a3ae1244679f812d998a4f16f2c7f309a6.tar.gz"],
    )

non_module_deps = module_extension(
    implementation = _non_module_deps_impl,
)