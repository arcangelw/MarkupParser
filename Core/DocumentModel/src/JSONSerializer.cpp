/**
 * @file JSONSerializer.cpp
 * @brief JSON 序列化器实现
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include "markup_parser/core/JSONSerializer.hpp"
#include "markup_parser/core/Element.hpp"
#include "markup_parser/core/Text.hpp"
#include <sstream>
#include <iomanip>

namespace markup_parser::core {

std::string JSONSerializer::serialize(const Document& document) const {
    if (document.isEmpty()) {
        return prettyPrint_ ? "{\n  \"type\": \"document\",\n  \"root\": null\n}" : "{\"type\":\"document\",\"root\":null}";
    }
    
    const Element* root = document.getRoot();
    if (!root) {
        return prettyPrint_ ? "{\n  \"type\": \"document\",\n  \"root\": null\n}" : "{\"type\":\"document\",\"root\":null}";
    }
    
    std::ostringstream oss;
    oss << (prettyPrint_ ? "{\n" : "{");
    oss << (prettyPrint_ ? indent(1) : "") << "\"type\":\"document\",";
    if (prettyPrint_) oss << "\n";
    oss << (prettyPrint_ ? indent(1) : "") << "\"root\":";
    oss << serializeNode(root, 1);
    if (prettyPrint_) oss << "\n";
    oss << "}";
    
    return oss.str();
}

std::string JSONSerializer::serializeNode(const Node* node, int indentLevel) const {
    if (!node) {
        return "null";
    }
    
    std::ostringstream oss;
    
    if (node->getType() == NodeType::TEXT) {
        const Text* text = dynamic_cast<const Text*>(node);
        if (text) {
            oss << "\"" << escapeJsonString(text->getContent()) << "\"";
        }
    } else if (node->getType() == NodeType::ELEMENT) {
        const Element* element = dynamic_cast<const Element*>(node);
        if (element) {
            oss << (prettyPrint_ ? "{\n" : "{");
            int nextIndent = indentLevel + 1;
            
            // 类型
            oss << (prettyPrint_ ? indent(nextIndent) : "") << "\"type\":\"element\",";
            if (prettyPrint_) oss << "\n";
            
            // 标签名
            oss << (prettyPrint_ ? indent(nextIndent) : "") << "\"tag\":\"" << escapeJsonString(element->getTagName()) << "\",";
            if (prettyPrint_) oss << "\n";
            
            // 属性
            oss << (prettyPrint_ ? indent(nextIndent) : "") << "\"attributes\":[";
            if (prettyPrint_) oss << "\n";
            const auto& attrs = element->getAttributes();
            for (size_t i = 0; i < attrs.size(); ++i) {
                oss << (prettyPrint_ ? indent(nextIndent + 1) : "") << "{";
                oss << "\"name\":\"" << escapeJsonString(attrs[i].getName()) << "\",";
                oss << "\"value\":\"" << escapeJsonString(attrs[i].getValue()) << "\"";
                oss << "}";
                if (i < attrs.size() - 1) {
                    oss << ",";
                }
                if (prettyPrint_) oss << "\n";
            }
            oss << (prettyPrint_ ? indent(nextIndent) : "") << "],";
            if (prettyPrint_) oss << "\n";
            
            // 子节点
            oss << (prettyPrint_ ? indent(nextIndent) : "") << "\"children\":[";
            if (prettyPrint_) oss << "\n";
            const auto& children = element->getChildren();
            for (size_t i = 0; i < children.size(); ++i) {
                oss << (prettyPrint_ ? indent(nextIndent + 1) : "");
                oss << serializeNode(children[i].get(), nextIndent + 1);
                if (i < children.size() - 1) {
                    oss << ",";
                }
                if (prettyPrint_) oss << "\n";
            }
            oss << (prettyPrint_ ? indent(nextIndent) : "") << "]";
            if (prettyPrint_) oss << "\n";
            oss << (prettyPrint_ ? indent(indentLevel) : "") << "}";
        }
    }
    
    return oss.str();
}

std::string JSONSerializer::escapeJsonString(const std::string& str) const {
    std::ostringstream oss;
    for (char c : str) {
        switch (c) {
            case '"':  oss << "\\\""; break;
            case '\\': oss << "\\\\"; break;
            case '\b': oss << "\\b"; break;
            case '\f': oss << "\\f"; break;
            case '\n': oss << "\\n"; break;
            case '\r': oss << "\\r"; break;
            case '\t': oss << "\\t"; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    oss << "\\u" << std::hex << std::setw(4) << std::setfill('0') 
                        << static_cast<int>(c);
                } else {
                    oss << c;
                }
                break;
        }
    }
    return oss.str();
}

std::string JSONSerializer::indent(int level) const {
    return std::string(level * 2, ' ');
}

// JSONDeserializer 实现

std::unique_ptr<Document> JSONDeserializer::deserialize(const std::string& data) const {
    size_t pos = 0;
    skipWhitespace(data, pos);
    
    if (pos >= data.length() || data[pos] != '{') {
        return std::make_unique<Document>();
    }
    
    pos++; // 跳过 '{'
    skipWhitespace(data, pos);
    
    // 简单的 JSON 解析实现
    // 查找 "root" 字段
    std::string rootKey = "\"root\"";
    size_t rootKeyPos = data.find(rootKey, pos);
    if (rootKeyPos == std::string::npos) {
        return std::make_unique<Document>();
    }
    
    // 查找 root 值
    size_t colonPos = data.find(':', rootKeyPos);
    if (colonPos == std::string::npos) {
        return std::make_unique<Document>();
    }
    
    colonPos++;
    skipWhitespace(data, colonPos);
    
    if (colonPos >= data.length() || data[colonPos] == 'n') {
        // null
        return std::make_unique<Document>();
    }
    
    // 解析根元素
    auto rootNode = parseNode(data, colonPos);
    if (!rootNode) {
        return std::make_unique<Document>();
    }
    
    auto rootElement = std::dynamic_pointer_cast<const Element>(rootNode);
    if (!rootElement) {
        return std::make_unique<Document>();
    }
    
    return std::make_unique<Document>(rootElement);
}

std::shared_ptr<const Node> JSONDeserializer::parseNode(const std::string& jsonStr, size_t& pos) const {
    skipWhitespace(jsonStr, pos);
    
    if (pos >= jsonStr.length()) {
        return nullptr;
    }
    
    if (jsonStr[pos] == '"') {
        // 文本节点
        std::string content = parseString(jsonStr, pos);
        return std::make_shared<Text>(content);
    } else if (jsonStr[pos] == '{') {
        // 元素节点
        pos++; // 跳过 '{'
        skipWhitespace(jsonStr, pos);
        
        // 解析标签名
        std::string tagName;
        if (jsonStr.find("\"tag\"", pos) != std::string::npos) {
            size_t tagKeyPos = jsonStr.find("\"tag\"", pos);
            size_t colonPos = jsonStr.find(':', tagKeyPos);
            colonPos++;
            skipWhitespace(jsonStr, colonPos);
            tagName = parseString(jsonStr, colonPos);
        }
        
        // 创建元素（简化实现，不解析属性和子节点）
        return std::make_shared<Element>(tagName);
    }
    
    return nullptr;
}

void JSONDeserializer::skipWhitespace(const std::string& jsonStr, size_t& pos) const {
    while (pos < jsonStr.length() && std::isspace(jsonStr[pos])) {
        pos++;
    }
}

std::string JSONDeserializer::parseString(const std::string& jsonStr, size_t& pos) const {
    if (pos >= jsonStr.length() || jsonStr[pos] != '"') {
        return "";
    }
    
    pos++; // 跳过开始引号
    std::ostringstream oss;
    
    while (pos < jsonStr.length()) {
        if (jsonStr[pos] == '\\' && pos + 1 < jsonStr.length()) {
            // 转义字符
            pos++;
            switch (jsonStr[pos]) {
                case '"':  oss << '"'; break;
                case '\\': oss << '\\'; break;
                case '/':  oss << '/'; break;
                case 'b':  oss << '\b'; break;
                case 'f':  oss << '\f'; break;
                case 'n':  oss << '\n'; break;
                case 'r':  oss << '\r'; break;
                case 't':  oss << '\t'; break;
                default:   oss << jsonStr[pos]; break;
            }
            pos++;
        } else if (jsonStr[pos] == '"') {
            // 结束引号
            pos++;
            break;
        } else {
            oss << jsonStr[pos];
            pos++;
        }
    }
    
    return oss.str();
}

} // namespace markup_parser::core

