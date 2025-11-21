# Bazel WORKSPACE 文件

workspace(name = "markup_parser")

load("@bazel_tools//tools/build_defs/repo:http.bzl", "http_archive")

# Google Test
http_archive(
    name = "com_google_googletest",
    urls = ["https://github.com/google/googletest/archive/v1.14.0.zip"],
    strip_prefix = "googletest-1.14.0",
)

# 如果需要其他依赖，在这里添加

