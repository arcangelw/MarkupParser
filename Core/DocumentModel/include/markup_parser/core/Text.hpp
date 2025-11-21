/**
 * @file Text.hpp
 * @brief 文本节点定义
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_CORE_TEXT_HPP
#define MARKUP_PARSER_CORE_TEXT_HPP

#include "markup_parser/core/Node.hpp"
#include <string>
#include <memory>

namespace markup_parser::core {

/**
 * @class Text
 * @brief 文本节点（不可变，线程安全）
 * 
 * 表示文档中的纯文本内容，如 "Hello, World!"。
 */
class Text : public Node {
public:
    /**
     * @brief 构造函数
     * @param content 文本内容
     */
    explicit Text(std::string content)
        : content_(std::move(content))
    {}

    /**
     * @brief 获取节点类型
     * @return NodeType::TEXT
     */
    NodeType getType() const override {
        return NodeType::TEXT;
    }

    /**
     * @brief 获取文本内容
     * @return 文本内容的常量引用
     */
    const std::string& getContent() const {
        return content_;
    }

    /**
     * @brief 克隆节点
     * @return 新 Text 节点的共享指针
     */
    std::shared_ptr<const Node> clone() const override {
        return std::make_shared<Text>(content_);
    }

    /**
     * @brief 创建新文本节点（修改内容，不可变操作）
     * @param newContent 新内容
     * @return 新的 Text 对象
     */
    std::shared_ptr<Text> withContent(const std::string& newContent) const {
        return std::make_shared<Text>(newContent);
    }

private:
    std::string content_; ///< 文本内容
};

} // namespace markup_parser::core

#endif // MARKUP_PARSER_CORE_TEXT_HPP

