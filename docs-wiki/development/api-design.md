# API 设计指南

本文档基于 [Apple Swift API Design Guidelines](https://swift.org/documentation/api-design-guidelines/) 和 Apple 官方最佳实践。

## 命名规范

### 清晰性优于简洁性

```swift
// ✅ 好的命名
func renderHTML(_ html: String) throws -> NSAttributedString

// ❌ 不好的命名
func r(_ h: String) -> NSAttributedString
```

### 使用描述性的名称

```swift
// ✅ 好的命名
func convertHTMLToMarkdown(_ html: String) throws -> String

// ❌ 不好的命名
func convert(_ s: String) -> String
```

## 参数标签

```swift
// ✅ 好的设计：参数标签清晰
func convert(
    _ input: String,
    from fromFormat: String,
    to toFormat: String
) throws -> String

// 调用时清晰
let result = try parser.convert(html, from: "html", to: "markdown")
```

## 错误处理

```swift
// ✅ 使用 Swift 错误处理机制
public enum MarkupParserError: Error {
    case unsupportedFormat(String)
    case parseError(String)
}

public func convert(...) throws -> String {
    guard let parser = findParser(for: fromFormat) else {
        throw MarkupParserError.unsupportedFormat(fromFormat)
    }
}
```

## 文档注释

```swift
/// 将 HTML 字符串渲染为富文本。
///
/// - Parameters:
///   - html: 要渲染的 HTML 字符串
///   - options: 渲染选项
/// - Returns: 渲染后的 `NSAttributedString`
/// - Throws: 如果 HTML 解析失败，抛出 `MarkupParserError`
@available(iOS 13.0, macOS 10.15, *)
public func renderHTML(
    _ html: String,
    options: RenderOptions = RenderOptions()
) async throws -> NSAttributedString
```

详细规范请参考 [完整 Swift API 设计文档](../../docs/PLATFORM_SWIFT.md#36-swift-api-设计规范)。

