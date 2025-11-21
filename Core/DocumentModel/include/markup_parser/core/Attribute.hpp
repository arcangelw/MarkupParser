/**
 * @file Attribute.hpp
 * @brief 属性类定义
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_CORE_ATTRIBUTE_HPP
#define MARKUP_PARSER_CORE_ATTRIBUTE_HPP

#include <string>
#include <utility>

namespace markup_parser::core {

/**
 * @class Attribute
 * @brief 元素属性（不可变，线程安全）
 * 
 * 表示 HTML/XML 元素的属性，如 id="main", class="container" 等。
 */
class Attribute {
public:
    /**
     * @brief 构造函数
     * @param name 属性名
     * @param value 属性值
     */
    Attribute(std::string name, std::string value)
        : name_(std::move(name))
        , value_(std::move(value))
    {}

    /**
     * @brief 获取属性名
     * @return 属性名
     */
    const std::string& getName() const { return name_; }

    /**
     * @brief 获取属性值
     * @return 属性值
     */
    const std::string& getValue() const { return value_; }

    /**
     * @brief 比较运算符
     */
    bool operator==(const Attribute& other) const {
        return name_ == other.name_ && value_ == other.value_;
    }

    bool operator!=(const Attribute& other) const {
        return !(*this == other);
    }

private:
    std::string name_;   ///< 属性名
    std::string value_; ///< 属性值
};

} // namespace markup_parser::core

#endif // MARKUP_PARSER_CORE_ATTRIBUTE_HPP

