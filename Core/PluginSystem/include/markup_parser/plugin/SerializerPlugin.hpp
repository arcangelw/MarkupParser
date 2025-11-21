/**
 * @file SerializerPlugin.hpp
 * @brief 序列化器插件接口定义
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_PLUGIN_SERIALIZER_PLUGIN_HPP
#define MARKUP_PARSER_PLUGIN_SERIALIZER_PLUGIN_HPP

#include "markup_parser/core/Document.hpp"
#include <string>
#include <map>

namespace markup_parser::plugin {

/**
 * @class SerializerPlugin
 * @brief 序列化器插件接口
 * 
 * 所有序列化器插件必须实现此接口。
 * 序列化器负责将 Document Model 转换为目标格式（如 HTML、Markdown）。
 */
class SerializerPlugin {
public:
    virtual ~SerializerPlugin() = default;

    /**
     * @brief 获取插件名称
     * @return 插件名称
     */
    virtual std::string name() const = 0;

    /**
     * @brief 获取输出格式
     * @return 输出格式名称（如 "html", "markdown"）
     */
    virtual std::string outputFormat() const = 0;

    /**
     * @brief 序列化 Document 为目标格式
     * @param document 要序列化的文档
     * @param options 序列化选项（通过配置系统管理，禁止硬编码）
     * @return 序列化后的字符串
     */
    virtual std::string serialize(
        const core::Document& document,
        const std::map<std::string, std::string>& options = {}
    ) = 0;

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

#endif // MARKUP_PARSER_PLUGIN_SERIALIZER_PLUGIN_HPP

