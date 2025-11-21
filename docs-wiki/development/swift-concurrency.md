# Swift Concurrency 指南

本文档描述如何在 MarkupParser 中使用 Swift Concurrency。

## Async/Await

### 基本使用

```swift
// ✅ 所有异步操作使用 async/await
public func renderHTML(_ html: String) async throws -> NSAttributedString {
    return try await convert(html, from: "html", to: "attributed_text")
}
```

### async 关键字位置

```swift
// ✅ 正确的顺序：async 在 throws 之前
public func convert(_ input: String) async throws -> String

// ✅ 如果不抛出错误：async 在箭头之前
public func convert(_ input: String) async -> String
```

## Sendable 协议

### 跨 Actor 传递的类型必须符合 Sendable

```swift
// ✅ 值类型自动符合 Sendable
public struct RenderOptions: Sendable {
    public var defaultFontSize: CGFloat
    public var defaultTextColor: UIColor
}

// ✅ Actor 类型自动符合 Sendable
public actor PluginRegistry {
    // Actor 类型自动是 Sendable
}
```

## Actor 使用

### 使用 Actor 保护共享状态

```swift
public actor PluginRegistry {
    private var parsers: [String: ParserPlugin] = [:]
    
    public func registerParser(_ parser: ParserPlugin) {
        parsers[parser.name] = parser
    }
    
    public func findParser(for format: String) -> ParserPlugin? {
        return parsers[format]
    }
}
```

## Main Actor

### UI 相关代码使用 @MainActor

```swift
@MainActor
public class HTMLRenderer {
    public func render(_ html: String) async throws -> NSAttributedString {
        // 确保在主线程执行
    }
}
```

## 结构化并发

### 使用 TaskGroup 进行动态并发

```swift
try await withThrowingTaskGroup(of: Document.self) { group in
    for input in inputs {
        group.addTask {
            try await parse(input)
        }
    }
    // 自动等待所有任务完成
}
```

## 任务取消

```swift
public func parse(_ input: String) async throws -> Document {
    try Task.checkCancellation()
    // 执行解析
}
```

详细规范请参考 [完整 Swift Concurrency 文档](../../docs/PLATFORM_SWIFT.md#3615-swift-concurrency-设计规范)。

