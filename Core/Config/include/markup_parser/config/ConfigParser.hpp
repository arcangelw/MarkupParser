/**
 * @file ConfigParser.hpp
 * @brief 配置文件解析器（JSON/YAML）
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_CONFIG_CONFIG_PARSER_HPP
#define MARKUP_PARSER_CONFIG_CONFIG_PARSER_HPP

#include <string>
#include <map>

namespace markup_parser::config {

/**
 * @class ConfigParser
 * @brief 配置文件解析器
 * 
 * 解析 JSON 和 YAML 格式的配置文件。
 * 注意：这里使用简单的解析实现，实际项目中可以使用第三方库（如 nlohmann/json, yaml-cpp）。
 */
class ConfigParser {
public:
    /**
     * @brief 解析 JSON 文件
     * @param filePath JSON 文件路径
     * @param config 输出配置映射
     * @return 如果解析成功返回 true
     */
    static bool parseJSON(const std::string& filePath, std::map<std::string, std::string>& config);

    /**
     * @brief 解析 JSON 字符串
     * @param jsonString JSON 字符串
     * @param config 输出配置映射
     * @return 如果解析成功返回 true
     */
    static bool parseJSONString(const std::string& jsonString, std::map<std::string, std::string>& config);

    /**
     * @brief 解析 YAML 文件
     * @param filePath YAML 文件路径
     * @param config 输出配置映射
     * @return 如果解析成功返回 true
     */
    static bool parseYAML(const std::string& filePath, std::map<std::string, std::string>& config);

private:
    /**
     * @brief 递归解析 JSON 对象（扁平化为键值对）
     * @param jsonStr JSON 字符串
     * @param prefix 键前缀
     * @param config 输出配置映射
     */
    static void flattenJSONObject(
        const std::string& jsonStr,
        const std::string& prefix,
        std::map<std::string, std::string>& config
    );

    /**
     * @brief 递归解析 YAML 对象（扁平化为键值对）
     * @param yamlStr YAML 字符串
     * @param prefix 键前缀
     * @param config 输出配置映射
     */
    static void flattenYAMLObject(
        const std::string& yamlStr,
        const std::string& prefix,
        std::map<std::string, std::string>& config
    );
};

} // namespace markup_parser::config

#endif // MARKUP_PARSER_CONFIG_CONFIG_PARSER_HPP

