# 快速开始

本指南将帮助您快速开始使用 MarkupParser。

## 安装

### Swift Package Manager

在您的 `Package.swift` 文件中添加依赖：

```swift
dependencies: [
    .package(url: "https://github.com/arcangelw/MarkupParser.git", from: "1.0.0")
]
```

或者在 Xcode 中：
1. File → Add Packages...
2. 输入仓库 URL
3. 选择版本

### Bazel

在您的 `WORKSPACE` 文件中：

```python
load("@bazel_tools//tools/build_defs/repo:git.bzl", "git_repository")

git_repository(
    name = "markup_parser",
    remote = "https://github.com/arcangelw/MarkupParser.git",
    tag = "1.0.0",
)
```

## 基本使用

### 渲染 HTML

```swift
import MarkupParser

let parser = MarkupParser()
let html = "<h1>Hello, World!</h1><p>This is a paragraph.</p>"

// 同步方式
let attributedString = try parser.renderHTML(html)

// 异步方式（推荐）
let attributedString = try await parser.renderHTMLAsync(html)
```

### 格式转换

```swift
// HTML → Markdown
let markdown = try await parser.convertHTMLToMarkdown(html)

// Markdown → HTML
let html = try await parser.convertMarkdownToHTML("# Title\n")

// 任意格式转换
let result = try await parser.convert(
    input,
    from: "html",
    to: "markdown"
)
```

### 渲染 Markdown

```swift
let markdown = "# Title\n\nThis is **bold** text."
let attributedString = try await parser.renderMarkdown(markdown)
```

## 配置选项

```swift
var options = RenderOptions()
options.defaultFontSize = 18.0
options.defaultTextColor = .systemBlue

let attributedString = try await parser.renderHTML(
    html,
    options: options
)
```

## 错误处理

```swift
do {
    let result = try await parser.renderHTML(html)
    // 使用 result
} catch MarkupParserError.unsupportedFormat(let format) {
    print("不支持的格式: \(format)")
} catch MarkupParserError.parseError(let message) {
    print("解析错误: \(message)")
} catch {
    print("未知错误: \(error)")
}
```

## 下一步

- 阅读 [架构设计](architecture/overview.md) 了解整体架构
- 查看 [API 参考](api/swift.md) 了解完整 API
- 阅读 [开发规范](development/guide.md) 参与开发

