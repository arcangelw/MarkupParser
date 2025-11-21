# Swift API 参考

## MarkupParser

主要的解析器类。

### 初始化

```swift
public init()
public init(pluginRegistry: PluginRegistry = .shared)
```

### 核心方法

#### convert(_:from:to:options:)

同级转换：任意格式 → 任意格式

```swift
public func convert(
    _ input: String,
    from fromFormat: String,
    to toFormat: String,
    options: [String: String] = [:]
) async throws -> String
```

**参数**：
- `input`: 输入内容
- `fromFormat`: 输入格式（如 "html", "markdown"）
- `toFormat`: 输出格式（如 "html", "markdown"）
- `options`: 转换选项

**返回值**：转换后的内容

**抛出**：`MarkupParserError` 如果转换失败

#### renderHTML(_:options:)

渲染 HTML 为富文本

```swift
public func renderHTML(
    _ html: String,
    options: RenderOptions = RenderOptions()
) async throws -> NSAttributedString
```

#### convertToHTML(_:options:)

将富文本转换为 HTML

```swift
public func convertToHTML(
    _ attributedString: NSAttributedString,
    options: ConversionOptions = ConversionOptions()
) async throws -> String
```

### 便捷方法

```swift
// Markdown 相关
func renderMarkdown(_ markdown: String) async throws -> NSAttributedString
func convertToMarkdown(_ attributedString: NSAttributedString) async throws -> String

// 格式转换
func convertHTMLToMarkdown(_ html: String) async throws -> String
func convertMarkdownToHTML(_ markdown: String) async throws -> String
```

## RenderOptions

渲染选项配置。

```swift
public struct RenderOptions: Sendable {
    public var defaultFontSize: CGFloat
    public var defaultTextColor: UIColor
    public var linkColor: UIColor
    
    public init(
        defaultFontSize: CGFloat = 17.0,
        defaultTextColor: UIColor = .label,
        linkColor: UIColor = .systemBlue
    )
}
```

## MarkupParserError

错误类型。

```swift
public enum MarkupParserError: Error {
    case unsupportedFormat(String)
    case parseError(String)
    case conversionError(String)
    case pluginNotFound(String)
}
```

详细 API 文档请参考 [完整 Swift 平台文档](../../docs/PLATFORM_SWIFT.md)。

