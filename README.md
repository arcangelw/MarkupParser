# MarkupParser

一个基于 C++ 核心层、支持多平台的标记语言解析和转换框架。

## 📋 项目概述

MarkupParser 是一个高性能、可扩展的标记语言解析框架，支持 HTML、Markdown 等格式的解析和转换，以及富文本渲染。

### 核心特性

- 🚀 **同级转换能力**：通过统一的 Document Model，实现任意格式之间的同级转换（HTML ↔ Markdown ↔ 富文本 ↔ RTF 等）
- 🔌 **插件化架构**：解析器、序列化器、标签处理器均采用插件化设计，支持热插拔
- 🛡️ **线程安全**：整个框架实现线程安全，支持多线程并发操作
- ⚡ **高性能**：C++ 核心层实现，性能优异
- 🎯 **平台无关**：C++ 核心层可移植到任何支持 C++ 的平台
- 📱 **Swift 支持**：完整的 Swift Concurrency 支持（async/await, actors, structured concurrency）
- 🔧 **构建灵活**：同时支持 Swift Package Manager 和 Bazel 两种构建系统

## 🏗️ 架构设计

```
┌─────────────────────────────────────────────────────────┐
│                    输入格式（插件化解析器）                │
│  HTML │ Markdown │ 富文本 │ RTF │ ...                    │
└────────────────────┬────────────────────────────────────┘
                     │
                     ▼
        ┌──────────────────────────────┐
        │  Document Model (C++ 核心层) │
        │  • 平台无关的文档树结构        │
        │  • 不可变设计，线程安全        │
        └────────────┬─────────────────┘
                     │
        ┌────────────┴────────────┐
        │                         │
        ▼                         ▼
┌──────────────┐        ┌──────────────┐
│ 序列化器插件  │        │  渲染器插件   │
└──────┬───────┘        └──────┬───────┘
       │                       │
       ▼                       ▼
┌──────────────┐        ┌──────────────┐
│  输出格式    │        │  富文本输出   │
└──────────────┘        └──────────────┘
```

### 设计原则

1. **最简化原则（KISS）**：保持每个模块职责单一、接口简洁
2. **模块化设计**：每个功能模块独立，低耦合高内聚
3. **插件热插拔式可扩展**：所有功能通过插件实现，支持运行时动态加载
4. **禁止硬编码**：所有配置、映射关系通过配置文件或注册机制管理
5. **线程安全**：支持多线程并发操作

## 📚 文档

- [架构设计文档](docs/ARCHITECTURE.md) - 完整的架构设计说明
- [核心架构文档](docs/CORE_ARCHITECTURE.md) - C++ 核心层设计
- [Swift 平台实现文档](docs/PLATFORM_SWIFT.md) - Swift 平台实现和 API 设计
- [开发规范文档](docs/DEVELOPMENT_GUIDE.md) - 开发流程和规范
- [更新日志](CHANGELOG.md) - 项目更新历史

## 🚀 快速开始

### 使用 Swift Package Manager

```swift
dependencies: [
    .package(url: "https://github.com/arcangelw/MarkupParser.git", from: "1.0.0")
]
```

### 使用 Bazel

```python
# WORKSPACE
load("@bazel_tools//tools/build_defs/repo:git.bzl", "git_repository")

git_repository(
    name = "markup_parser",
    remote = "https://github.com/arcangelw/MarkupParser.git",
    tag = "1.0.0",
)
```

## 💻 使用示例

### Swift API

```swift
import MarkupParser

// 创建解析器实例
let parser = MarkupParser()

// 渲染 HTML 为富文本
let html = "<h1>Hello, World!</h1>"
let attributedString = try await parser.renderHTML(html)

// HTML → Markdown 转换
let markdown = try await parser.convertHTMLToMarkdown(html)

// Markdown → HTML 转换
let html2 = try await parser.convertMarkdownToHTML("# Title\n")
```

## 🛠️ 开发

### 构建要求

- **C++**: C++17 或更高
- **Swift**: Swift 5.9+（推荐 Swift 6.0+）
- **平台**: iOS 13.0+, macOS 10.15+, watchOS 6.0+, tvOS 13.0+
- **构建工具**: CMake, Swift Package Manager, Bazel

### 构建项目

```bash
# 使用 Swift Package Manager
swift build

# 使用 CMake
mkdir build && cd build
cmake ..
make

# 使用 Bazel
bazel build //...
```

### 运行测试

```bash
# Swift 测试
swift test

# C++ 测试
cd build
ctest --output-on-failure
```

## 📊 性能目标

- **小文件（< 10KB）**: < 10ms
- **中等文件（10KB - 100KB）**: < 100ms
- **大文件（100KB - 1MB）**: < 1s
- **内存占用**: 不超过输入大小的 3 倍

## 🤝 贡献

欢迎贡献！请阅读 [开发规范文档](docs/DEVELOPMENT_GUIDE.md) 了解开发流程和规范。

## 📄 许可证

[待定]

## 👤 作者

**夜随风雨(arcangelw)**

## 🙏 致谢

- 感谢 Apple 提供的 Swift Concurrency 文档和最佳实践
- 感谢所有贡献者的支持

---

**版本**: 1.0.0  
**最后更新**: 2025

