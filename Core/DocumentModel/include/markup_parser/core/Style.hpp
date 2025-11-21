/**
 * @file Style.hpp
 * @brief 样式类定义
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_CORE_STYLE_HPP
#define MARKUP_PARSER_CORE_STYLE_HPP

#include <string>
#include <unordered_map>
#include <vector>

namespace markup_parser::core {

/**
 * @class Style
 * @brief CSS 样式信息（不可变，线程安全）
 * 
 * 表示元素的 CSS 样式，支持内联样式和样式表样式。
 * 样式通过键值对存储，禁止硬编码。
 */
class Style {
public:
    using PropertyMap = std::unordered_map<std::string, std::string>;

    /**
     * @brief 默认构造函数
     */
    Style() = default;

    /**
     * @brief 从属性映射创建样式
     * @param properties 样式属性映射
     */
    explicit Style(PropertyMap properties)
        : properties_(std::move(properties))
    {}

    /**
     * @brief 获取样式属性值
     * @param property 属性名（如 "color", "font-size"）
     * @return 属性值，如果不存在返回空字符串
     */
    std::string getProperty(const std::string& property) const {
        auto it = properties_.find(property);
        return (it != properties_.end()) ? it->second : std::string();
    }

    /**
     * @brief 检查是否包含指定属性
     * @param property 属性名
     * @return 如果包含返回 true
     */
    bool hasProperty(const std::string& property) const {
        return properties_.find(property) != properties_.end();
    }

    /**
     * @brief 获取所有属性
     * @return 属性映射的常量引用
     */
    const PropertyMap& getProperties() const { return properties_; }

    /**
     * @brief 创建新样式（添加属性，不可变操作）
     * @param property 属性名
     * @param value 属性值
     * @return 新的 Style 对象
     */
    Style withProperty(const std::string& property, const std::string& value) const {
        Style newStyle = *this;
        newStyle.properties_[property] = value;
        return newStyle;
    }

    /**
     * @brief 合并样式（不可变操作）
     * @param other 要合并的样式
     * @return 新的 Style 对象
     */
    Style merge(const Style& other) const {
        Style newStyle = *this;
        for (const auto& [key, value] : other.properties_) {
            newStyle.properties_[key] = value;
        }
        return newStyle;
    }

    /**
     * @brief 检查样式是否为空
     * @return 如果为空返回 true
     */
    bool isEmpty() const {
        return properties_.empty();
    }

private:
    PropertyMap properties_; ///< 样式属性映射（禁止硬编码，通过配置管理）
};

} // namespace markup_parser::core

#endif // MARKUP_PARSER_CORE_STYLE_HPP

