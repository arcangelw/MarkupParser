# Swift 平台实现

本文档描述 MarkupParser 的 Swift 平台实现层。

## 架构层次

```
Swift 应用层
    ↓
Swift 桥接层
    ↓
C++ 核心层
```

## Swift API

### 核心 API

```swift
@available(iOS 13.0, macOS 10.15, *)
public class MarkupParser {
    /// 同级转换：任意格式 → 任意格式
    public func convert(
        _ input: String,
        from fromFormat: String,
        to toFormat: String
    ) async throws -> String
}
```

### 便捷 API

```swift
// HTML 相关
func renderHTML(_ html: String) async throws -> NSAttributedString
func convertToHTML(_ attributedString: NSAttributedString) async throws -> String

// Markdown 相关
func renderMarkdown(_ markdown: String) async throws -> NSAttributedString
func convertToMarkdown(_ attributedString: NSAttributedString) async throws -> String
```

## Swift Concurrency 支持

### Async/Await

所有异步操作使用 async/await：

```swift
let result = try await parser.renderHTML(html)
```

### Actor 支持

使用 Actor 保护共享状态：

```swift
public actor PluginRegistry {
    private var parsers: [String: ParserPlugin] = [:]
    
    public func registerParser(_ parser: ParserPlugin) {
        parsers[parser.name] = parser
    }
}
```

### Main Actor

UI 相关代码使用 @MainActor：

```swift
@MainActor
public class HTMLRenderer {
    public func render(_ html: String) async throws -> NSAttributedString {
        // 确保在主线程执行
    }
}
```

详细设计请参考 [完整 Swift 平台文档](../../docs/PLATFORM_SWIFT.md)。

