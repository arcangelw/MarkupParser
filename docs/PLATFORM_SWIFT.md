# MarkupParser Swift 平台实现文档

## 📋 文档概述

本文档描述 MarkupParser 的 **Swift 平台实现层**，包括 Swift 与 C++ 核心层的桥接、Swift API 设计、以及平台特定的实现细节。

**核心特性**：
- Swift 与 C++ 核心层的桥接
- 高级 Swift API
- **Swift Concurrency 完整支持**（async/await, actors, structured concurrency）⭐
- Swift Package Manager 和 Bazel 构建支持
- 线程安全保证
- Swift 6 严格并发检查支持

**版本**: 1.0.0  
**日期**: 2025  
**作者**: 夜随风雨(arcangelw)

---

## 目录

1. [Swift 平台架构](#1-swift-平台架构)
2. [C++ 桥接设计](#2-c-桥接设计)
3. [Swift API 设计](#3-swift-api-设计)
   - [核心 API](#31-核心-api)
   - [便捷 API](#32-便捷-api)
   - [异步支持](#33-异步支持)
   - [插件管理 API](#34-插件管理-api)
   - [Swift 版本兼容](#35-swift-版本兼容)
   - [Swift API 设计规范](#36-swift-api-设计规范) ⭐
   - [Swift Concurrency 设计规范](#3615-swift-concurrency-设计规范) ⭐⭐
4. [构建系统支持](#4-构建系统支持)
5. [线程安全保证](#5-线程安全保证)
6. [实施计划](#6-实施计划)

---

## 1. Swift 平台架构

### 1.1 架构层次

```
┌─────────────────────────────────────────────────────────┐
│              Swift 应用层                                │
│  ┌──────────────────────────────────────────────────┐  │
│  │  • MarkupParser（高级 API）                       │  │
│  │  • HTMLRenderer（便捷 API）                       │  │
│  │  • 异步支持                                        │  │
│  └──────────────────────────────────────────────────┘  │
└────────────────────┬────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────────┐
│              Swift 桥接层                                │
│  ┌──────────────────────────────────────────────────┐  │
│  │  • DocumentModelBridge                           │  │
│  │  • PluginRegistryBridge                          │  │
│  │  • C++ ↔ Swift 类型转换                           │  │
│  └──────────────────────────────────────────────────┘  │
└────────────────────┬────────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────────┐
│              C++ 核心层（平台无关）                      │
│  ┌──────────────────────────────────────────────────┐  │
│  │  • Document Model                                 │  │
│  │  • 插件系统                                        │  │
│  │  • 解析器/序列化器                                 │  │
│  └──────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────┘
```

### 1.2 目录结构

```
Swift/
├── Bridge/                    # C++ 桥接层
│   ├── DocumentModelBridge.swift
│   ├── PluginRegistryBridge.swift
│   ├── ConfigBridge.swift
│   └── module.modulemap
│
├── API/                       # Swift API
│   ├── MarkupParser.swift     # 核心 API
│   ├── HTMLRenderer.swift     # HTML 便捷 API
│   └── PluginManagement.swift # 插件管理 API
│
├── Types/                     # Swift 类型定义
│   ├── Document.swift
│   ├── Node.swift
│   ├── Element.swift
│   └── Text.swift
│
└── Utils/                     # 工具类
    ├── AsyncSupport.swift
    └── ErrorHandling.swift
```

---

## 2. C++ 桥接设计

### 2.1 模块映射

```swift
// module.modulemap
module MarkupParserCore {
    header "DocumentModel/Document.hpp"
    header "PluginSystem/PluginRegistry.hpp"
    header "Parsing/HTMLParser/HTMLParserPlugin.hpp"
    header "Serialization/HTMLSerializer/HTMLSerializerPlugin.hpp"
    header "Rendering/TagHandlers/TagHandlerPlugin.hpp"
    header "Config/ConfigManager.hpp"
    
    export *
}
```

### 2.2 Document Model 桥接

```swift
// DocumentModelBridge.swift
import MarkupParserCore

public class Document {
    private let cppDocument: UnsafeMutablePointer<markup_parser_core_Document>
    
    public init(cppDocument: UnsafeMutablePointer<markup_parser_core_Document>) {
        self.cppDocument = cppDocument
    }
    
    deinit {
        // 释放 C++ 对象
        markup_parser_core_Document_delete(cppDocument)
    }
    
    public var root: Element? {
        guard let rootPtr = markup_parser_core_Document_getRoot(cppDocument) else {
            return nil
        }
        return Element(cppElement: rootPtr)
    }
}

public class Element {
    private let cppElement: UnsafePointer<markup_parser_core_Element>
    
    public var tagName: String {
        let cString = markup_parser_core_Element_getTagName(cppElement)
        return String(cString: cString!)
    }
    
    public var children: [Node] {
        // 转换 C++ 子节点为 Swift 数组
    }
}
```

### 2.3 插件注册表桥接

```swift
// PluginRegistryBridge.swift
import MarkupParserCore

public class PluginRegistry {
    public static let shared = PluginRegistry()
    
    private init() {}
    
    public func registerParser(_ parser: ParserPlugin) {
        // 桥接到 C++ 插件注册表
        markup_parser_core_PluginRegistry_registerParser(
            parser.cppPlugin
        )
    }
    
    public func findParser(for format: String) -> ParserPlugin? {
        // 从 C++ 插件注册表查找
        guard let cppPlugin = markup_parser_core_PluginRegistry_findParser(format) else {
            return nil
        }
        return ParserPlugin(cppPlugin: cppPlugin)
    }
}
```

---

## 3. Swift API 设计

### 3.1 核心 API

```swift
@available(iOS 13.0, macOS 10.15, *)
public class MarkupParser {
    /// 同级转换：任意格式 → 任意格式
    /// - Parameters:
    ///   - input: 输入内容
    ///   - fromFormat: 输入格式（如 "html", "markdown"）
    ///   - toFormat: 输出格式（如 "html", "markdown"）
    ///   - options: 转换选项
    /// - Returns: 转换后的内容
    public func convert(
        _ input: String,
        from fromFormat: String,
        to toFormat: String,
        options: [String: String] = [:]
    ) throws -> String
    
    /// 获取所有支持的输入格式
    public func supportedInputFormats() -> [String]
    
    /// 获取所有支持的输出格式
    public func supportedOutputFormats() -> [String]
    
    /// 检查格式转换是否支持
    public func isConversionSupported(from: String, to: String) -> Bool
}
```

### 3.2 便捷 API

```swift
@available(iOS 13.0, macOS 10.15, *)
public extension MarkupParser {
    // HTML 相关
    func renderHTML(_ html: String) throws -> NSAttributedString {
        return try convert(html, from: "html", to: "attributed_text")
    }
    
    func convertToHTML(_ attributedString: NSAttributedString) throws -> String {
        return try convert(attributedString, from: "attributed_text", to: "html")
    }
    
    // Markdown 相关
    func renderMarkdown(_ markdown: String) throws -> NSAttributedString {
        return try convert(markdown, from: "markdown", to: "attributed_text")
    }
    
    func convertToMarkdown(_ attributedString: NSAttributedString) throws -> String {
        return try convert(attributedString, from: "attributed_text", to: "markdown")
    }
    
    // HTML ↔ Markdown 同级转换
    func convertHTMLToMarkdown(_ html: String) throws -> String {
        return try convert(html, from: "html", to: "markdown")
    }
    
    func convertMarkdownToHTML(_ markdown: String) throws -> String {
        return try convert(markdown, from: "markdown", to: "html")
    }
}
```

### 3.3 异步支持

```swift
@available(iOS 13.0, macOS 10.15, *)
public extension MarkupParser {
    /// 异步转换
    func convertAsync(
        _ input: String,
        from fromFormat: String,
        to toFormat: String,
        options: [String: String] = [:]
    ) async throws -> String {
        return try await withCheckedThrowingContinuation { continuation in
            DispatchQueue.global().async {
                do {
                    let result = try self.convert(input, from: fromFormat, to: toFormat, options: options)
                    continuation.resume(returning: result)
                } catch {
                    continuation.resume(throwing: error)
                }
            }
        }
    }
    
    /// 异步渲染 HTML
    func renderHTMLAsync(_ html: String) async throws -> NSAttributedString {
        return try await convertAsync(html, from: "html", to: "attributed_text")
    }
}
```

### 3.4 插件管理 API

```swift
@available(iOS 13.0, macOS 10.15, *)
public extension MarkupParser {
    /// 注册解析器插件
    func registerParser(_ parser: ParserPlugin)
    
    /// 注册序列化器插件
    func registerSerializer(_ serializer: SerializerPlugin)
    
    /// 注册标签处理器插件
    func registerTagHandler(_ handler: TagHandlerPlugin)
    
    /// 从配置文件加载插件
    func loadPlugins(from configPath: String) throws
}
```

### 3.5 Swift 版本兼容

- **Swift 5.9**: 使用条件编译支持
- **Swift 6.0+**: 完整支持 Sendable 和严格并发
- **线程安全**: 所有 API 都是线程安全的，支持并发调用

### 3.6 Swift API 设计规范

本文档遵循 [Apple Swift API Design Guidelines](https://swift.org/documentation/api-design-guidelines/) 和 Apple 官方最佳实践。

#### 3.6.1 命名规范

**清晰性优于简洁性**

```swift
// ✅ 好的命名：清晰表达意图
func renderHTML(_ html: String) throws -> NSAttributedString
func convertToMarkdown(_ attributedString: NSAttributedString) throws -> String

// ❌ 不好的命名：过于简洁，意图不明确
func r(_ h: String) -> NSAttributedString
func c2m(_ a: NSAttributedString) -> String
```

**使用 Swift 风格命名**

- **类型和协议**: 使用大驼峰命名（PascalCase）
  ```swift
  public class MarkupParser { }
  public protocol ParserPlugin { }
  public struct RenderOptions { }
  ```

- **函数和方法**: 使用小驼峰命名（camelCase）
  ```swift
  func renderHTML(_ html: String) throws -> NSAttributedString
  func convert(from: String, to: String) throws -> String
  ```

- **常量和变量**: 使用小驼峰命名
  ```swift
  let defaultFontSize: CGFloat = 17.0
  var currentDocument: Document?
  ```

**使用描述性的名称**

```swift
// ✅ 好的命名
func convertHTMLToMarkdown(_ html: String) throws -> String
func isConversionSupported(from: String, to: String) -> Bool

// ❌ 不好的命名
func convert(_ s: String) -> String  // 不清楚转换方向
func check(_ a: String, _ b: String) -> Bool  // 不清楚检查什么
```

#### 3.6.2 参数标签

**使用有意义的参数标签**

```swift
// ✅ 好的设计：参数标签清晰
func convert(
    _ input: String,
    from fromFormat: String,  // 使用 from: 标签
    to toFormat: String,      // 使用 to: 标签
    options: [String: String] = [:]
) throws -> String

// 调用时清晰
let result = try parser.convert(html, from: "html", to: "markdown")

// ❌ 不好的设计：缺少参数标签
func convert(_ input: String, _ fromFormat: String, _ toFormat: String) -> String
// 调用时不清晰
let result = parser.convert(html, "html", "markdown")  // 不清楚参数含义
```

**省略不必要的标签**

```swift
// ✅ 好的设计：当参数在上下文中已经明确时，省略标签
func renderHTML(_ html: String) throws -> NSAttributedString
// 调用：renderHTML(htmlString) - html 已经很清楚

// ✅ 当需要区分时，保留标签
func convert(from fromFormat: String, to toFormat: String) throws -> String
// 调用：convert(from: "html", to: "markdown") - 需要区分输入和输出
```

#### 3.6.3 函数和方法设计

**优先使用值类型**

```swift
// ✅ 好的设计：使用值类型
public struct RenderOptions {
    public var defaultFontSize: CGFloat = 17.0
    public var defaultTextColor: UIColor = .black
}

// ❌ 不好的设计：不必要的引用类型
public class RenderOptions { }  // 除非需要引用语义
```

**使用泛型提高灵活性**

```swift
// ✅ 好的设计：使用泛型
public func convert<T: ParserPlugin, U: SerializerPlugin>(
    _ input: String,
    using parser: T,
    serializer: U
) throws -> String

// 允许使用不同的插件组合
let result = try convert(html, using: htmlParser, serializer: markdownSerializer)
```

**提供合理的默认值**

```swift
// ✅ 好的设计：提供默认值
public func renderHTML(
    _ html: String,
    options: RenderOptions = RenderOptions()
) throws -> NSAttributedString

// 调用时可以省略选项
let attributedString = try parser.renderHTML(html)
// 或提供自定义选项
let attributedString = try parser.renderHTML(html, options: customOptions)
```

#### 3.6.4 错误处理

**使用 Swift 错误处理机制**

```swift
// ✅ 好的设计：使用 throws 和自定义错误类型
public enum MarkupParserError: Error {
    case unsupportedFormat(String)
    case parseError(String)
    case conversionError(String)
    case pluginNotFound(String)
}

public func convert(
    _ input: String,
    from fromFormat: String,
    to toFormat: String
) throws -> String {
    guard let parser = findParser(for: fromFormat) else {
        throw MarkupParserError.pluginNotFound(fromFormat)
    }
    // ...
}
```

**提供详细的错误信息**

```swift
// ✅ 好的设计：错误包含详细信息
public enum MarkupParserError: Error, LocalizedError {
    case unsupportedFormat(String)
    
    public var errorDescription: String? {
        switch self {
        case .unsupportedFormat(let format):
            return "Unsupported format: \(format). Supported formats: html, markdown"
        // ...
        }
    }
}
```

#### 3.6.5 文档注释

**使用 Swift 文档注释格式**

```swift
/// 将 HTML 字符串渲染为富文本。
///
/// - Parameters:
///   - html: 要渲染的 HTML 字符串
///   - options: 渲染选项，包含字体、颜色等配置
/// - Returns: 渲染后的 `NSAttributedString`
/// - Throws: 如果 HTML 解析失败，抛出 `MarkupParserError`
///
/// - Note: 此方法是线程安全的，可以在多个线程中并发调用。
///
/// - Example:
///   ```swift
///   let parser = MarkupParser()
///   let html = "<p>Hello, World!</p>"
///   let attributedString = try parser.renderHTML(html)
///   ```
@available(iOS 13.0, macOS 10.15, *)
public func renderHTML(
    _ html: String,
    options: RenderOptions = RenderOptions()
) throws -> NSAttributedString
```

**文档注释应包含**：
- 功能描述
- 参数说明（使用 `- Parameters:`）
- 返回值说明（使用 `- Returns:`）
- 可能抛出的错误（使用 `- Throws:`）
- 使用示例（使用 `- Example:`）
- 注意事项（使用 `- Note:`）
- 警告信息（使用 `- Warning:`）

#### 3.6.6 可用性标记

**使用 @available 标记平台和版本要求**

```swift
// ✅ 好的设计：明确标记可用性
@available(iOS 13.0, macOS 10.15, watchOS 6.0, tvOS 13.0, *)
public class MarkupParser { }

// 对于特定功能，使用更细粒度的标记
@available(iOS 15.0, macOS 12.0, *)
public func renderWithAsyncSupport(_ html: String) async throws -> NSAttributedString
```

#### 3.6.7 协议设计

**使用协议提高灵活性**

```swift
// ✅ 好的设计：使用协议定义接口
public protocol ParserPlugin {
    var name: String { get }
    var supportedFormats: [String] { get }
    func parse(_ input: String, options: [String: String]) throws -> Document
}

// 允许用户实现自定义解析器
public class CustomParser: ParserPlugin {
    public var name: String { "custom" }
    public var supportedFormats: [String] { ["custom"] }
    public func parse(_ input: String, options: [String: String]) throws -> Document {
        // 实现
    }
}
```

**协议命名**

- 描述能力的协议使用名词：`ParserPlugin`, `SerializerPlugin`
- 描述行为的协议使用 `-able`, `-ing` 后缀：`Renderable`, `Convertible`

#### 3.6.8 扩展设计

**使用扩展组织代码**

```swift
// ✅ 好的设计：使用扩展按功能分组
public class MarkupParser {
    // 核心功能
}

// HTML 相关功能
public extension MarkupParser {
    func renderHTML(_ html: String) throws -> NSAttributedString { }
    func convertToHTML(_ attributedString: NSAttributedString) throws -> String { }
}

// Markdown 相关功能
public extension MarkupParser {
    func renderMarkdown(_ markdown: String) throws -> NSAttributedString { }
    func convertToMarkdown(_ attributedString: NSAttributedString) throws -> String { }
}
```

#### 3.6.9 并发和线程安全

**标记线程安全的 API**

```swift
// ✅ 好的设计：明确标记线程安全
/// 线程安全的解析器实例。
///
/// - Note: 此类的所有方法都是线程安全的，可以在多个线程中并发调用。
public class MarkupParser {
    // 实现
}
```

**使用 Sendable 协议（Swift 6.0+）**

```swift
// ✅ Swift 6.0+ 设计：使用 Sendable
@available(iOS 13.0, macOS 10.15, *)
public final class MarkupParser: @unchecked Sendable {
    // 实现
}

// 配置类型也应该是 Sendable
public struct RenderOptions: Sendable {
    public var defaultFontSize: CGFloat
    public var defaultTextColor: UIColor
}
```

#### 3.6.10 类型安全

**使用强类型而非字符串**

```swift
// ✅ 好的设计：使用枚举而非字符串
public enum MarkupFormat: String, CaseIterable {
    case html = "html"
    case markdown = "markdown"
    case rtf = "rtf"
}

public func convert(
    _ input: String,
    from: MarkupFormat,
    to: MarkupFormat
) throws -> String

// 调用时类型安全
let result = try parser.convert(html, from: .html, to: .markdown)

// ❌ 不好的设计：使用字符串
public func convert(_ input: String, from: String, to: String) throws -> String
// 调用时容易出错
let result = try parser.convert(html, from: "htm", to: "markdown")  // 拼写错误
```

#### 3.6.11 集合和序列

**使用 Swift 标准库类型**

```swift
// ✅ 好的设计：使用 Swift 标准库
public func supportedFormats() -> [String]
public func getOptions() -> [String: String]

// 使用 Sequence 协议提高灵活性
public func parse<T: Sequence>(_ inputs: T) throws -> [Document] where T.Element == String
```

#### 3.6.12 属性设计

**计算属性 vs 方法**

```swift
// ✅ 好的设计：无副作用的操作使用计算属性
public var supportedFormats: [String] {
    PluginRegistry.shared.getSupportedFormats()
}

// ✅ 有副作用的操作使用方法
public func loadPlugins(from configPath: String) throws {
    // 加载插件，有副作用
}
```

**属性观察器**

```swift
// ✅ 好的设计：使用属性观察器
public class MarkupParser {
    public var defaultOptions: RenderOptions = RenderOptions() {
        didSet {
            // 选项改变时的处理
            updateConfiguration()
        }
    }
}
```

#### 3.6.13 初始化器设计

**提供便利初始化器**

```swift
// ✅ 好的设计：提供便利初始化器
public class MarkupParser {
    public init() {
        // 默认初始化
    }
    
    public convenience init(configPath: String) throws {
        self.init()
        try loadPlugins(from: configPath)
    }
}
```

**使用构建器模式（如适用）**

```swift
// ✅ 好的设计：使用构建器模式
public struct RenderOptions {
    public var defaultFontSize: CGFloat = 17.0
    public var defaultTextColor: UIColor = .black
    
    public func withFontSize(_ size: CGFloat) -> RenderOptions {
        var options = self
        options.defaultFontSize = size
        return options
    }
}

// 使用
let options = RenderOptions()
    .withFontSize(20.0)
    .withTextColor(.blue)
```

#### 3.6.14 测试友好设计

**设计可测试的 API**

```swift
// ✅ 好的设计：依赖注入，便于测试
public class MarkupParser {
    private let pluginRegistry: PluginRegistry
    
    public init(pluginRegistry: PluginRegistry = .shared) {
        self.pluginRegistry = pluginRegistry
    }
}

// 测试时可以注入 mock
let mockRegistry = MockPluginRegistry()
let parser = MarkupParser(pluginRegistry: mockRegistry)
```

#### 3.6.15 Swift Concurrency 设计规范 ⭐

**核心要求**：所有 Swift API 必须支持 Swift Concurrency（async/await, actors, structured concurrency）。

##### 3.6.15.1 Async/Await 支持

**所有异步操作必须使用 async/await**

```swift
// ✅ 好的设计：使用 async/await
@available(iOS 13.0, macOS 10.15, *)
public class MarkupParser {
    /// 异步转换：任意格式 → 任意格式
    public func convert(
        _ input: String,
        from fromFormat: String,
        to toFormat: String,
        options: [String: String] = [:]
    ) async throws -> String {
        // 实现
    }
    
    /// 异步渲染 HTML
    public func renderHTML(_ html: String) async throws -> NSAttributedString {
        return try await convert(html, from: "html", to: "attributed_text")
    }
}

// ❌ 不好的设计：使用 completion handler
public func convert(
    _ input: String,
    from: String,
    to: String,
    completion: @escaping (Result<String, Error>) -> Void
)
```

**async 关键字位置**

```swift
// ✅ 正确的顺序：async 在 throws 之前
public func convert(_ input: String) async throws -> String

// ✅ 如果不抛出错误：async 在箭头之前
public func convert(_ input: String) async -> String

// ❌ 错误的顺序
public func convert(_ input: String) throws async -> String
```

##### 3.6.15.2 Sendable 协议

**所有跨 actor 传递的类型必须符合 Sendable**

```swift
// ✅ 好的设计：值类型自动符合 Sendable
public struct RenderOptions: Sendable {
    public var defaultFontSize: CGFloat
    public var defaultTextColor: UIColor
}

// ✅ 好的设计：显式声明 Sendable
public struct ConversionOptions: Sendable {
    public var prettyPrint: Bool
    public var escapeEntities: Bool
}

// ✅ 好的设计：Actor 类型自动符合 Sendable
public actor PluginRegistry {
    // Actor 类型自动是 Sendable
}

// ❌ 不好的设计：非 Sendable 类型跨 actor 传递
public class RenderOptions {  // 类默认不是 Sendable
    public var defaultFontSize: CGFloat
}
```

**条件 Sendable 一致性**

```swift
// ✅ 好的设计：泛型类型的条件 Sendable
public struct Pair<T, U>: Sendable where T: Sendable, U: Sendable {
    public var first: T
    public var second: U
}

// ✅ 好的设计：集合类型的条件 Sendable
extension Array: Sendable where Element: Sendable { }
extension Dictionary: Sendable where Key: Sendable, Value: Sendable { }
```

##### 3.6.15.3 Actor 使用

**使用 Actor 保护共享可变状态**

```swift
// ✅ 好的设计：使用 Actor 保护共享状态
public actor PluginRegistry {
    private var parsers: [String: ParserPlugin] = [:]
    private var serializers: [String: SerializerPlugin] = [:]
    
    public func registerParser(_ parser: ParserPlugin) {
        parsers[parser.name] = parser
    }
    
    public func findParser(for format: String) -> ParserPlugin? {
        return parsers[format]
    }
}

// 使用
let registry = PluginRegistry()
await registry.registerParser(htmlParser)
let parser = await registry.findParser(for: "html")
```

**Actor 隔离规则**

```swift
// ✅ 好的设计：同步方法在 actor 内部
public actor PluginRegistry {
    private var parsers: [String: ParserPlugin] = [:]
    
    // 同步方法，在 actor 内部执行
    func registerParser(_ parser: ParserPlugin) {
        parsers[parser.name] = parser
    }
    
    // 异步方法，从外部调用需要 await
    public func findParser(for format: String) -> ParserPlugin? {
        return parsers[format]
    }
}

// ✅ 好的设计：nonisolated 方法访问不可变状态
public actor PluginRegistry {
    private let version: String = "2.2"
    
    // nonisolated 方法可以访问不可变状态
    nonisolated public func getVersion() -> String {
        return version
    }
}
```

##### 3.6.15.4 Main Actor

**UI 相关代码必须使用 @MainActor**

```swift
// ✅ 好的设计：UI 相关类型使用 @MainActor
@MainActor
public class HTMLRenderer {
    private var cache: [String: NSAttributedString] = [:]
    
    public func render(_ html: String) async throws -> NSAttributedString {
        // 自动在主线程执行
        if let cached = cache[html] {
            return cached
        }
        // ...
    }
}

// ✅ 好的设计：特定方法使用 @MainActor
public class MarkupParser {
    @MainActor
    public func updateUI(with result: NSAttributedString) {
        // 确保在主线程执行
    }
    
    // 其他方法可以在后台线程执行
    public func parse(_ input: String) async throws -> Document {
        // ...
    }
}
```

##### 3.6.15.5 结构化并发（Structured Concurrency）

**使用 Task 和 TaskGroup 进行结构化并发**

```swift
// ✅ 好的设计：使用 async-let 进行固定数量的并发
public func fetchMultipleThumbnails(
    for ids: [String]
) async throws -> [String: UIImage] {
    var thumbnails: [String: UIImage] = [:]
    
    // 固定数量的并发任务
    async let image1 = fetchThumbnail(for: ids[0])
    async let image2 = fetchThumbnail(for: ids[1])
    
    thumbnails[ids[0]] = try await image1
    thumbnails[ids[1]] = try await image2
    
    return thumbnails
}

// ✅ 好的设计：使用 TaskGroup 进行动态数量的并发
public func fetchAllThumbnails(
    for ids: [String]
) async throws -> [String: UIImage] {
    try await withThrowingTaskGroup(of: (String, UIImage).self) { group in
        for id in ids {
            group.addTask {
                let image = try await fetchThumbnail(for: id)
                return (id, image)
            }
        }
        
        var thumbnails: [String: UIImage] = [:]
        for try await (id, image) in group {
            thumbnails[id] = image
        }
        return thumbnails
    }
}
```

**任务取消支持**

```swift
// ✅ 好的设计：支持任务取消
public func parseLargeDocument(
    _ input: String
) async throws -> Document {
    // 检查取消状态
    try Task.checkCancellation()
    
    // 执行解析
    let document = try await parseDocument(input)
    
    // 再次检查取消状态
    try Task.checkCancellation()
    
    return document
}

// ✅ 好的设计：使用 Task.isCancelled 进行条件检查
public func processDocuments(
    _ inputs: [String]
) async throws -> [Document] {
    var documents: [Document] = []
    
    for input in inputs {
        if Task.isCancelled {
            break  // 优雅地退出
        }
        documents.append(try await parseDocument(input))
    }
    
    return documents  // 可能返回部分结果
}
```

##### 3.6.15.6 Continuations

**使用 Continuations 桥接 completion handler 到 async/await**

```swift
// ✅ 好的设计：使用 Continuation 桥接
public func parseWithLegacyAPI(_ input: String) async throws -> Document {
    return try await withCheckedThrowingContinuation { continuation in
        legacyParser.parse(input) { result, error in
            if let error = error {
                continuation.resume(throwing: error)
            } else if let result = result {
                continuation.resume(returning: result)
            } else {
                continuation.resume(throwing: ParseError.unknown)
            }
        }
    }
}

// ✅ 好的设计：存储 Continuation 用于 delegate 回调
public actor AsyncParser {
    private var activeContinuation: CheckedContinuation<Document, Error>?
    
    public func parse(_ input: String) async throws -> Document {
        return try await withCheckedThrowingContinuation { continuation in
            self.activeContinuation = continuation
            startParsing(input)
        }
    }
    
    private func didFinishParsing(_ document: Document) {
        activeContinuation?.resume(returning: document)
        activeContinuation = nil
    }
    
    private func didFailWithError(_ error: Error) {
        activeContinuation?.resume(throwing: error)
        activeContinuation = nil
    }
}
```

**重要规则**：
- Continuation 必须被 resume 恰好一次
- 如果 Continuation 被丢弃，Swift 运行时会记录警告
- 如果 Continuation 被多次 resume，会导致致命错误

##### 3.6.15.7 Swift 6 严格并发检查

**支持 Swift 6 严格并发模式**

```swift
// ✅ 好的设计：为 Swift 6 准备
@available(iOS 13.0, macOS 10.15, *)
public final class MarkupParser: @unchecked Sendable {
    // 使用 @unchecked Sendable 当内部同步机制已保证线程安全
    private let lock = NSLock()
    private var cache: [String: Document] = [:]
    
    public func parse(_ input: String) async throws -> Document {
        lock.lock()
        defer { lock.unlock() }
        
        if let cached = cache[input] {
            return cached
        }
        
        let document = try await performParse(input)
        cache[input] = document
        return document
    }
}

// ✅ 更好的设计：使用 Actor 替代 @unchecked Sendable
@available(iOS 13.0, macOS 10.15, *)
public actor MarkupParser {
    private var cache: [String: Document] = [:]
    
    public func parse(_ input: String) async throws -> Document {
        if let cached = cache[input] {
            return cached
        }
        
        let document = try await performParse(input)
        cache[input] = document
        return document
    }
}
```

##### 3.6.15.8 并发 API 设计最佳实践

**1. 优先使用 async/await 而非 completion handler**

```swift
// ✅ 好的设计
public func convert(_ input: String) async throws -> String

// ❌ 避免使用
public func convert(_ input: String, completion: @escaping (Result<String, Error>) -> Void)
```

**2. 使用 Sendable 类型跨 actor 传递数据**

```swift
// ✅ 好的设计
public struct Options: Sendable {
    public var value: String
}

// ❌ 避免使用非 Sendable 类型
public class Options {  // 类默认不是 Sendable
    public var value: String
}
```

**3. 使用 Actor 保护共享可变状态**

```swift
// ✅ 好的设计
public actor Cache {
    private var storage: [String: Data] = [:]
    public func get(_ key: String) -> Data? { storage[key] }
}

// ❌ 避免使用锁
public class Cache {
    private let lock = NSLock()
    private var storage: [String: Data] = [:]
}
```

**4. 使用结构化并发管理任务生命周期**

```swift
// ✅ 好的设计：使用 TaskGroup
try await withThrowingTaskGroup(of: Document.self) { group in
    for input in inputs {
        group.addTask {
            try await parse(input)
        }
    }
    // 自动等待所有任务完成
}

// ❌ 避免手动管理任务
let tasks = inputs.map { Task { try await parse($0) } }
// 需要手动等待和取消
```

**5. 支持任务取消**

```swift
// ✅ 好的设计：检查取消状态
public func parse(_ input: String) async throws -> Document {
    try Task.checkCancellation()
    // 执行解析
}
```

**6. 使用 @MainActor 标记 UI 代码**

```swift
// ✅ 好的设计
@MainActor
public func updateUI(with result: NSAttributedString) {
    // 确保在主线程执行
}
```

---

## 4. 构建系统支持

### 4.1 Swift Package Manager (SPM)

```swift
// Package.swift
// swift-tools-version: 5.9
import PackageDescription

let package = Package(
    name: "MarkupParser",
    platforms: [
        .iOS(.v13),
        .macOS(.v10_15),
        .watchOS(.v6),
        .tvOS(.v13)
    ],
    products: [
        .library(name: "MarkupParser", targets: ["MarkupParser"]),
        .library(name: "MarkupParserCore", targets: ["MarkupParserCore"]),
    ],
    dependencies: [
        // 外部依赖
    ],
    targets: [
        .target(
            name: "MarkupParserCore",
            dependencies: [],
            path: "Sources/Core",
            cxxSettings: [
                .headerSearchPath("include"),
                .define("MARKUP_PARSER_VERSION", to: "2.2")
            ]
        ),
        .target(
            name: "MarkupParser",
            dependencies: ["MarkupParserCore"],
            path: "Sources/Swift",
            swiftSettings: [
                .define("MARKUP_PARSER_VERSION", to: "2.2")
            ]
        ),
        .testTarget(
            name: "MarkupParserTests",
            dependencies: ["MarkupParser", "MarkupParserCore"]
        )
    ]
)
```

### 4.2 Bazel 支持

```python
# BUILD
load("@rules_swift//swift:swift.bzl", "swift_library")
load("@rules_cc//cc:defs.bzl", "cc_library")

# C++ 核心库
cc_library(
    name = "core",
    hdrs = glob(["Core/**/*.hpp"]),
    srcs = glob(["Core/**/*.cpp"]),
    includes = ["Core"],
    visibility = ["//visibility:public"],
)

# Swift 库
swift_library(
    name = "markup_parser",
    srcs = glob(["Swift/**/*.swift"]),
    deps = [":core"],
    visibility = ["//visibility:public"],
)
```

---

## 5. 线程安全保证

### 5.1 Swift API 线程安全

所有 Swift API 都是线程安全的：

```swift
// 多线程并发使用示例
let parser = MarkupParser()

// 线程 1
DispatchQueue.global().async {
    let html = try? parser.renderHTML("<p>Hello</p>")
}

// 线程 2
DispatchQueue.global().async {
    let markdown = try? parser.renderMarkdown("# Title")
}

// 线程 3
DispatchQueue.global().async {
    let converted = try? parser.convertHTMLToMarkdown("<h1>Title</h1>")
}
```

### 5.2 桥接层线程安全

- C++ 核心层已实现线程安全
- Swift 桥接层通过 C++ 线程安全保证
- 所有共享状态使用适当的同步机制

---

## 6. 实施计划

### 阶段一：C++ 桥接层
1. 实现模块映射（module.modulemap）
2. 实现 Document Model 桥接
3. 实现插件注册表桥接
4. 实现配置系统桥接
5. 单元测试

### 阶段二：Swift 类型系统
1. 实现 Swift Document/Node/Element 类型
2. 实现 C++ ↔ Swift 类型转换
3. 实现错误处理
4. 单元测试

### 阶段三：Swift API 实现
1. 实现 MarkupParser 核心 API
2. 实现便捷 API（renderHTML, convertToMarkdown 等）
3. 实现插件管理 API
4. 单元测试

### 阶段四：异步支持
1. 实现异步转换 API
2. 实现异步渲染 API
3. 性能测试
4. 单元测试

### 阶段五：构建系统支持
1. 配置 Swift Package Manager
2. 配置 Bazel 构建
3. CI/CD 集成测试

### 阶段六：集成测试
1. 端到端测试
2. 性能基准测试
3. 内存分析
4. 文档完善

---

**文档版本**: 1.0.0  
**最后更新**: 2025  
**维护者**: 夜随风雨(arcangelw)

---

## 更新日志

### 版本 1.1（2025）

- ✅ **新增：Swift Concurrency 完整支持** ⭐
  - 添加 async/await 设计规范
  - 添加 Sendable 协议使用规范
  - 添加 Actor 使用规范
  - 添加 Main Actor 使用规范
  - 添加结构化并发（Structured Concurrency）设计规范
  - 添加 Continuations 使用规范
  - 添加 Swift 6 严格并发检查支持
  - 所有异步 API 必须使用 async/await
  - 所有跨 actor 类型必须符合 Sendable
  - 共享状态必须使用 Actor 保护
  - UI 代码必须使用 @MainActor

### 版本 1.0（2025）

- ✅ 初始版本
- ✅ Swift 平台架构设计
- ✅ C++ 桥接设计
- ✅ Swift API 设计
- ✅ 构建系统支持
- ✅ 线程安全保证

