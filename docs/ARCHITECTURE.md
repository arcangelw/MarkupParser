# MarkupParser 架构设计文档

## 📋 文档概述

本文档是 MarkupParser 项目的完整架构设计文档，描述了基于中间数据模型（Document Model）的三层架构设计，支持 HTML 和 Markdown 解析，以及富文本双向转换。

**核心特性**：通过统一的 Document Model，实现任意格式之间的同级转换（HTML ↔ Markdown ↔ 富文本 ↔ RTF 等）。

**版本**: 1.0.0  
**日期**: 2025  
**作者**: 夜随风雨(arcangelw)  
**最后更新**: 2025-01-XX - 更新 HTML 解析器设计，使用 libxml2 SAX 解析器

---

## 目录

1. [核心设计理念](#1-核心设计理念)
2. [架构设计](#2-架构设计)
3. [构建系统支持](#3-构建系统支持)
4. [Document Model 设计](#4-document-model-设计)
5. [HTML 解析器设计](#5-html-解析器设计)
6. [Markdown 解析器设计](#6-markdown-解析器设计)
7. [富文本渲染器设计](#7-富文本渲染器设计)
8. [HTML 转换器设计](#8-html-转换器设计)
9. [插件化扩展设计](#9-插件化扩展设计)
10. [Swift API 设计](#10-swift-api-设计)
11. [W3C 标准标签支持](#11-w3c-标准标签支持)
12. [性能考虑](#12-性能考虑)
13. [实施计划](#13-实施计划)

---

## 1. 核心设计理念

### 1.1 中间数据模型（Document Model）

采用三层架构设计，**核心优势是通过统一的 Document Model 实现任意格式之间的同级转换**：

```
┌─────────────────────────────────────────────────────────────────┐
│                    输入格式（插件化解析器）                        │
│  ┌──────────┐  ┌──────────┐  ┌──────────┐  ┌──────────┐      │
│  │  HTML    │  │ Markdown │  │ 富文本    │  │  RTF     │ ...  │
│  │ 字符串   │  │ 字符串   │  │(NSAttrStr)│  │ 字符串   │      │
│  └────┬─────┘  └────┬─────┘  └────┬─────┘  └────┬─────┘      │
│       │            │             │            │              │
│       ▼            ▼             ▼            ▼              │
│  ┌──────────┐  ┌──────────┐  ┌──────────┐  ┌──────────┐    │
│  │HTMLParser│  │Markdown  │  │Attributed│  │RTFParser  │    │
│  │  Plugin  │  │Parser    │  │Text      │  │  Plugin   │    │
│  │          │  │  Plugin   │  │Converter │  │           │    │
│  └────┬─────┘  └────┬─────┘  └────┬─────┘  └────┬─────┘    │
└───────┼─────────────┼─────────────┼─────────────┼──────────┘
        │             │             │             │
        └─────────────┴─────────────┴─────────────┘
                           │
                           ▼
        ┌──────────────────────────────────────────────┐
        │     Document Model (C++ 核心层)              │
        │  ┌────────────────────────────────────────┐  │
        │  │  • 平台无关的文档树结构                  │  │
        │  │  • 节点、属性、样式信息                  │  │
        │  │  • 高性能 C++ 实现                      │  │
        │  │  • 支持序列化/反序列化                   │  │
        │  │  • 统一的中间表示层                      │  │
        │  └────────────────────────────────────────┘  │
        └────────────┬───────────────────┬──────────────┘
                     │                   │
        ┌────────────┴───────────┬───────┴──────────────┐
        │                        │                       │
        ▼                        ▼                       ▼
┌──────────────┐      ┌──────────────┐      ┌──────────────┐
│ HTML         │      │ Markdown     │      │ 富文本       │
│ Serializer   │      │ Serializer   │      │ Renderer     │
│  Plugin      │      │  Plugin      │      │  Plugin      │
└──────┬───────┘      └──────┬───────┘      └──────┬───────┘
       │                     │                      │
       ▼                     ▼                      ▼
┌──────────────┐      ┌──────────────┐      ┌──────────────┐
│  HTML        │      │  Markdown    │      │ NSAttributed │
│  字符串      │      │  字符串      │      │  String      │
└──────────────┘      └──────────────┘      └──────────────┘

同级转换示例：
  HTML → Markdown:  HTMLParser → Document Model → MarkdownSerializer
  Markdown → HTML:  MarkdownParser → Document Model → HTMLSerializer
  富文本 → Markdown: AttributedTextConverter → Document Model → MarkdownSerializer
  任意格式 ↔ 任意格式: 只需实现对应的 Parser 和 Serializer 插件
```

### 1.2 核心设计原则

项目遵循以下核心设计原则：

1. **最简化原则（KISS）**: 
   - 保持每个模块职责单一、接口简洁
   - 避免过度设计，优先使用简单直接的实现
   - 代码清晰易懂，降低维护成本

2. **模块化设计**:
   - 每个功能模块独立，低耦合高内聚
   - 模块间通过明确的接口通信
   - 支持独立开发、测试和部署

3. **插件热插拔式可扩展**:
   - 解析器、渲染器、转换器均采用插件化设计
   - 运行时动态加载/卸载插件
   - 支持第三方扩展，无需修改核心代码
   - 通过注册机制实现插件发现和管理

4. **禁止硬编码**:
   - 所有配置、常量、映射关系必须通过配置文件或注册机制管理
   - 标签名称、属性名称、样式映射等均通过插件注册表动态配置
   - 禁止在代码中硬编码字符串常量（如标签名、属性名、样式值等）
   - 使用配置驱动的方式实现所有业务逻辑
   - 支持运行时修改配置，无需重新编译
   - 所有可扩展点（如标签处理、样式转换）必须通过接口和注册机制实现

5. **标签处理插件化**:
   - 目标格式的解析（如HTML标签的渲染）采用插件化设计
   - 框架提供默认的符合W3C等标准规范的处理插件
   - 支持自定义插件覆盖或扩展默认行为
   - 标签级别的处理插件，支持细粒度控制
   - 插件优先级机制：自定义插件可覆盖默认插件

6. **线程安全**:
   - 整个框架必须实现线程安全
   - 插件注册表、配置管理、Document Model 操作均需线程安全
   - 支持多线程并发解析、渲染、转换
   - 使用无锁数据结构或适当的同步机制
   - 避免全局状态，使用线程局部存储或同步机制保护共享状态

### 1.3 核心设计优势

1. **同级转换能力** ⭐: 
   - 通过统一的 Document Model，实现任意格式之间的同级转换
   - HTML ↔ Markdown ↔ 富文本 ↔ RTF ↔ LaTeX 等任意组合
   - 只需实现对应的 Parser（输入）和 Serializer（输出）插件
   - 转换路径：`格式A → Document Model → 格式B`
   - **这是本架构的核心优势，避免了 N×N 的转换器实现**

2. **平台无关性**: C++ 核心层可轻松移植到其他平台（Android、WebAssembly 等）

3. **双向转换**: 支持 HTML/Markdown ↔ Document Model ↔ NSAttributedString

4. **性能优化**: C++ 实现核心逻辑，性能优异

5. **易于扩展**: 插件化架构便于添加新格式支持（HTML、Markdown、未来可扩展 RTF、LaTeX 等）
   - 添加新格式只需实现 Parser 和 Serializer 插件
   - 自动获得与其他所有格式的转换能力

6. **测试友好**: 可以独立测试 Document Model，无需依赖平台特定代码

7. **构建灵活**: 同时支持 Swift Package Manager 和 Bazel 两种构建系统

---

## 2. 架构设计

### 2.1 整体架构

```
MarkupParser/
├── Core/                          # 核心模块（C++）
│   └── DocumentModel/             # 文档模型（C++实现）
│       ├── Document.hpp           # 文档根节点
│       ├── Node.hpp               # 节点基类
│       ├── Element.hpp            # 元素节点
│       ├── Text.hpp               # 文本节点
│       ├── Style.hpp               # 样式信息
│       ├── Attribute.hpp           # 属性信息
│       └── Serialization.hpp      # 序列化支持
│
├── Parsing/                       # 解析模块（插件化）
│   ├── PluginRegistry/            # 解析器插件注册表（C++）
│   │   ├── ParserPlugin.hpp       # 解析器插件接口
│   │   └── PluginRegistry.hpp     # 插件注册管理
│   ├── HTMLParser/                # HTML解析器插件（C++）
│   │   ├── HTMLParser.hpp         # HTML → Document Model
│   │   └── HTMLParser.cpp
│   └── MarkdownParser/            # Markdown解析器插件（C++）
│       ├── MarkdownParser.hpp     # Markdown → Document Model
│       └── MarkdownParser.cpp
│
├── Rendering/                     # 渲染模块（插件化）
│   ├── PluginRegistry/            # 渲染器插件注册表（C++）
│   │   ├── RendererPlugin.hpp     # 渲染器插件接口
│   │   └── PluginRegistry.hpp     # 插件注册管理
│   ├── AttributedTextRenderer/    # 富文本渲染器插件（C++）
│   │   ├── AttributedTextRenderer.hpp  # Document Model → NSAttributedString
│   │   └── AttributedTextRenderer.cpp
│   └── HTMLRenderer/              # HTML渲染器（Swift包装）
│       └── HTMLRenderer.swift
│
├── Conversion/                    # 转换模块（插件化）
│   ├── PluginRegistry/            # 转换器插件注册表（C++）
│   │   ├── ConverterPlugin.hpp    # 转换器插件接口
│   │   └── PluginRegistry.hpp     # 插件注册管理
│   └── HTMLConverter/             # HTML转换器插件（C++）
│       ├── HTMLConverter.hpp      # NSAttributedString → Document Model → HTML
│       └── HTMLConverter.cpp
│
├── Config/                        # 配置模块
│   ├── TagMappingConfig/          # 标签映射配置（JSON/YAML）
│   ├── StyleMappingConfig/        # 样式映射配置（JSON/YAML）
│   └── PluginConfig/              # 插件配置（JSON/YAML）
│
└── Bridge/                        # 桥接层
    └── SwiftBridge/               # Swift ↔ C++ 桥接
        ├── DocumentModelBridge.swift
        └── module.modulemap
```

### 2.2 数据流

#### HTML → 富文本
```
HTML String
    ↓
HTMLParser (C++)
    ↓
Document Model (C++)
    ↓
AttributedTextRenderer (C++)
    ↓
NSAttributedString (Swift)
```

#### 富文本 → HTML
```
NSAttributedString (Swift)
    ↓
HTMLConverter (C++)
    ↓
Document Model (C++)
    ↓
HTML Serialization (C++)
    ↓
HTML String
```

#### Markdown → 富文本
```
Markdown String
    ↓
MarkdownParser (C++)
    ↓
Document Model (C++)
    ↓
AttributedTextRenderer (C++)
    ↓
NSAttributedString (Swift)
```

#### 同级转换：任意格式 ↔ 任意格式

**核心设计理念**：通过统一的 Document Model，实现任意格式之间的同级转换。

**转换公式**：
```
格式A → Document Model → 格式B
```

**实现方式**：
- 输入格式：通过 Parser 插件解析为 Document Model
- 输出格式：通过 Serializer 插件将 Document Model 序列化为目标格式

**转换示例**：

1. **HTML → Markdown**
```
HTML String
    ↓
HTMLParser Plugin
    ↓
Document Model
    ↓
MarkdownSerializer Plugin
    ↓
Markdown String
```

2. **Markdown → HTML**
```
Markdown String
    ↓
MarkdownParser Plugin
    ↓
Document Model
    ↓
HTMLSerializer Plugin
    ↓
HTML String
```

3. **富文本 → Markdown**
```
NSAttributedString
    ↓
AttributedTextConverter Plugin
    ↓
Document Model
    ↓
MarkdownSerializer Plugin
    ↓
Markdown String
```

**扩展性**：
- 添加新格式支持：只需实现对应的 Parser 和 Serializer 插件
- 自动获得转换能力：新格式自动可以与所有现有格式进行转换
- 避免 N×N 问题：传统方式需要实现 N×N 个转换器，本架构只需 2N 个插件（N 个 Parser + N 个 Serializer）

**插件接口设计**：
```cpp
// 解析器插件：输入格式 → Document Model
class ParserPlugin {
    virtual std::unique_ptr<core::Document> parse(const std::string& input) = 0;
};

// 序列化器插件：Document Model → 输出格式
class SerializerPlugin {
    virtual std::string serialize(const core::Document& document) = 0;
};
```

---

## 3. 构建系统支持

### 3.1 Swift Package Manager (SPM) 支持

项目必须支持通过 Swift Package Manager 集成：

#### 3.1.1 Package.swift 结构

```swift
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
        // 外部依赖（如 libxml2）
    ],
    targets: [
        .target(
            name: "MarkupParserCore",
            dependencies: [],
            path: "Sources/Core",
            cxxSettings: [
                .headerSearchPath("include"),
                .define("MARKUP_PARSER_VERSION", to: "2.1")
            ]
        ),
        .target(
            name: "MarkupParser",
            dependencies: ["MarkupParserCore"],
            path: "Sources/Swift",
            swiftSettings: [
                .define("MARKUP_PARSER_VERSION", to: "2.1")
            ]
        ),
        .testTarget(
            name: "MarkupParserTests",
            dependencies: ["MarkupParser", "MarkupParserCore"]
        )
    ]
)
```

#### 3.1.2 目录结构要求

```
MarkupParser/
├── Package.swift
├── Sources/
│   ├── Core/              # C++ 核心代码
│   │   ├── include/       # 公共头文件
│   │   └── src/           # 实现文件
│   └── Swift/             # Swift 包装层
│       └── MarkupParser/
└── Tests/
    └── MarkupParserTests/
```

### 3.2 Bazel 支持

项目必须同时支持通过 Bazel 构建系统集成：

#### 3.2.1 BUILD 文件结构

```python
# BUILD
load("@rules_swift//swift:swift.bzl", "swift_library")
load("@rules_cc//cc:defs.bzl", "cc_library")

cc_library(
    name = "core",
    hdrs = glob(["Core/**/*.hpp"]),
    srcs = glob(["Core/**/*.cpp"]),
    includes = ["Core/include"],
    visibility = ["//visibility:public"],
)

swift_library(
    name = "markup_parser",
    srcs = glob(["Swift/**/*.swift"]),
    deps = [":core"],
    visibility = ["//visibility:public"],
)
```

#### 3.2.2 WORKSPACE 配置

```python
# WORKSPACE
load("@bazel_tools//tools/build_defs/repo:http.bzl", "http_archive")

# Swift 规则
http_archive(
    name = "rules_swift",
    # ... 配置
)

# C++ 规则
# ... 其他依赖
```

### 3.3 构建系统兼容性要求

1. **代码组织**: 源代码必须同时兼容 SPM 和 Bazel 的目录结构要求
2. **依赖管理**: 外部依赖（如 libxml2）必须在两个构建系统中都能正确配置
3. **模块映射**: C++ 模块映射文件需要同时支持两种构建系统
4. **测试支持**: 单元测试和集成测试必须在两种构建系统中都能运行
5. **CI/CD**: 持续集成必须同时验证两种构建系统

### 3.4 构建配置原则

- **禁止硬编码路径**: 所有路径必须通过构建系统变量配置
- **统一接口**: 两种构建系统生成的库必须提供相同的公共 API
- **条件编译**: 使用预处理器宏区分不同构建系统（如 `#ifdef BAZEL_BUILD`）
- **文档同步**: 两种构建系统的使用文档必须保持同步更新

---

## 4. Document Model 设计

### 3.1 C++ 核心数据结构

详见 [DESIGN_V2.md](./DESIGN_V2.md#3-document-model-设计) 中的详细设计。

核心组件：
- `Node`: 节点基类
- `Element`: 元素节点（标签）
- `Text`: 文本节点
- `Document`: 文档根节点
- `Attribute`: 属性信息
- `Style`: 样式信息

### 3.2 性能优化设计

1. **内存管理**: 使用 `std::unique_ptr` 管理节点所有权
2. **数据结构优化**: 使用 `std::vector` 而非 `std::map`（小数据更高效）
3. **序列化优化**: 流式序列化，避免大字符串构建

---

## 5. HTML 解析器设计

### 5.1 接口设计（插件化）

```cpp
namespace markup_parser::parsing {

// 解析器插件接口（禁止硬编码，通过注册机制管理）
class ParserPlugin {
public:
    virtual ~ParserPlugin() = default;
    virtual std::string name() const = 0;
    virtual std::vector<std::string> supportedFormats() const = 0;
    virtual std::unique_ptr<core::Document> parse(
        const std::string& input,
        const std::map<std::string, std::string>& options = {}
    ) = 0;
};

// HTML 解析器插件实现
class HTMLParserPlugin : public ParserPlugin {
public:
    struct Options {
        bool recover = true;
        bool ignoreBlanks = true;
        bool noNetwork = true;
        bool noImpliedElements = true;
        bool compactTextNodes = true;
    };
    
    std::string name() const override { return "html"; }
    std::vector<std::string> supportedFormats() const override {
        return {"html", "htm", "xhtml"};
    }
    
    std::unique_ptr<core::Document> parse(
        const std::string& html,
        const std::map<std::string, std::string>& options = {}
    ) override;
};

}
```

### 5.2 实现策略（基于 libxml2 SAX）

#### 5.2.1 核心实现

1. **集成 libxml2 SAX 解析器**
   - 使用 `htmlSAXHandler` 结构体注册回调函数
   - 使用 `htmlCreateMemoryParserCtxt` 创建解析上下文
   - 使用 `htmlParseDocument` 执行解析
   - 支持 HTML5 错误恢复和自动修复

2. **SAX 回调实现**
   - `startElement`: 创建 Element 节点，查找标签处理器插件，推入栈
   - `endElement`: 从栈中弹出 Element 节点，调用标签处理器的结束处理
   - `characters`: 创建 Text 节点，添加到当前 Element
   - `cdataBlock`: 处理 CDATA 区块
   - `comment`: 处理 HTML 注释（可选）
   - `error`/`warning`: 收集错误信息

3. **Document Model 构建**
   - 使用临时根元素收集所有顶级节点
   - 在 SAX 回调中实时构建 Document Model
   - 解析完成后，从临时根元素提取子节点创建 Document

4. **标签处理器集成**
   - 在 `startElement` 回调中查找标签处理器插件
   - 使用 `PluginRegistry::findTagHandlers` 查找处理器
   - 如果找到处理器，使用处理器创建 Element（禁止硬编码）

5. **配置系统集成**
   - 解析选项通过 `ConfigManager` 加载（禁止硬编码）
   - 标签映射通过配置文件管理
   - 自闭合标签列表通过配置系统管理
   - 所有常量、映射关系均通过配置系统管理

#### 5.2.2 性能优化

- **流式处理**: SAX 模式内存占用小，适合大文件（100KB+）
- **零拷贝**: 尽可能使用 `string_view` 或指针，避免字符串拷贝
- **对象池**: 对于频繁创建的对象（如 Attribute），可以使用对象池
- **延迟计算**: 样式计算、属性解析等可以延迟到需要时

#### 5.2.3 错误处理

- 使用 libxml2 的错误恢复机制
- 收集解析错误和警告信息
- 解析失败时返回 `nullptr` 或空 Document
- 提供详细的错误信息（通过配置系统管理错误消息格式）

#### 5.2.4 依赖管理

- **CMake**: 使用 `find_package(LibXml2 REQUIRED)`
- **Bazel**: 使用 `@libxml2//:libxml2` 依赖
- **Swift Package Manager**: 通过系统库链接 libxml2

---

## 6. Markdown 解析器设计

### 6.1 接口设计（插件化）

```cpp
namespace markup_parser::parsing {

// Markdown 解析器插件实现
class MarkdownParserPlugin : public ParserPlugin {
public:
    struct Options {
        bool enableGFM = true;              // GitHub Flavored Markdown
        bool enableTables = true;            // 表格支持
        bool enableStrikethrough = true;     // 删除线支持
        bool enableTaskLists = true;         // 任务列表支持
        bool enableAutolinks = true;         // 自动链接
        bool enableFootnotes = true;         // 脚注支持
    };
    
    std::string name() const override { return "markdown"; }
    std::vector<std::string> supportedFormats() const override {
        return {"md", "markdown", "mdown"};
    }
    
    std::unique_ptr<core::Document> parse(
        const std::string& markdown,
        const std::map<std::string, std::string>& options = {}
    ) override;
};

}
```

### 6.2 Markdown 特性支持

#### 6.2.1 基础语法

- **标题**: `# H1` 到 `###### H6` → `<h1>` 到 `<h6>`
- **段落**: 空行分隔 → `<p>`
- **强调**: `*italic*`, `**bold**` → `<em>`, `<strong>`
- **代码**: `` `inline` `` → `<code>`, ` ```block``` ` → `<pre><code>`
- **链接**: `[text](url)` → `<a href="url">text</a>`
- **图片**: `![alt](src)` → `<img src="src" alt="alt">`
- **列表**: `- item` / `1. item` → `<ul>` / `<ol>`
- **引用**: `> quote` → `<blockquote>`
- **水平线**: `---` → `<hr>`

#### 6.2.2 GitHub Flavored Markdown (GFM)

- **表格**: `| col1 | col2 |` → `<table>`
- **删除线**: `~~text~~` → `<s>`
- **任务列表**: `- [ ] task` → `<input type="checkbox">`
- **自动链接**: URL 自动转换为链接
- **围栏代码块**: 支持语法高亮标识

#### 6.2.3 实现策略

- 使用自研解析器或集成成熟库（如 cmark、marked）
- **Markdown 语法规则通过配置文件定义，禁止硬编码**
- 解析后统一转换为 Document Model
- 支持扩展语法（通过插件配置）

### 6.3 Markdown → Document Model 映射

所有 Markdown 元素到 Document Model 的映射关系通过配置文件管理：

```json
{
  "markdown_mappings": {
    "heading": {
      "h1": { "tag": "h1", "defaultStyle": "font-size: 2em" },
      "h2": { "tag": "h2", "defaultStyle": "font-size: 1.5em" }
    },
    "emphasis": {
      "italic": { "tag": "em" },
      "bold": { "tag": "strong" }
    },
    "code": {
      "inline": { "tag": "code" },
      "block": { "tag": "pre" }
    }
  }
}
```

---

## 7. 富文本渲染器设计

### 7.1 接口设计（插件化）

```cpp
namespace markup_parser::rendering {

// 渲染器插件接口（禁止硬编码，通过注册机制管理）
class RendererPlugin {
public:
    virtual ~RendererPlugin() = default;
    virtual std::string name() const = 0;
    virtual std::vector<TextFragment> render(
        const core::Document& document,
        const std::map<std::string, std::string>& config = {}
    ) = 0;
};

struct RenderConfig {
    std::string defaultFontFamily = "system";
    double defaultFontSize = 17.0;
    std::string defaultTextColor = "black";
    std::string linkColor = "blue";
    // ... 更多配置（通过配置文件加载，禁止硬编码）
};

struct TextFragment {
    std::string text;
    std::vector<TextAttribute> attributes;
};

// 富文本渲染器插件实现
class AttributedTextRendererPlugin : public RendererPlugin {
public:
    std::string name() const override { return "attributed_text"; }
    
    std::vector<TextFragment> render(
        const core::Document& document,
        const std::map<std::string, std::string>& config = {}
    ) override;
};

}
```

### 7.2 标签处理插件化设计

**核心思想**：目标格式的解析（如HTML标签的渲染）采用插件化设计，支持标签级别的细粒度控制。

#### 7.2.1 标签处理器接口

```cpp
namespace markup_parser::rendering {

// 标签处理器接口（线程安全）
class TagHandlerPlugin {
public:
    virtual ~TagHandlerPlugin() = default;
    
    // 处理器名称
    virtual std::string name() const = 0;
    
    // 支持的标签列表（空列表表示支持所有标签）
    virtual std::vector<std::string> supportedTags() const = 0;
    
    // 处理器优先级（数字越大优先级越高，自定义插件可覆盖默认插件）
    virtual int priority() const { return 0; }
    
    // 处理开始标签
    virtual void handleStartTag(
        const core::Element& element,
        RenderContext& context,
        std::vector<TextFragment>& fragments
    ) = 0;
    
    // 处理结束标签
    virtual void handleEndTag(
        const core::Element& element,
        RenderContext& context,
        std::vector<TextFragment>& fragments
    ) = 0;
    
    // 处理文本节点
    virtual void handleText(
        const core::Text& text,
        RenderContext& context,
        std::vector<TextFragment>& fragments
    ) = 0;
};

// 渲染上下文（线程安全）
class RenderContext {
public:
    // 获取当前样式栈
    const std::vector<Style>& getStyleStack() const;
    
    // 推送样式
    void pushStyle(const Style& style);
    
    // 弹出样式
    void popStyle();
    
    // 获取配置
    const RenderConfig& getConfig() const;
    
    // 线程安全的属性构建器
    TextAttributeBuilder& getAttributeBuilder();
};

}
```

#### 7.2.2 默认W3C标准标签处理器

框架提供符合W3C标准的默认标签处理器：

```cpp
namespace markup_parser::rendering::handlers {

// 默认标签处理器基类
class DefaultTagHandler : public TagHandlerPlugin {
public:
    int priority() const override { return 100; } // 默认优先级
};

// 标题标签处理器（h1-h6）
class HeadingHandler : public DefaultTagHandler {
public:
    std::string name() const override { return "heading"; }
    std::vector<std::string> supportedTags() const override {
        return {"h1", "h2", "h3", "h4", "h5", "h6"};
    }
    void handleStartTag(...) override;
    void handleEndTag(...) override;
};

// 强调标签处理器（strong, em）
class EmphasisHandler : public DefaultTagHandler {
public:
    std::string name() const override { return "emphasis"; }
    std::vector<std::string> supportedTags() const override {
        return {"strong", "em", "b", "i", "u", "s"};
    }
    void handleStartTag(...) override;
    void handleEndTag(...) override;
};

// 链接标签处理器
class LinkHandler : public DefaultTagHandler {
public:
    std::string name() const override { return "link"; }
    std::vector<std::string> supportedTags() const override {
        return {"a"};
    }
    void handleStartTag(...) override;
    void handleEndTag(...) override;
};

// 列表标签处理器
class ListHandler : public DefaultTagHandler {
public:
    std::string name() const override { return "list"; }
    std::vector<std::string> supportedTags() const override {
        return {"ul", "ol", "li"};
    }
    void handleStartTag(...) override;
    void handleEndTag(...) override;
};

// ... 更多默认处理器（p, div, span, code, pre, blockquote, table等）

}
```

#### 7.2.3 自定义标签处理器

支持用户自定义标签处理器，可覆盖或扩展默认行为：

```cpp
// 自定义标签处理器示例
class CustomStrongHandler : public TagHandlerPlugin {
public:
    std::string name() const override { return "custom_strong"; }
    std::vector<std::string> supportedTags() const override {
        return {"strong"}; // 只处理 strong 标签
    }
    
    // 高优先级，覆盖默认处理器
    int priority() const override { return 200; }
    
    void handleStartTag(
        const core::Element& element,
        RenderContext& context,
        std::vector<TextFragment>& fragments
    ) override {
        // 自定义处理逻辑：使用更大的字体和红色
        auto style = Style::create();
        style.setFontSize(20.0);
        style.setColor("red");
        context.pushStyle(style);
    }
    
    void handleEndTag(...) override {
        context.popStyle();
    }
    
    void handleText(...) override {
        // 使用默认文本处理
    }
};

// 注册自定义处理器
PluginRegistry::instance().registerTagHandler(
    std::make_unique<CustomStrongHandler>()
);
```

#### 7.2.4 标签处理器注册机制

```cpp
namespace markup_parser::plugin {

class PluginRegistry {
public:
    // 注册标签处理器（线程安全）
    void registerTagHandler(std::unique_ptr<rendering::TagHandlerPlugin> handler);
    
    // 根据标签名查找处理器（按优先级排序）
    std::vector<rendering::TagHandlerPlugin*> findTagHandlers(const std::string& tagName);
    
    // 获取默认处理器列表
    std::vector<rendering::TagHandlerPlugin*> getDefaultHandlers();
    
    // 从配置文件加载标签处理器配置
    void loadTagHandlerConfig(const std::string& configPath);
};

}
```

#### 7.2.5 标签处理器配置

通过配置文件管理标签处理器：

```json
{
  "tag_handlers": {
    "default": {
      "enabled": true,
      "handlers": [
        {
          "name": "heading",
          "class": "HeadingHandler",
          "tags": ["h1", "h2", "h3", "h4", "h5", "h6"],
          "priority": 100,
          "config": {
            "h1": { "fontSize": 24, "fontWeight": "bold" },
            "h2": { "fontSize": 20, "fontWeight": "bold" }
          }
        },
        {
          "name": "emphasis",
          "class": "EmphasisHandler",
          "tags": ["strong", "em", "b", "i"],
          "priority": 100
        }
      ]
    },
    "custom": [
      {
        "name": "custom_strong",
        "class": "CustomStrongHandler",
        "tags": ["strong"],
        "priority": 200,
        "enabled": true
      }
    ]
  }
}
```

### 7.3 样式映射配置

所有样式到 NSAttributedString 属性的映射通过配置文件管理：

```json
{
  "style_mappings": {
    "font-weight": {
      "bold": { "attribute": "NSFont", "value": "boldSystemFont" },
      "normal": { "attribute": "NSFont", "value": "systemFont" }
    },
    "color": {
      "attribute": "NSForegroundColorAttributeName",
      "parser": "hexColor"
    },
    "text-decoration": {
      "underline": { "attribute": "NSUnderlineStyleAttributeName" },
      "line-through": { "attribute": "NSStrikethroughStyleAttributeName" }
    }
  }
}
```

---

## 8. 格式转换器设计（Parser + Serializer 组合）

### 8.1 设计理念

**核心思想**：转换器不是独立的组件，而是通过 Parser（解析器）和 Serializer（序列化器）的组合实现。

**转换流程**：
```
输入格式 → Parser Plugin → Document Model → Serializer Plugin → 输出格式
```

**优势**：
- **避免重复实现**：不需要为每种格式组合实现独立的转换器
- **自动获得转换能力**：添加新的 Parser 或 Serializer 后，自动获得所有相关转换能力
- **统一管理**：所有格式转换通过统一的插件注册表管理

### 8.2 Serializer 插件接口

```cpp
namespace markup_parser::serialization {

// 序列化器插件接口（禁止硬编码，通过注册机制管理）
class SerializerPlugin {
public:
    virtual ~SerializerPlugin() = default;
    virtual std::string name() const = 0;
    virtual std::string outputFormat() const = 0;
    virtual std::string serialize(
        const core::Document& document,
        const std::map<std::string, std::string>& options = {}
    ) = 0;
};

// HTML 序列化器插件实现
class HTMLSerializerPlugin : public SerializerPlugin {
public:
    struct Options {
        bool prettyPrint = false;
        bool escapeEntities = true;
        bool preserveWhitespace = false;
    };
    
    std::string name() const override { return "html"; }
    std::string outputFormat() const override { return "html"; }
    
    std::string serialize(
        const core::Document& document,
        const std::map<std::string, std::string>& options = {}
    ) override;
};

// Markdown 序列化器插件实现
class MarkdownSerializerPlugin : public SerializerPlugin {
public:
    struct Options {
        bool enableGFM = true;
        bool enableTables = true;
    };
    
    std::string name() const override { return "markdown"; }
    std::string outputFormat() const override { return "markdown"; }
    
    std::string serialize(
        const core::Document& document,
        const std::map<std::string, std::string>& options = {}
    ) override;
};

}
```

### 8.3 转换器组合实现

```cpp
namespace markup_parser::conversion {

// 转换器：通过 Parser + Serializer 组合实现
class FormatConverter {
public:
    // 转换：输入格式 → 输出格式
    static std::string convert(
        const std::string& input,
        const std::string& inputFormat,
        const std::string& outputFormat,
        const std::map<std::string, std::string>& options = {}
    ) {
        // 1. 通过输入格式找到对应的 Parser
        auto* parser = PluginRegistry::instance().findParser(inputFormat);
        if (!parser) {
            throw std::runtime_error("Parser not found for format: " + inputFormat);
        }
        
        // 2. 解析为 Document Model
        auto document = parser->parse(input, options);
        
        // 3. 通过输出格式找到对应的 Serializer
        auto* serializer = PluginRegistry::instance().findSerializer(outputFormat);
        if (!serializer) {
            throw std::runtime_error("Serializer not found for format: " + outputFormat);
        }
        
        // 4. 序列化为目标格式
        return serializer->serialize(*document, options);
    }
};

}
```

### 8.4 特殊转换器（富文本相关）

对于富文本（NSAttributedString）的特殊处理：

```cpp
namespace markup_parser::conversion {

// 富文本转换器：处理 NSAttributedString 的特殊情况
class AttributedTextConverter {
public:
    // 富文本 → Document Model
    static std::unique_ptr<core::Document> convertFromAttributedText(
        const std::vector<rendering::TextFragment>& fragments
    );
    
    // Document Model → 富文本（通过渲染器）
    static std::vector<rendering::TextFragment> convertToAttributedText(
        const core::Document& document
    );
};

}
```

**注意**：富文本转换器主要用于处理 NSAttributedString 的特殊属性，最终仍通过 Document Model 与其他格式进行转换。

---

## 9. 插件化扩展设计

### 9.1 插件注册机制

所有解析器、渲染器、转换器均通过统一的插件注册表管理：

```cpp
namespace markup_parser::plugin {

class PluginRegistry {
public:
    // 单例模式
    static PluginRegistry& instance();
    
    // 注册解析器插件（输入格式 → Document Model）
    void registerParser(std::unique_ptr<parsing::ParserPlugin> plugin);
    
    // 注册序列化器插件（Document Model → 输出格式）
    void registerSerializer(std::unique_ptr<serialization::SerializerPlugin> plugin);
    
    // 注册渲染器插件（Document Model → 富文本）
    void registerRenderer(std::unique_ptr<rendering::RendererPlugin> plugin);
    
    // 根据格式查找解析器
    parsing::ParserPlugin* findParser(const std::string& format);
    
    // 根据格式查找序列化器
    serialization::SerializerPlugin* findSerializer(const std::string& format);
    
    // 根据名称查找渲染器
    rendering::RendererPlugin* findRenderer(const std::string& name);
    
    // 获取所有支持的输入格式
    std::vector<std::string> getSupportedInputFormats() const;
    
    // 获取所有支持的输出格式
    std::vector<std::string> getSupportedOutputFormats() const;
    
    // 检查格式转换是否支持
    bool isConversionSupported(const std::string& inputFormat, const std::string& outputFormat) const;
    
    // 从配置文件加载插件配置
    void loadConfig(const std::string& configPath);
    
    // 动态加载插件（运行时）
    bool loadPlugin(const std::string& pluginPath);
    
    // 卸载插件
    bool unloadPlugin(const std::string& pluginName);
};

}
```

### 9.2 插件配置文件

所有插件配置通过 JSON/YAML 文件管理，禁止硬编码：

```json
{
  "plugins": {
    "parsers": [
      {
        "name": "html",
        "class": "HTMLParserPlugin",
        "formats": ["html", "htm", "xhtml"],
        "config": {
          "tag_mapping": "config/tag_mapping.json",
          "default_options": {
            "recover": true,
            "ignoreBlanks": true
          }
        }
      },
      {
        "name": "markdown",
        "class": "MarkdownParserPlugin",
        "formats": ["md", "markdown"],
        "config": {
          "markdown_mapping": "config/markdown_mapping.json",
          "enable_gfm": true
        }
      }
    ],
    "serializers": [
      {
        "name": "html",
        "class": "HTMLSerializerPlugin",
        "output_format": "html",
        "config": {
          "default_options": {
            "prettyPrint": false,
            "escapeEntities": true
          }
        }
      },
      {
        "name": "markdown",
        "class": "MarkdownSerializerPlugin",
        "output_format": "markdown",
        "config": {
          "default_options": {
            "enable_gfm": true,
            "enable_tables": true
          }
        }
      }
    ],
    "renderers": [
      {
        "name": "attributed_text",
        "class": "AttributedTextRendererPlugin",
        "config": {
          "style_mapping": "config/style_mapping.json"
        }
      }
    ]
  },
  "conversion_matrix": {
    "description": "自动生成：基于已注册的 parsers 和 serializers，自动支持所有格式组合的转换",
    "supported_conversions": [
      "html ↔ markdown",
      "html ↔ attributed_text",
      "markdown ↔ attributed_text"
    ]
  }
}
```

### 9.3 热插拔机制

1. **运行时加载**: 支持在运行时动态加载插件库（.so/.dylib/.dll）
2. **插件发现**: 自动扫描插件目录，发现可用插件
3. **版本管理**: 插件版本兼容性检查
4. **依赖管理**: 插件依赖关系解析和加载
5. **生命周期管理**: 插件的加载、初始化、卸载流程

### 9.4 扩展点设计

#### 9.4.1 解析器扩展点

- **自定义标签处理**: 通过注册标签处理器扩展
- **自定义属性解析**: 通过注册属性解析器扩展
- **自定义语法规则**: Markdown 等格式的语法规则可配置

#### 9.4.2 渲染器扩展点

- **自定义样式转换**: 通过注册样式转换器扩展
- **自定义属性映射**: NSAttributedString 属性映射可配置
- **自定义渲染策略**: 支持不同的渲染策略（如简化模式、完整模式）

#### 9.4.3 转换器扩展点

- **自定义输出格式**: 支持输出为 HTML、Markdown、RTF 等
- **自定义序列化规则**: 序列化规则可配置
- **自定义优化策略**: 输出优化策略可配置

### 9.5 第三方插件开发

提供插件开发 SDK，支持第三方开发者扩展：

```cpp
// 插件开发示例
class CustomParserPlugin : public parsing::ParserPlugin {
public:
    std::string name() const override { return "custom"; }
    std::vector<std::string> supportedFormats() const override {
        return {"custom"};
    }
    std::unique_ptr<core::Document> parse(
        const std::string& input,
        const std::map<std::string, std::string>& options = {}
    ) override {
        // 自定义解析逻辑
    }
};

// 插件注册
MARKUP_PARSER_PLUGIN_REGISTER(CustomParserPlugin);
```

---

## 10. 线程安全设计

### 10.1 设计原则

整个框架必须实现线程安全，支持多线程并发操作：

1. **无状态设计优先**: 尽可能使用无状态设计，避免共享状态
2. **线程局部存储**: 对于需要状态的对象，使用线程局部存储
3. **适当的同步机制**: 必须共享的状态使用适当的同步机制（互斥锁、读写锁、原子操作等）
4. **不可变数据结构**: Document Model 等核心数据结构设计为不可变或提供不可变视图

### 10.2 线程安全组件设计

#### 10.2.1 插件注册表（线程安全）

```cpp
namespace markup_parser::plugin {

class PluginRegistry {
private:
    // 使用读写锁保护插件注册表
    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, std::unique_ptr<ParserPlugin>> parsers_;
    std::unordered_map<std::string, std::unique_ptr<SerializerPlugin>> serializers_;
    std::unordered_map<std::string, std::unique_ptr<TagHandlerPlugin>> tagHandlers_;
    
public:
    static PluginRegistry& instance() {
        static PluginRegistry instance; // 线程安全的单例（C++11）
        return instance;
    }
    
    // 注册解析器（写操作，需要写锁）
    void registerParser(std::unique_ptr<ParserPlugin> plugin) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        parsers_[plugin->name()] = std::move(plugin);
    }
    
    // 查找解析器（读操作，共享锁）
    ParserPlugin* findParser(const std::string& format) const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        auto it = parsers_.find(format);
        return (it != parsers_.end()) ? it->second.get() : nullptr;
    }
    
    // ... 其他方法类似
};

}
```

#### 10.2.2 Document Model（不可变设计）

```cpp
namespace markup_parser::core {

// Document Model 设计为不可变，支持多线程并发读取
class Document {
private:
    std::shared_ptr<const Node> root_; // 使用 shared_ptr 实现不可变共享
    
public:
    // 只读操作，线程安全
    const Node* getRoot() const { return root_.get(); }
    
    // 创建新 Document（不修改原对象）
    std::unique_ptr<Document> appendChild(std::unique_ptr<Node> child) const {
        // 创建新 Document，原对象不变
        auto newDoc = std::make_unique<Document>();
        // ... 构建新树
        return newDoc;
    }
};

}
```

#### 10.2.3 渲染上下文（线程局部存储）

```cpp
namespace markup_parser::rendering {

// 渲染上下文使用线程局部存储，每个线程有独立的上下文
class RenderContext {
private:
    thread_local static std::unique_ptr<RenderContext> tls_context_;
    
    std::vector<Style> styleStack_;
    RenderConfig config_;
    TextAttributeBuilder attributeBuilder_;
    
public:
    // 获取当前线程的渲染上下文
    static RenderContext& current() {
        if (!tls_context_) {
            tls_context_ = std::make_unique<RenderContext>();
        }
        return *tls_context_;
    }
    
    // 所有方法都是线程安全的（因为每个线程有独立实例）
    void pushStyle(const Style& style) {
        styleStack_.push_back(style);
    }
    
    void popStyle() {
        if (!styleStack_.empty()) {
            styleStack_.pop_back();
        }
    }
};

}
```

#### 10.2.4 配置管理（线程安全）

```cpp
namespace markup_parser::config {

class ConfigManager {
private:
    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, ConfigValue> config_;
    
public:
    // 加载配置（写操作）
    void loadConfig(const std::string& path) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        // 加载配置...
    }
    
    // 读取配置（读操作）
    ConfigValue get(const std::string& key) const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        auto it = config_.find(key);
        return (it != config_.end()) ? it->second : ConfigValue();
    }
    
    // 更新配置（写操作）
    void set(const std::string& key, const ConfigValue& value) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        config_[key] = value;
    }
};

}
```

### 10.3 并发使用示例

```cpp
// 多线程并发解析示例
void parseInParallel(const std::vector<std::string>& htmls) {
    std::vector<std::future<std::unique_ptr<Document>>> futures;
    
    for (const auto& html : htmls) {
        futures.push_back(std::async(std::launch::async, [&html]() {
            // 每个线程独立解析，线程安全
            auto parser = PluginRegistry::instance().findParser("html");
            return parser->parse(html);
        }));
    }
    
    // 等待所有解析完成
    for (auto& future : futures) {
        auto doc = future.get();
        // 处理文档...
    }
}

// 多线程并发渲染示例
void renderInParallel(const std::vector<Document>& documents) {
    std::vector<std::future<std::vector<TextFragment>>> futures;
    
    for (const auto& doc : documents) {
        futures.push_back(std::async(std::launch::async, [&doc]() {
            // 每个线程使用独立的 RenderContext，线程安全
            auto renderer = PluginRegistry::instance().findRenderer("attributed_text");
            return renderer->render(doc);
        }));
    }
    
    // 等待所有渲染完成
    for (auto& future : futures) {
        auto fragments = future.get();
        // 处理片段...
    }
}
```

### 10.4 线程安全保证

1. **插件注册表**: 使用读写锁保护，支持并发读取
2. **Document Model**: 不可变设计，多线程可安全并发读取
3. **渲染上下文**: 线程局部存储，每个线程独立实例
4. **配置管理**: 使用读写锁保护，支持并发读取
5. **标签处理器**: 无状态设计或线程局部状态
6. **解析器/序列化器**: 无状态设计，可并发使用

### 10.5 性能考虑

- **读多写少场景**: 使用读写锁，提高并发读取性能
- **无锁设计**: 尽可能使用无锁数据结构（如原子操作、无锁队列）
- **线程局部存储**: 避免锁竞争，提高性能
- **不可变数据结构**: 避免写时复制，提高并发性能

---

## 11. Swift API 设计

### 11.1 高级 API

```swift
@available(iOS 13.0, macOS 10.15, *)
public class HTMLRenderer {
    /// 渲染 HTML 为富文本（同步）
    public func render(_ html: String) throws -> NSAttributedString
    
    /// 渲染 HTML 为富文本（异步）
    public func renderAsync(_ html: String) async throws -> NSAttributedString
    
    /// 将富文本转换为 HTML
    public func convertToHTML(_ attributedString: NSAttributedString) throws -> String
}
```

### 11.2 Swift 版本兼容

- **Swift 5.9**: 使用条件编译支持
- **Swift 6.0+**: 完整支持 Sendable 和严格并发
- **线程安全**: 所有 API 都是线程安全的，支持并发调用

### 11.3 同级转换 API（核心功能）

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

### 10.4 便捷 API（基于同级转换）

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

### 10.5 插件管理 API

```swift
@available(iOS 13.0, macOS 10.15, *)
public extension MarkupParser {
    /// 注册解析器插件
    func registerParser(_ parser: ParserPlugin)
    
    /// 注册序列化器插件
    func registerSerializer(_ serializer: SerializerPlugin)
    
    /// 注册渲染器插件
    func registerRenderer(_ renderer: RendererPlugin)
    
    /// 从配置文件加载插件
    func loadPlugins(from configPath: String) throws
}
```

---

## 12. W3C 标准标签支持

详见 [W3C_TAGS_SUPPORT.md](./W3C_TAGS_SUPPORT.md)

### 11.1 支持的标签类别

- ✅ 文档结构标签（html, head, body 等）
- ✅ 文本内容标签（p, h1-h6, span, div 等）
- ✅ 文本格式标签（strong, em, u, s 等）
- ✅ 列表标签（ul, ol, li 等）
- ✅ 表格标签（table, tr, td 等）
- ✅ 表单标签（form, input, button 等）
- ✅ 媒体标签（img, audio, video 等）
- ✅ 链接标签（a, nav 等）
- ✅ HTML5 语义化标签（article, section 等）

### 11.2 属性支持

- ✅ 全局属性（id, class, style, title 等）
- ✅ 特定标签属性（src, href, colspan 等）
- ✅ 自定义数据属性（data-*）
- ✅ 无障碍属性（aria-*）

### 11.3 样式支持

- ✅ CSS 文本样式（color, font-size, font-weight 等）
- ✅ CSS 布局样式（margin, padding, display 等）
- ✅ CSS 类支持（通过样式表）
- ✅ 内联样式解析

**注意**: 所有标签、属性、样式的映射关系通过配置文件管理，禁止硬编码。

---

## 13. 性能考虑

### 12.1 性能目标

- **小文件（< 10KB）**: < 10ms
- **中等文件（10KB - 100KB）**: < 100ms
- **大文件（100KB - 1MB）**: < 1s
- **内存占用**: 不超过输入大小的 3 倍

### 12.2 优化策略

1. **C++ 层优化**: 零拷贝设计、对象池、延迟计算
2. **Swift 桥接优化**: 批量操作、缓存、异步处理
3. **插件系统优化**: 延迟加载、插件缓存、配置缓存

---

## 14. 实施计划

### 阶段一：Document Model（C++）⭐ 当前阶段
1. 实现核心数据结构（Node, Element, Text, Document）
2. 实现树操作（appendChild, removeChild 等）
3. 实现序列化/反序列化
4. **实现配置系统（禁止硬编码）**
5. 单元测试

### 阶段二：插件系统框架（C++）
1. 设计插件接口（ParserPlugin, SerializerPlugin, RendererPlugin）
2. 实现插件注册表（PluginRegistry）
3. 实现插件加载/卸载机制
4. 实现配置文件解析（JSON/YAML）
5. **实现标签映射配置系统（禁止硬编码）**
6. 实现格式转换检查机制（isConversionSupported）
7. 单元测试

### 阶段三：HTML 解析器插件（C++）
1. 集成 libxml2
2. 实现 HTMLParserPlugin（基于插件接口）
3. 实现 SAX → Document Model 转换
4. **通过配置文件管理标签映射（禁止硬编码）**
5. 性能优化
6. 单元测试

### 阶段四：HTML 序列化器插件（C++）
1. 实现 HTMLSerializerPlugin（基于插件接口）
2. 实现 Document Model → HTML 序列化
3. **通过配置文件管理序列化规则（禁止硬编码）**
4. 支持格式化输出选项
5. 单元测试

### 阶段五：Markdown 解析器插件（C++）
1. 选择/实现 Markdown 解析库
2. 实现 MarkdownParserPlugin（基于插件接口）
3. 实现 Markdown → Document Model 转换
4. **通过配置文件管理 Markdown 语法映射（禁止硬编码）**
5. 支持 GFM 扩展语法
6. 单元测试

### 阶段六：Markdown 序列化器插件（C++）
1. 实现 MarkdownSerializerPlugin（基于插件接口）
2. 实现 Document Model → Markdown 序列化
3. **通过配置文件管理 Markdown 序列化规则（禁止硬编码）**
4. 支持 GFM 扩展语法输出
5. 单元测试

### 阶段七：同级转换实现（C++）
1. 实现 FormatConverter（Parser + Serializer 组合）
2. 实现转换路径自动发现
3. 实现转换选项传递机制
4. **验证 HTML ↔ Markdown 同级转换**
5. 性能优化（转换缓存）
6. 单元测试

### 阶段八：富文本渲染器插件（C++）
1. 实现 AttributedTextRendererPlugin（基于插件接口）
2. 实现 Document Model → 富文本片段
3. **通过配置文件管理样式映射（禁止硬编码）**
4. 样式解析和合并
5. 性能优化
6. 单元测试

### 阶段九：富文本转换器（C++）
1. 实现 AttributedTextConverter（处理 NSAttributedString 特殊属性）
2. 实现富文本 → Document Model
3. **通过配置文件管理属性映射（禁止硬编码）**
4. 单元测试

### 阶段十：构建系统支持
1. 配置 Swift Package Manager（Package.swift）
2. 配置 Bazel 构建（BUILD, WORKSPACE）
3. 确保两种构建系统兼容性
4. 编写构建文档
5. CI/CD 集成测试

### 阶段十一：Swift 桥接
1. 实现 C++ ↔ Swift 桥接
2. 实现同级转换 Swift API（convert 方法）
3. 实现便捷 API（renderHTML, convertToMarkdown 等）
4. 实现插件管理 Swift API
5. 异步支持
6. 单元测试

### 阶段十二：集成测试和优化
1. 端到端测试（HTML、Markdown、同级转换）
2. 插件系统测试（热插拔、配置加载）
3. **同级转换测试（所有格式组合）**
4. 性能基准测试
5. 内存分析
6. 构建系统验证（SPM、Bazel）
7. 文档完善

---

## 11. 技术规范

### 11.1 Swift 规范

- **命名**: 遵循 Swift API 设计指南
- **并发**: 支持 Swift 5.9 和 6.0+
- **文档**: 所有公共 API 有完整文档注释
- **测试**: 代码覆盖率 ≥ 90%

### 11.2 C++ 规范

- **标准**: C++17 或更高
- **命名**: PascalCase（类）、camelCase（函数）
- **内存**: 使用智能指针管理
- **线程**: 线程安全设计
- **文档**: Doxygen 风格注释

### 11.3 编码规范（禁止硬编码）

- **配置驱动**: 所有业务逻辑必须通过配置或注册机制实现，禁止硬编码
- **标签映射**: HTML/Markdown 标签到 Document Model 的映射通过插件注册表配置
- **样式转换**: CSS 样式到 NSAttributedString 属性的转换规则通过配置文件定义
- **常量管理**: 所有字符串常量（标签名、属性名、样式名等）必须通过常量表或配置管理
- **接口抽象**: 所有可扩展点必须通过接口和注册机制实现，不允许直接调用具体实现
- **配置验证**: 所有配置必须在加载时进行验证，确保完整性和正确性
- **运行时配置**: 支持运行时修改配置，无需重新编译代码

---

## 12. 相关文档

- [W3C 标准标签支持](./W3C_TAGS_SUPPORT.md) - 详细的标签支持列表
- [README](./README.md) - 项目说明和使用指南
- [BAZEL](./BAZEL.md) - Bazel 构建说明

---

**文档版本**: 1.0.0  
**最后更新**: 2025  
**维护者**: 夜随风雨(arcangelw)

---

## 更新日志

### 版本 2.2（2025）

- ✅ **核心设计理念更新：同级转换能力** ⭐
  - 通过统一的 Document Model 实现任意格式之间的同级转换
  - HTML ↔ Markdown ↔ 富文本 ↔ RTF 等任意组合
  - 转换器设计改为 Parser + Serializer 组合模式
  - 避免 N×N 转换器实现，只需 2N 个插件（N 个 Parser + N 个 Serializer）
- ✅ 更新架构图：展示同级转换能力
- ✅ 添加 Serializer 插件接口设计
- ✅ 更新插件注册机制：支持 Serializer 插件
- ✅ 更新 Swift API：添加同级转换 API（convert 方法）
- ✅ 更新实施计划：添加 Serializer 插件和同级转换实施阶段

### 版本 2.1（2025）

- ✅ 添加构建系统支持：同时支持 Swift Package Manager 和 Bazel
- ✅ 添加 Markdown 解析器设计：基于插件化架构
- ✅ 强化设计原则：最简化、模块化、插件热插拔式可扩展
- ✅ **新增核心原则：禁止硬编码** - 所有配置、映射关系必须通过配置文件或注册机制管理
- ✅ 完善插件化扩展设计：统一的插件注册机制、热插拔支持
- ✅ 更新实施计划：包含插件系统、Markdown 支持、构建系统等阶段

