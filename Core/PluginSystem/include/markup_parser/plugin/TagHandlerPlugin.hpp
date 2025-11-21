/**
 * @file TagHandlerPlugin.hpp
 * @brief 标签处理器插件接口定义
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_PLUGIN_TAG_HANDLER_PLUGIN_HPP
#define MARKUP_PARSER_PLUGIN_TAG_HANDLER_PLUGIN_HPP

#include "markup_parser/core/Element.hpp"
#include <string>
#include <vector>
#include <memory>

namespace markup_parser::plugin {

/**
 * @class TagHandlerPlugin
 * @brief 标签处理器插件接口
 * 
 * 标签处理器负责处理特定标签的解析和渲染逻辑。
 * 框架提供默认的 W3C 标准处理器，用户可以实现自定义处理器。
 * 标签映射关系通过配置文件管理，禁止硬编码。
 */
class TagHandlerPlugin {
public:
    virtual ~TagHandlerPlugin() = default;

    /**
     * @brief 获取插件名称
     * @return 插件名称
     */
    virtual std::string name() const = 0;

    /**
     * @brief 获取支持的标签列表
     * @return 支持的标签列表（如 ["div", "span", "p"]）
     */
    virtual std::vector<std::string> supportedTags() const = 0;

    /**
     * @brief 获取处理器优先级
     * @return 优先级值，数值越大优先级越高（默认 0）
     * 
     * 当多个处理器支持同一个标签时，使用优先级最高的处理器。
     */
    virtual int priority() const {
        return 0;
    }

    /**
     * @brief 处理开始标签
     * @param tagName 标签名
     * @param attributes 属性列表
     * @return 处理后的元素节点，如果返回 nullptr 则使用默认处理
     */
    virtual std::shared_ptr<core::Element> handleStartTag(
        const std::string& tagName,
        const std::vector<core::Attribute>& attributes
    ) {
        // 默认实现：创建标准元素
        return std::make_shared<core::Element>(tagName, attributes);
    }

    /**
     * @brief 处理结束标签
     * @param tagName 标签名
     * @param element 当前元素节点
     */
    virtual void handleEndTag(
        const std::string& tagName,
        std::shared_ptr<core::Element> element
    ) {
        // 默认实现：不做任何处理
        (void)tagName;
        (void)element;
    }

    /**
     * @brief 获取插件版本
     * @return 版本字符串
     */
    virtual std::string version() const {
        return "1.0.0";
    }

    /**
     * @brief 获取插件描述
     * @return 描述字符串
     */
    virtual std::string description() const {
        return "";
    }
};

} // namespace markup_parser::plugin

#endif // MARKUP_PARSER_PLUGIN_TAG_HANDLER_PLUGIN_HPP

