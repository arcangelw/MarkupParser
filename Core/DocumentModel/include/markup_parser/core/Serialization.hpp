/**
 * @file Serialization.hpp
 * @brief 序列化/反序列化支持
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_CORE_SERIALIZATION_HPP
#define MARKUP_PARSER_CORE_SERIALIZATION_HPP

#include "markup_parser/core/Document.hpp"
#include <string>
#include <memory>
#include <ostream>
#include <istream>

namespace markup_parser::core {

/**
 * @class Serializer
 * @brief 文档序列化器
 * 
 * 将 Document 序列化为字符串格式（如 JSON、XML 等）。
 * 序列化规则通过配置文件管理，禁止硬编码。
 */
class Serializer {
public:
    virtual ~Serializer() = default;

    /**
     * @brief 序列化文档
     * @param document 要序列化的文档
     * @return 序列化后的字符串
     */
    virtual std::string serialize(const Document& document) const = 0;

    /**
     * @brief 序列化文档到输出流
     * @param document 要序列化的文档
     * @param os 输出流
     */
    virtual void serialize(const Document& document, std::ostream& os) const {
        os << serialize(document);
    }
};

/**
 * @class Deserializer
 * @brief 文档反序列化器
 * 
 * 从字符串格式（如 JSON、XML 等）反序列化为 Document。
 * 反序列化规则通过配置文件管理，禁止硬编码。
 */
class Deserializer {
public:
    virtual ~Deserializer() = default;

    /**
     * @brief 反序列化文档
     * @param data 序列化的字符串数据
     * @return 反序列化后的文档
     */
    virtual std::unique_ptr<Document> deserialize(const std::string& data) const = 0;

    /**
     * @brief 从输入流反序列化文档
     * @param is 输入流
     * @return 反序列化后的文档
     */
    virtual std::unique_ptr<Document> deserialize(std::istream& is) const {
        std::string data((std::istreambuf_iterator<char>(is)),
                         std::istreambuf_iterator<char>());
        return deserialize(data);
    }
};

} // namespace markup_parser::core

#endif // MARKUP_PARSER_CORE_SERIALIZATION_HPP

