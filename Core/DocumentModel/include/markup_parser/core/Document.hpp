/**
 * @file Document.hpp
 * @brief 文档根节点定义
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_CORE_DOCUMENT_HPP
#define MARKUP_PARSER_CORE_DOCUMENT_HPP

#include "markup_parser/core/Element.hpp"
#include <memory>
#include <vector>

namespace markup_parser::core {

/**
 * @class Document
 * @brief 文档根节点（不可变，线程安全）
 * 
 * 表示整个文档的根节点，包含文档的根元素。
 * 采用不可变设计，所有修改操作返回新对象。
 */
class Document {
public:
    /**
     * @brief 默认构造函数（创建空文档）
     */
    Document() = default;

    /**
     * @brief 构造函数
     * @param root 根元素
     */
    explicit Document(std::shared_ptr<const Element> root)
        : root_(std::move(root))
    {}

    /**
     * @brief 获取根元素
     * @return 根元素的指针，如果文档为空返回 nullptr
     */
    const Element* getRoot() const {
        return root_.get();
    }

    /**
     * @brief 检查文档是否为空
     * @return 如果为空返回 true
     */
    bool isEmpty() const {
        return root_ == nullptr;
    }

    /**
     * @brief 添加子节点到根元素（不可变操作）
     * @param child 要添加的子节点
     * @return 新的 Document 对象
     */
    std::unique_ptr<Document> appendChild(std::shared_ptr<const Node> child) const {
        if (!root_) {
            // 如果根元素不存在，创建一个新的 div 元素作为根
            // 注意：这里应该通过配置系统获取默认根元素标签，禁止硬编码
            auto newRoot = std::make_shared<Element>("div");
            newRoot = newRoot->appendChild(std::move(child));
            return std::make_unique<Document>(newRoot);
        } else {
            auto newRoot = root_->appendChild(std::move(child));
            return std::make_unique<Document>(newRoot);
        }
    }

    /**
     * @brief 设置根元素（不可变操作）
     * @param root 新的根元素
     * @return 新的 Document 对象
     */
    std::unique_ptr<Document> withRoot(std::shared_ptr<const Element> root) const {
        return std::make_unique<Document>(std::move(root));
    }

    /**
     * @brief 克隆文档
     * @return 新的 Document 对象
     */
    std::unique_ptr<Document> clone() const {
        if (!root_) {
            return std::make_unique<Document>();
        }
        // 克隆根元素（Element 的 clone 方法会递归克隆所有子节点）
        auto clonedRoot = std::dynamic_pointer_cast<const Element>(root_->clone());
        return std::make_unique<Document>(clonedRoot);
    }

private:
    std::shared_ptr<const Element> root_; ///< 根元素（不可变共享）
};

} // namespace markup_parser::core

#endif // MARKUP_PARSER_CORE_DOCUMENT_HPP

