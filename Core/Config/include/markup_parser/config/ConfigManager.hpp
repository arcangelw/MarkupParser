/**
 * @file ConfigManager.hpp
 * @brief 配置管理器（线程安全）
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_CONFIG_CONFIG_MANAGER_HPP
#define MARKUP_PARSER_CONFIG_CONFIG_MANAGER_HPP

#include <string>
#include <map>
#include <vector>
#include <memory>
#include <shared_mutex>

namespace markup_parser::config {

/**
 * @class ConfigManager
 * @brief 配置管理器（线程安全，禁止硬编码）
 * 
 * 管理所有配置信息，包括：
 * - 标签映射关系（禁止硬编码）
 * - 样式映射关系（禁止硬编码）
 * - 插件配置（禁止硬编码）
 * - 序列化规则（禁止硬编码）
 * 
 * 所有配置通过 JSON/YAML 文件加载，严格禁止硬编码。
 */
class ConfigManager {
public:
    /**
     * @brief 获取单例实例
     * @return 配置管理器实例的引用
     */
    static ConfigManager& instance() {
        static ConfigManager instance;
        return instance;
    }

    // 禁止拷贝和移动
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;
    ConfigManager(ConfigManager&&) = delete;
    ConfigManager& operator=(ConfigManager&&) = delete;

    /**
     * @brief 从 JSON 文件加载配置（写操作，需要写锁）
     * @param filePath JSON 配置文件路径
     * @return 如果加载成功返回 true
     */
    bool loadFromJSON(const std::string& filePath);

    /**
     * @brief 从 YAML 文件加载配置（写操作，需要写锁）
     * @param filePath YAML 配置文件路径
     * @return 如果加载成功返回 true
     */
    bool loadFromYAML(const std::string& filePath);

    /**
     * @brief 从 JSON 字符串加载配置（写操作，需要写锁）
     * @param jsonString JSON 字符串
     * @return 如果加载成功返回 true
     */
    bool loadFromJSONString(const std::string& jsonString);

    /**
     * @brief 获取配置值（读操作，共享锁）
     * @param key 配置键（支持点号分隔的路径，如 "parser.html.tags.div"）
     * @param defaultValue 默认值（如果键不存在）
     * @return 配置值
     */
    std::string getString(const std::string& key, const std::string& defaultValue = "") const;

    /**
     * @brief 获取整数配置值
     * @param key 配置键
     * @param defaultValue 默认值
     * @return 配置值
     */
    int getInt(const std::string& key, int defaultValue = 0) const;

    /**
     * @brief 获取布尔配置值
     * @param key 配置键
     * @param defaultValue 默认值
     * @return 配置值
     */
    bool getBool(const std::string& key, bool defaultValue = false) const;

    /**
     * @brief 获取字符串数组配置值
     * @param key 配置键
     * @return 配置值数组
     */
    std::vector<std::string> getStringArray(const std::string& key) const;

    /**
     * @brief 获取配置对象（嵌套配置）
     * @param key 配置键
     * @return 配置对象的映射
     */
    std::map<std::string, std::string> getObject(const std::string& key) const;

    /**
     * @brief 检查配置键是否存在（读操作，共享锁）
     * @param key 配置键
     * @return 如果存在返回 true
     */
    bool hasKey(const std::string& key) const;

    /**
     * @brief 设置配置值（写操作，需要写锁）
     * @param key 配置键
     * @param value 配置值
     */
    void setString(const std::string& key, const std::string& value);

    /**
     * @brief 清空所有配置（写操作，需要写锁）
     */
    void clear();

    /**
     * @brief 获取所有配置键（读操作，共享锁）
     * @return 配置键列表
     */
    std::vector<std::string> getAllKeys() const;

private:
    ConfigManager() = default;
    ~ConfigManager() = default;

    // 读写锁（C++17 shared_mutex）
    mutable std::shared_mutex mutex_;

    // 配置存储：键 -> 值（所有值都存储为字符串，按需转换）
    std::map<std::string, std::string> config_;

    /**
     * @brief 解析点号分隔的键路径
     * @param key 配置键（如 "parser.html.tags.div"）
     * @return 键路径数组
     */
    std::vector<std::string> parseKeyPath(const std::string& key) const;
};

} // namespace markup_parser::config

#endif // MARKUP_PARSER_CONFIG_CONFIG_MANAGER_HPP

