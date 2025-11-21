# MarkupParser 核心架构设计文档

## 📋 文档概述

本文档描述 MarkupParser 的**核心实现层（C++）**，这是平台无关的核心层，可移植到任何支持 C++ 的平台（iOS、Android、WebAssembly、Linux、Windows 等）。

**核心特性**：
- 平台无关的 C++ 实现
- 统一的 Document Model 中间数据层
- 插件化架构（Parser、Serializer、TagHandler）
- 线程安全设计
- 禁止硬编码，配置驱动

**版本**: 1.0.0  
**日期**: 2025  
**作者**: 夜随风雨(arcangelw)

---

## 目录

1. [核心设计理念](#1-核心设计理念)
2. [核心架构设计](#2-核心架构设计)
3. [Document Model 设计](#3-document-model-设计)
4. [插件系统设计](#4-插件系统设计)
5. [解析器插件设计](#5-解析器插件设计)
6. [序列化器插件设计](#6-序列化器插件设计)
7. [标签处理器插件设计](#7-标签处理器插件设计)
8. [线程安全设计](#8-线程安全设计)
9. [配置系统设计](#9-配置系统设计)
10. [构建系统支持](#10-构建系统支持)
11. [性能考虑](#11-性能考虑)
12. [实施计划](#12-实施计划)

---

## 1. 核心设计理念

### 1.1 平台无关设计

核心层采用纯 C++ 实现，不依赖任何平台特定 API：

```
┌─────────────────────────────────────────────────────────┐
│          C++ 核心层（平台无关）                            │
│  ┌──────────────────────────────────────────────────┐  │
│  │  • Document Model（文档树结构）                    │  │
│  │  • 插件系统（Parser、Serializer、TagHandler）      │  │
│  │  • 配置系统（JSON/YAML）                           │  │
│  │  • 线程安全机制                                    │  │
│  └──────────────────────────────────────────────────┘  │
└────────────┬───────────────────────────┬────────────────┘
             │                           │
             ▼                           ▼
    ┌──────────────┐          ┌──────────────┐
    │  Swift 平台   │          │  Android 平台 │
    │  实现层       │          │  实现层       │
    └──────────────┘          └──────────────┘
```

### 1.2 核心设计原则

1. **平台无关性**: 核心层不依赖任何平台特定 API
2. **最简化原则（KISS）**: 保持接口简洁，避免过度设计
3. **模块化设计**: 每个模块独立，低耦合高内聚
4. **插件热插拔式可扩展**: 所有功能通过插件实现
5. **禁止硬编码**: 所有配置通过配置文件管理
6. **线程安全**: 支持多线程并发操作

### 1.3 同级转换能力

通过统一的 Document Model，实现任意格式之间的同级转换：

```
格式A → Parser Plugin → Document Model → Serializer Plugin → 格式B
```

**优势**：
- 避免 N×N 转换器实现
- 只需实现 N 个 Parser + N 个 Serializer
- 自动获得所有格式组合的转换能力

---

## 2. 核心架构设计

### 2.1 目录结构

```
Core/
├── DocumentModel/          # 文档模型（核心数据结构）
│   ├── Document.hpp
│   ├── Node.hpp
│   ├── Element.hpp
│   ├── Text.hpp
│   ├── Style.hpp
│   ├── Attribute.hpp
│   └── Serialization.hpp
│
├── PluginSystem/          # 插件系统
│   ├── PluginRegistry.hpp
│   ├── ParserPlugin.hpp
│   ├── SerializerPlugin.hpp
│   └── TagHandlerPlugin.hpp
│
├── Parsing/               # 解析器插件
│   ├── HTMLParser/
│   │   ├── HTMLParserPlugin.hpp
│   │   └── HTMLParserPlugin.cpp
│   └── MarkdownParser/
│       ├── MarkdownParserPlugin.hpp
│       └── MarkdownParserPlugin.cpp
│
├── Serialization/         # 序列化器插件
│   ├── HTMLSerializer/
│   │   ├── HTMLSerializerPlugin.hpp
│   │   └── HTMLSerializerPlugin.cpp
│   └── MarkdownSerializer/
│       ├── MarkdownSerializerPlugin.hpp
│       └── MarkdownSerializerPlugin.cpp
│
├── Rendering/             # 渲染器插件
│   ├── TagHandlers/       # 标签处理器
│   │   ├── DefaultHandlers/  # 默认W3C标准处理器
│   │   └── CustomHandlers/   # 自定义处理器
│   └── RenderContext.hpp
│
├── Config/                # 配置系统
│   ├── ConfigManager.hpp
│   └── ConfigParser.hpp
│
└── Threading/             # 线程安全工具
    ├── ThreadSafe.hpp
    └── ThreadLocal.hpp
```

### 2.2 数据流

#### 解析流程
```
输入格式（字符串）
    ↓
Parser Plugin（插件化）
    ↓
Document Model（不可变）
```

#### 序列化流程
```
Document Model（不可变）
    ↓
Serializer Plugin（插件化）
    ↓
输出格式（字符串）
```

#### 同级转换流程
```
格式A → Parser Plugin → Document Model → Serializer Plugin → 格式B
```

---

## 3. Document Model 设计

### 3.1 核心数据结构

```cpp
namespace markup_parser::core {

// 节点基类（不可变设计，线程安全）
class Node {
public:
    virtual ~Node() = default;
    virtual NodeType getType() const = 0;
    virtual std::shared_ptr<const Node> clone() const = 0;
};

// 元素节点
class Element : public Node {
private:
    std::string tagName_;
    std::vector<Attribute> attributes_;
    std::vector<std::shared_ptr<const Node>> children_;
    
public:
    const std::string& getTagName() const { return tagName_; }
    const std::vector<Attribute>& getAttributes() const { return attributes_; }
    const std::vector<std::shared_ptr<const Node>>& getChildren() const { return children_; }
    
    // 不可变操作：创建新节点
    std::shared_ptr<Element> appendChild(std::shared_ptr<const Node> child) const;
};

// 文本节点
class Text : public Node {
private:
    std::string content_;
    
public:
    const std::string& getContent() const { return content_; }
};

// 文档根节点
class Document {
private:
    std::shared_ptr<const Element> root_;
    
public:
    const Element* getRoot() const { return root_.get(); }
    
    // 不可变操作
    std::unique_ptr<Document> appendChild(std::shared_ptr<const Node> child) const;
};

}
```

### 3.2 不可变设计（线程安全）

- 所有节点使用 `std::shared_ptr<const Node>` 实现不可变共享
- 修改操作返回新对象，原对象不变
- 支持多线程并发读取

---

## 4. 插件系统设计

### 4.1 插件接口

```cpp
namespace markup_parser::plugin {

// 解析器插件接口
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

// 序列化器插件接口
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

// 标签处理器插件接口
class TagHandlerPlugin {
public:
    virtual ~TagHandlerPlugin() = default;
    virtual std::string name() const = 0;
    virtual std::vector<std::string> supportedTags() const = 0;
    virtual int priority() const { return 0; }
    virtual void handleStartTag(...) = 0;
    virtual void handleEndTag(...) = 0;
};

}
```

### 4.2 插件注册表（线程安全）

```cpp
namespace markup_parser::plugin {

class PluginRegistry {
private:
    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, std::unique_ptr<ParserPlugin>> parsers_;
    std::unordered_map<std::string, std::unique_ptr<SerializerPlugin>> serializers_;
    std::unordered_map<std::string, std::vector<std::unique_ptr<TagHandlerPlugin>>> tagHandlers_;
    
public:
    static PluginRegistry& instance() {
        static PluginRegistry instance;
        return instance;
    }
    
    // 注册插件（写操作，需要写锁）
    void registerParser(std::unique_ptr<ParserPlugin> plugin);
    void registerSerializer(std::unique_ptr<SerializerPlugin> plugin);
    void registerTagHandler(std::unique_ptr<TagHandlerPlugin> handler);
    
    // 查找插件（读操作，共享锁）
    ParserPlugin* findParser(const std::string& format) const;
    SerializerPlugin* findSerializer(const std::string& format) const;
    std::vector<TagHandlerPlugin*> findTagHandlers(const std::string& tagName) const;
    
    // 从配置文件加载插件
    void loadConfig(const std::string& configPath);
};

}
```

---

## 5. 解析器插件设计

### 5.1 HTML 解析器插件

HTML 解析器插件基于 **libxml2 SAX 解析器**实现，提供高性能的 HTML 解析能力。

#### 5.1.1 接口设计

```cpp
namespace markup_parser::parsing {

class HTMLParserPlugin : public ParserPlugin {
public:
    std::string name() const override { return "html"; }
    std::vector<std::string> supportedFormats() const override {
        return {"html", "htm", "xhtml"};
    }
    
    std::unique_ptr<core::Document> parse(
        const std::string& html,
        const std::map<std::string, std::string>& options = {}
    ) override;
    
private:
    // SAX 回调函数（静态，用于 libxml2）
    static void onStartElement(void* context, const xmlChar* name, const xmlChar** attrs);
    static void onEndElement(void* context, const xmlChar* name);
    static void onCharacters(void* context, const xmlChar* chars, int length);
    static void onCDataBlock(void* context, const xmlChar* cdata, int length);
    static void onComment(void* context, const xmlChar* comment);
    static void onError(void* context, const char* format, ...);
    static void onWarning(void* context, const char* format, ...);
    
    // 解析上下文（用于在 SAX 回调中构建 Document Model）
    struct ParseContext {
        std::stack<std::shared_ptr<core::Element>> elementStack;
        std::shared_ptr<core::Element> tempRoot;
        std::string currentText;
        bool hasError = false;
        std::string errorMessage;
    };
    
    // 辅助方法
    std::vector<core::Attribute> parseAttributes(const xmlChar** attrs) const;
    std::shared_ptr<core::Element> handleStartTag(
        const std::string& tagName,
        const std::vector<core::Attribute>& attributes
    ) const;
    void handleEndTag(
        const std::string& tagName,
        ParseContext& context
    ) const;
};

}
```

#### 5.1.2 实现策略

1. **使用 libxml2 SAX 解析器**
   - 集成 libxml2 库（通过 CMake/Bazel）
   - 使用 `htmlSAXHandler` 结构体注册回调函数
   - 使用 `htmlCreateMemoryParserCtxt` 创建解析上下文
   - 使用 `htmlParseDocument` 执行解析

2. **SAX 回调中构建 Document Model**
   - `onStartElement`: 创建 Element 节点，推入栈
   - `onEndElement`: 从栈中弹出 Element 节点
   - `onCharacters`: 创建 Text 节点，添加到当前 Element
   - `onCDataBlock`: 处理 CDATA 区块
   - `onComment`: 处理 HTML 注释（可选）

3. **集成标签处理器插件**
   - 在 `handleStartTag` 中查找标签处理器插件
   - 使用 `PluginRegistry::findTagHandlers` 查找处理器
   - 如果找到处理器，使用处理器创建 Element

4. **配置系统集成**
   - 解析选项通过 `ConfigManager` 加载（禁止硬编码）
   - 标签映射通过配置文件管理
   - 自闭合标签列表通过配置系统管理

5. **错误处理**
   - 使用 `onError` 和 `onWarning` 回调收集错误信息
   - 解析失败时返回 `nullptr` 或空 Document

#### 5.1.3 性能优势

- **高性能**: libxml2 是高度优化的 C 库，性能通常比手写解析器快 2-4 倍
- **流式处理**: SAX 模式内存占用小，适合大文件
- **错误恢复**: 自动处理格式错误的 HTML（如未闭合标签）
- **标准兼容**: 符合 W3C HTML5 规范

#### 5.1.4 依赖管理

```cmake
# CMakeLists.txt
find_package(LibXml2 REQUIRED)
target_link_libraries(markup_parser_html_parser PUBLIC LibXml2::LibXml2)
target_include_directories(markup_parser_html_parser PUBLIC ${LIBXML2_INCLUDE_DIR})
```

```python
# BUILD (Bazel)
cc_library(
    name = "html_parser",
    deps = [
        "@libxml2//:libxml2",
        # ...
    ],
)
```

### 5.2 Markdown 解析器插件

```cpp
namespace markup_parser::parsing {

class MarkdownParserPlugin : public ParserPlugin {
public:
    std::string name() const override { return "markdown"; }
    std::vector<std::string> supportedFormats() const override {
        return {"md", "markdown"};
    }
    
    std::unique_ptr<core::Document> parse(
        const std::string& markdown,
        const std::map<std::string, std::string>& options = {}
    ) override;
};

}
```

---

## 6. 序列化器插件设计

### 6.1 HTML 序列化器插件

```cpp
namespace markup_parser::serialization {

class HTMLSerializerPlugin : public SerializerPlugin {
public:
    std::string name() const override { return "html"; }
    std::string outputFormat() const override { return "html"; }
    
    std::string serialize(
        const core::Document& document,
        const std::map<std::string, std::string>& options = {}
    ) override;
};

}
```

### 6.2 Markdown 序列化器插件

```cpp
namespace markup_parser::serialization {

class MarkdownSerializerPlugin : public SerializerPlugin {
public:
    std::string name() const override { return "markdown"; }
    std::string outputFormat() const override { return "markdown"; }
    
    std::string serialize(
        const core::Document& document,
        const std::map<std::string, std::string>& options = {}
    ) override;
};

}
```

---

## 7. 标签处理器插件设计

### 7.1 默认 W3C 标准处理器

框架提供符合 W3C 标准的默认标签处理器：

```cpp
namespace markup_parser::rendering::handlers {

// 标题处理器
class HeadingHandler : public TagHandlerPlugin {
public:
    std::string name() const override { return "heading"; }
    std::vector<std::string> supportedTags() const override {
        return {"h1", "h2", "h3", "h4", "h5", "h6"};
    }
    int priority() const override { return 100; } // 默认优先级
    void handleStartTag(...) override;
    void handleEndTag(...) override;
};

// 强调处理器
class EmphasisHandler : public TagHandlerPlugin {
public:
    std::string name() const override { return "emphasis"; }
    std::vector<std::string> supportedTags() const override {
        return {"strong", "em", "b", "i", "u", "s"};
    }
    int priority() const override { return 100; }
    void handleStartTag(...) override;
    void handleEndTag(...) override;
};

// ... 更多默认处理器

}
```

### 7.2 自定义标签处理器

支持用户自定义标签处理器，可覆盖默认行为：

```cpp
class CustomStrongHandler : public TagHandlerPlugin {
public:
    std::string name() const override { return "custom_strong"; }
    std::vector<std::string> supportedTags() const override {
        return {"strong"};
    }
    int priority() const override { return 200; } // 高优先级，覆盖默认
    
    void handleStartTag(...) override {
        // 自定义处理逻辑
    }
    void handleEndTag(...) override {
        // 自定义处理逻辑
    }
};
```

---

## 8. 线程安全设计

### 8.1 设计原则

1. **无状态设计优先**: 尽可能使用无状态设计
2. **线程局部存储**: 对于需要状态的对象，使用线程局部存储
3. **适当的同步机制**: 必须共享的状态使用读写锁
4. **不可变数据结构**: Document Model 设计为不可变

### 8.2 线程安全组件

- **插件注册表**: 使用读写锁保护
- **Document Model**: 不可变设计，多线程安全读取
- **配置管理**: 使用读写锁保护
- **渲染上下文**: 线程局部存储

详见 [ARCHITECTURE.md](./ARCHITECTURE.md#10-线程安全设计) 中的详细设计。

---

## 9. 配置系统设计

### 9.1 配置管理

```cpp
namespace markup_parser::config {

class ConfigManager {
private:
    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, ConfigValue> config_;
    
public:
    void loadConfig(const std::string& path);
    ConfigValue get(const std::string& key) const;
    void set(const std::string& key, const ConfigValue& value);
};

}
```

### 9.2 配置文件格式

所有配置通过 JSON/YAML 文件管理，禁止硬编码：

- 标签映射配置
- 样式映射配置
- 插件配置
- 标签处理器配置

---

## 10. 构建系统支持

### 10.1 CMake 支持

核心层使用 CMake 构建，支持跨平台：

```cmake
# CMakeLists.txt
cmake_minimum_required(VERSION 3.15)
project(MarkupParserCore)

set(CMAKE_CXX_STANDARD 17)

# 核心库
add_library(markup_parser_core
    Core/DocumentModel/*.cpp
    Core/PluginSystem/*.cpp
    Core/Parsing/*.cpp
    Core/Serialization/*.cpp
    Core/Rendering/*.cpp
    Core/Config/*.cpp
)

target_include_directories(markup_parser_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Core
)
```

### 10.2 Bazel 支持

同时支持 Bazel 构建：

```python
# BUILD
cc_library(
    name = "core",
    hdrs = glob(["Core/**/*.hpp"]),
    srcs = glob(["Core/**/*.cpp"]),
    includes = ["Core"],
    visibility = ["//visibility:public"],
)
```

---

## 11. 性能考虑

### 11.1 性能目标

- **小文件（< 10KB）**: < 10ms
- **中等文件（10KB - 100KB）**: < 100ms
- **大文件（100KB - 1MB）**: < 1s
- **内存占用**: 不超过输入大小的 3 倍

### 11.2 优化策略

1. **零拷贝设计**: 使用 `std::string_view` 避免字符串拷贝
2. **对象池**: 重用对象，减少内存分配
3. **延迟计算**: 按需计算，避免不必要的处理
4. **无锁设计**: 尽可能使用无锁数据结构

---

## 12. 实施计划

### 阶段一：Document Model（C++）⭐ 当前阶段
1. 实现核心数据结构（Node, Element, Text, Document）
2. 实现树操作（不可变设计）
3. 实现序列化/反序列化
4. 实现配置系统（禁止硬编码）
5. 单元测试

### 阶段二：插件系统框架（C++）
1. 设计插件接口（ParserPlugin, SerializerPlugin, TagHandlerPlugin）
2. 实现插件注册表（线程安全）
3. 实现插件加载/卸载机制
4. 实现配置文件解析（JSON/YAML）
5. 单元测试

### 阶段三：解析器插件（C++）
1. 实现 HTMLParserPlugin
2. 实现 MarkdownParserPlugin
3. 通过配置文件管理标签映射（禁止硬编码）
4. 单元测试

### 阶段四：序列化器插件（C++）
1. 实现 HTMLSerializerPlugin
2. 实现 MarkdownSerializerPlugin
3. 通过配置文件管理序列化规则（禁止硬编码）
4. 单元测试

### 阶段五：标签处理器插件（C++）
1. 实现默认 W3C 标准标签处理器
2. 实现标签处理器注册机制
3. 支持自定义标签处理器
4. 通过配置文件管理标签处理器（禁止硬编码）
5. 单元测试

### 阶段六：线程安全实现
1. 实现线程安全的插件注册表
2. 实现线程局部存储的渲染上下文
3. 实现线程安全的配置管理
4. 并发测试

### 阶段七：构建系统支持
1. 配置 CMake 构建
2. 配置 Bazel 构建
3. 跨平台测试

---

**文档版本**: 1.0.0  
**最后更新**: 2025  
**维护者**: 夜随风雨(arcangelw)

