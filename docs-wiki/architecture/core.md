# 核心架构设计

本文档描述 MarkupParser 的 C++ 核心层设计。

## 概述

核心层采用纯 C++ 实现，不依赖任何平台特定 API，可移植到任何支持 C++ 的平台。

## 目录结构

```
Core/
├── DocumentModel/          # 文档模型
├── PluginSystem/          # 插件系统
├── Parsing/               # 解析器插件
├── Serialization/         # 序列化器插件
├── Rendering/             # 渲染器插件
├── Config/                # 配置系统
└── Threading/             # 线程安全工具
```

## Document Model

### 核心数据结构

```cpp
namespace markup_parser::core {

// 节点基类（不可变设计）
class Node {
public:
    virtual ~Node() = default;
    virtual NodeType getType() const = 0;
};

// 元素节点
class Element : public Node {
private:
    std::string tagName_;
    std::vector<Attribute> attributes_;
    std::vector<std::shared_ptr<const Node>> children_;
};

// 文档根节点
class Document {
private:
    std::shared_ptr<const Element> root_;
};

}
```

### 不可变设计

- 所有节点使用 `std::shared_ptr<const Node>` 实现不可变共享
- 修改操作返回新对象，原对象不变
- 支持多线程并发读取

## 插件系统

### 插件接口

```cpp
// 解析器插件
class ParserPlugin {
public:
    virtual std::unique_ptr<Document> parse(
        const std::string& input
    ) = 0;
};

// 序列化器插件
class SerializerPlugin {
public:
    virtual std::string serialize(
        const Document& document
    ) = 0;
};
```

## 线程安全

- **插件注册表**: 使用读写锁保护
- **Document Model**: 不可变设计，多线程安全读取
- **配置管理**: 使用读写锁保护

详细设计请参考 [完整架构文档](../../docs/CORE_ARCHITECTURE.md)。

