/**
 * @file ParserPlugin.hpp
 * @brief 解析器插件接口定义
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_PLUGIN_PARSER_PLUGIN_HPP
#define MARKUP_PARSER_PLUGIN_PARSER_PLUGIN_HPP

#include "markup_parser/core/Document.hpp"
#include <string>
#include <vector>
#include <memory>
#include <map>

namespace markup_parser::plugin {

/**
 * @class ParserPlugin
 * @brief 解析器插件接口
 * 
 * 所有解析器插件必须实现此接口。
 * 解析器负责将输入格式（如 HTML、Markdown）转换为 Document Model。
 */
class ParserPlugin {
public:
    virtual ~ParserPlugin() = default;

    /**
     * @brief 获取插件名称
     * @return 插件名称
     */
    virtual std::string name() const = 0;

    /**
     * @brief 获取支持的输入格式列表
     * @return 支持的格式列表（如 ["html", "xhtml"]）
     */
    virtual std::vector<std::string> supportedFormats() const = 0;

    /**
     * @brief 解析输入内容为 Document Model
     * @param input 输入内容
     * @param options 解析选项（通过配置系统管理，禁止硬编码）
     * @return 解析后的 Document，如果解析失败返回 nullptr
     */
    virtual std::unique_ptr<core::Document> parse(
        const std::string& input,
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

#endif // MARKUP_PARSER_PLUGIN_PARSER_PLUGIN_HPP

