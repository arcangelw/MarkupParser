/**
 * @file Element.hpp
 * @brief 元素节点定义
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_CORE_ELEMENT_HPP
#define MARKUP_PARSER_CORE_ELEMENT_HPP

#include "markup_parser/core/Node.hpp"
#include "markup_parser/core/Attribute.hpp"
#include "markup_parser/core/Style.hpp"
#include <string>
#include <vector>
#include <memory>

namespace markup_parser::core {

/**
 * @class Element
 * @brief 元素节点（不可变，线程安全）
 * 
 * 表示 HTML/XML 元素，如 <div>, <p>, <span> 等。
 * 采用不可变设计，所有修改操作返回新对象。
 */
class Element : public Node {
public:
    /**
     * @brief 构造函数
     * @param tagName 标签名（禁止硬编码，通过配置管理）
     * @param attributes 属性列表
     * @param children 子节点列表
     * @param style 样式信息
     */
    Element(
        std::string tagName,
        std::vector<Attribute> attributes = {},
        std::vector<std::shared_ptr<const Node>> children = {},
        Style style = Style()
    )
        : tagName_(std::move(tagName))
        , attributes_(std::move(attributes))
        , children_(std::move(children))
        , style_(std::move(style))
    {}

    /**
     * @brief 获取节点类型
     * @return NodeType::ELEMENT
     */
    NodeType getType() const override {
        return NodeType::ELEMENT;
    }

    /**
     * @brief 获取标签名
     * @return 标签名的常量引用
     */
    const std::string& getTagName() const {
        return tagName_;
    }

    /**
     * @brief 获取属性列表
     * @return 属性列表的常量引用
     */
    const std::vector<Attribute>& getAttributes() const {
        return attributes_;
    }

    /**
     * @brief 获取指定属性的值
     * @param name 属性名
     * @return 属性值，如果不存在返回空字符串
     */
    std::string getAttribute(const std::string& name) const {
        for (const auto& attr : attributes_) {
            if (attr.getName() == name) {
                return attr.getValue();
            }
        }
        return std::string();
    }

    /**
     * @brief 检查是否包含指定属性
     * @param name 属性名
     * @return 如果包含返回 true
     */
    bool hasAttribute(const std::string& name) const {
        for (const auto& attr : attributes_) {
            if (attr.getName() == name) {
                return true;
            }
        }
        return false;
    }

    /**
     * @brief 获取子节点列表
     * @return 子节点列表的常量引用
     */
    const std::vector<std::shared_ptr<const Node>>& getChildren() const {
        return children_;
    }

    /**
     * @brief 获取样式信息
     * @return 样式信息的常量引用
     */
    const Style& getStyle() const {
        return style_;
    }

    /**
     * @brief 克隆节点
     * @return 新 Element 节点的共享指针
     */
    std::shared_ptr<const Node> clone() const override {
        return std::make_shared<Element>(tagName_, attributes_, children_, style_);
    }

    /**
     * @brief 添加子节点（不可变操作）
     * @param child 要添加的子节点
     * @return 新的 Element 对象
     */
    std::shared_ptr<Element> appendChild(std::shared_ptr<const Node> child) const {
        auto newChildren = children_;
        newChildren.push_back(std::move(child));
        return std::make_shared<Element>(tagName_, attributes_, newChildren, style_);
    }

    /**
     * @brief 添加属性（不可变操作）
     * @param attribute 要添加的属性
     * @return 新的 Element 对象
     */
    std::shared_ptr<Element> addAttribute(const Attribute& attribute) const {
        auto newAttributes = attributes_;
        newAttributes.push_back(attribute);
        return std::make_shared<Element>(tagName_, newAttributes, children_, style_);
    }

    /**
     * @brief 设置样式（不可变操作）
     * @param style 新样式
     * @return 新的 Element 对象
     */
    std::shared_ptr<Element> withStyle(const Style& style) const {
        return std::make_shared<Element>(tagName_, attributes_, children_, style);
    }

private:
    std::string tagName_;                                    ///< 标签名（禁止硬编码）
    std::vector<Attribute> attributes_;                      ///< 属性列表
    std::vector<std::shared_ptr<const Node>> children_;     ///< 子节点列表（不可变共享）
    Style style_;                                           ///< 样式信息
};

} // namespace markup_parser::core

#endif // MARKUP_PARSER_CORE_ELEMENT_HPP

