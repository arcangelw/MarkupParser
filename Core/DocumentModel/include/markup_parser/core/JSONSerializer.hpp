/**
 * @file JSONSerializer.hpp
 * @brief JSON 序列化器实现
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_CORE_JSON_SERIALIZER_HPP
#define MARKUP_PARSER_CORE_JSON_SERIALIZER_HPP

#include "markup_parser/core/Serialization.hpp"
#include <string>

namespace markup_parser::core {

/**
 * @class JSONSerializer
 * @brief JSON 序列化器
 * 
 * 将 Document 序列化为 JSON 格式。
 * 序列化规则通过配置文件管理，禁止硬编码。
 */
class JSONSerializer : public Serializer {
public:
    /**
     * @brief 构造函数
     * @param prettyPrint 是否格式化输出（默认 false）
     */
    explicit JSONSerializer(bool prettyPrint = false)
        : prettyPrint_(prettyPrint)
    {}

    /**
     * @brief 序列化文档为 JSON 字符串
     * @param document 要序列化的文档
     * @return JSON 字符串
     */
    std::string serialize(const Document& document) const override;

private:
    bool prettyPrint_; ///< 是否格式化输出

    /**
     * @brief 序列化节点（递归）
     * @param node 要序列化的节点
     * @param indent 当前缩进级别
     * @return JSON 字符串片段
     */
    std::string serializeNode(const Node* node, int indent = 0) const;

    /**
     * @brief 转义 JSON 字符串
     * @param str 要转义的字符串
     * @return 转义后的字符串
     */
    std::string escapeJsonString(const std::string& str) const;

    /**
     * @brief 生成缩进
     * @param level 缩进级别
     * @return 缩进字符串
     */
    std::string indent(int level) const;
};

/**
 * @class JSONDeserializer
 * @brief JSON 反序列化器
 * 
 * 从 JSON 格式反序列化为 Document。
 * 反序列化规则通过配置文件管理，禁止硬编码。
 */
class JSONDeserializer : public Deserializer {
public:
    /**
     * @brief 反序列化文档
     * @param data JSON 字符串数据
     * @return 反序列化后的文档
     */
    std::unique_ptr<Document> deserialize(const std::string& data) const override;

private:
    /**
     * @brief 解析 JSON 节点（递归）
     * @param jsonStr JSON 字符串
     * @param pos 当前位置（输入输出参数）
     * @return 解析后的节点
     */
    std::shared_ptr<const Node> parseNode(const std::string& jsonStr, size_t& pos) const;

    /**
     * @brief 跳过空白字符
     * @param jsonStr JSON 字符串
     * @param pos 当前位置（输入输出参数）
     */
    void skipWhitespace(const std::string& jsonStr, size_t& pos) const;

    /**
     * @brief 解析 JSON 字符串值
     * @param jsonStr JSON 字符串
     * @param pos 当前位置（输入输出参数）
     * @return 解析后的字符串
     */
    std::string parseString(const std::string& jsonStr, size_t& pos) const;
};

} // namespace markup_parser::core

#endif // MARKUP_PARSER_CORE_JSON_SERIALIZER_HPP

