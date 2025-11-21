# MarkupParser 文档

欢迎来到 MarkupParser 项目文档！

## 📋 项目概述

MarkupParser 是一个高性能、可扩展的标记语言解析框架，支持 HTML、Markdown 等格式的解析和转换，以及富文本渲染。

### 核心特性

- 🚀 **同级转换能力**：通过统一的 Document Model，实现任意格式之间的同级转换
- 🔌 **插件化架构**：解析器、序列化器、标签处理器均采用插件化设计
- 🛡️ **线程安全**：整个框架实现线程安全，支持多线程并发操作
- ⚡ **高性能**：C++ 核心层实现，性能优异
- 🎯 **平台无关**：C++ 核心层可移植到任何支持 C++ 的平台
- 📱 **Swift 支持**：完整的 Swift Concurrency 支持

## 🚀 快速开始

### 安装

```swift
// Swift Package Manager
dependencies: [
    .package(url: "https://github.com/arcangelw/MarkupParser.git", from: "1.0.0")
]
```

### 使用示例

```swift
import MarkupParser

let parser = MarkupParser()

// 渲染 HTML 为富文本
let html = "<h1>Hello, World!</h1>"
let attributedString = try await parser.renderHTML(html)

// HTML → Markdown 转换
let markdown = try await parser.convertHTMLToMarkdown(html)
```

## 📚 文档导航

- [架构设计概述](architecture/overview.md) - 了解整体架构
- [核心架构](architecture/core.md) - C++ 核心层设计
- [Swift 平台](architecture/swift.md) - Swift 平台实现
- [开发规范](development/guide.md) - 开发流程和规范
- [API 参考](api/swift.md) - 完整的 API 文档

## 🛠️ 开发

- [开发规范](development/guide.md)
- [API 设计指南](development/api-design.md)
- [Swift Concurrency 指南](development/swift-concurrency.md)

## 📊 性能

- **小文件（< 10KB）**: < 10ms
- **中等文件（10KB - 100KB）**: < 100ms
- **大文件（100KB - 1MB）**: < 1s

## 🤝 贡献

欢迎贡献！请阅读 [开发规范](development/guide.md) 了解开发流程。

---

**版本**: 1.0.0  
**作者**: 夜随风雨(arcangelw)

