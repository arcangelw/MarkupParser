/**
 * @file Node.hpp
 * @brief 节点基类定义
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_CORE_NODE_HPP
#define MARKUP_PARSER_CORE_NODE_HPP

#include <memory>
#include <string>

namespace markup_parser::core {

/**
 * @enum NodeType
 * @brief 节点类型枚举
 */
enum class NodeType {
    ELEMENT,  ///< 元素节点
    TEXT,     ///< 文本节点
    DOCUMENT  ///< 文档节点
};

/**
 * @class Node
 * @brief 节点基类（不可变设计，线程安全）
 * 
 * 所有文档节点都继承自此类。采用不可变设计，确保线程安全。
 * 修改操作返回新对象，原对象保持不变。
 */
class Node {
public:
    virtual ~Node() = default;

    /**
     * @brief 获取节点类型
     * @return 节点类型
     */
    virtual NodeType getType() const = 0;

    /**
     * @brief 克隆节点（深拷贝）
     * @return 新节点的共享指针
     */
    virtual std::shared_ptr<const Node> clone() const = 0;

protected:
    Node() = default;
    Node(const Node&) = default;
    Node& operator=(const Node&) = default;
    Node(Node&&) = default;
    Node& operator=(Node&&) = default;
};

} // namespace markup_parser::core

#endif // MARKUP_PARSER_CORE_NODE_HPP

