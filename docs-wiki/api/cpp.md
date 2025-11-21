# C++ API 参考

## 命名空间

所有 API 都在 `markup_parser` 命名空间下。

## Document Model

### Document

文档根节点。

```cpp
namespace markup_parser::core {

class Document {
public:
    const Element* getRoot() const;
    std::unique_ptr<Document> appendChild(
        std::shared_ptr<const Node> child
    ) const;
};

}
```

### Element

元素节点。

```cpp
class Element : public Node {
public:
    const std::string& getTagName() const;
    const std::vector<Attribute>& getAttributes() const;
    const std::vector<std::shared_ptr<const Node>>& getChildren() const;
};
```

## 插件系统

### ParserPlugin

解析器插件接口。

```cpp
namespace markup_parser::parsing {

class ParserPlugin {
public:
    virtual std::unique_ptr<core::Document> parse(
        const std::string& input,
        const std::map<std::string, std::string>& options = {}
    ) = 0;
};

}
```

### SerializerPlugin

序列化器插件接口。

```cpp
namespace markup_parser::serialization {

class SerializerPlugin {
public:
    virtual std::string serialize(
        const core::Document& document,
        const std::map<std::string, std::string>& options = {}
    ) = 0;
};

}
```

详细 API 文档请参考 [完整核心架构文档](../../docs/CORE_ARCHITECTURE.md)。

