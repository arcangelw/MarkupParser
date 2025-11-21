/**
 * @file PluginRegistry.hpp
 * @brief 插件注册表定义（线程安全）
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_PLUGIN_PLUGIN_REGISTRY_HPP
#define MARKUP_PARSER_PLUGIN_PLUGIN_REGISTRY_HPP

#include "markup_parser/plugin/ParserPlugin.hpp"
#include "markup_parser/plugin/SerializerPlugin.hpp"
#include "markup_parser/plugin/TagHandlerPlugin.hpp"
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <shared_mutex>

namespace markup_parser::plugin {

/**
 * @class PluginRegistry
 * @brief 插件注册表（线程安全，使用读写锁）
 * 
 * 管理所有已注册的插件（解析器、序列化器、标签处理器）。
 * 使用读写锁实现线程安全：
 * - 读操作（查找插件）：使用共享锁，支持并发读取
 * - 写操作（注册/卸载插件）：使用独占锁，互斥写入
 */
class PluginRegistry {
public:
    /**
     * @brief 获取单例实例
     * @return 插件注册表实例的引用
     */
    static PluginRegistry& instance() {
        static PluginRegistry instance;
        return instance;
    }

    // 禁止拷贝和移动
    PluginRegistry(const PluginRegistry&) = delete;
    PluginRegistry& operator=(const PluginRegistry&) = delete;
    PluginRegistry(PluginRegistry&&) = delete;
    PluginRegistry& operator=(PluginRegistry&&) = delete;

    // ========== 解析器插件管理 ==========

    /**
     * @brief 注册解析器插件（写操作，需要写锁）
     * @param plugin 插件指针（所有权转移）
     */
    void registerParser(std::unique_ptr<ParserPlugin> plugin);

    /**
     * @brief 查找解析器插件（读操作，共享锁）
     * @param format 格式名称（如 "html", "markdown"）
     * @return 插件指针，如果未找到返回 nullptr
     */
    ParserPlugin* findParser(const std::string& format) const;

    /**
     * @brief 获取所有已注册的解析器格式
     * @return 格式列表
     */
    std::vector<std::string> getRegisteredParserFormats() const;

    /**
     * @brief 卸载解析器插件（写操作，需要写锁）
     * @param format 格式名称
     * @return 如果成功卸载返回 true
     */
    bool unregisterParser(const std::string& format);

    // ========== 序列化器插件管理 ==========

    /**
     * @brief 注册序列化器插件（写操作，需要写锁）
     * @param plugin 插件指针（所有权转移）
     */
    void registerSerializer(std::unique_ptr<SerializerPlugin> plugin);

    /**
     * @brief 查找序列化器插件（读操作，共享锁）
     * @param format 格式名称（如 "html", "markdown"）
     * @return 插件指针，如果未找到返回 nullptr
     */
    SerializerPlugin* findSerializer(const std::string& format) const;

    /**
     * @brief 获取所有已注册的序列化器格式
     * @return 格式列表
     */
    std::vector<std::string> getRegisteredSerializerFormats() const;

    /**
     * @brief 卸载序列化器插件（写操作，需要写锁）
     * @param format 格式名称
     * @return 如果成功卸载返回 true
     */
    bool unregisterSerializer(const std::string& format);

    // ========== 标签处理器插件管理 ==========

    /**
     * @brief 注册标签处理器插件（写操作，需要写锁）
     * @param handler 处理器指针（所有权转移）
     */
    void registerTagHandler(std::unique_ptr<TagHandlerPlugin> handler);

    /**
     * @brief 查找标签处理器插件（读操作，共享锁）
     * @param tagName 标签名（如 "div", "p"）
     * @return 处理器列表（按优先级排序）
     */
    std::vector<TagHandlerPlugin*> findTagHandlers(const std::string& tagName) const;

    /**
     * @brief 获取所有已注册的标签
     * @return 标签列表
     */
    std::vector<std::string> getRegisteredTags() const;

    /**
     * @brief 卸载标签处理器插件（写操作，需要写锁）
     * @param name 插件名称
     * @return 如果成功卸载返回 true
     */
    bool unregisterTagHandler(const std::string& name);

    // ========== 插件信息查询 ==========

    /**
     * @brief 获取所有已注册的插件信息
     * @return 插件信息字符串（用于调试）
     */
    std::string getPluginInfo() const;

    /**
     * @brief 清空所有插件（写操作，需要写锁）
     * 
     * 主要用于测试和清理。
     */
    void clear();

private:
    PluginRegistry() = default;
    ~PluginRegistry() = default;

    // 读写锁（C++17 shared_mutex）
    mutable std::shared_mutex mutex_;

    // 解析器插件存储：使用 shared_ptr 存储插件实例
    std::vector<std::shared_ptr<ParserPlugin>> parserStorage_;

    // 解析器插件映射：格式名 -> 插件指针（指向 parserStorage_ 中的插件）
    std::unordered_map<std::string, ParserPlugin*> parsers_;

    // 序列化器插件存储：使用 shared_ptr 存储插件实例
    std::vector<std::shared_ptr<SerializerPlugin>> serializerStorage_;

    // 序列化器插件映射：格式名 -> 插件指针（指向 serializerStorage_ 中的插件）
    std::unordered_map<std::string, SerializerPlugin*> serializers_;

    // 标签处理器存储：使用 shared_ptr 存储插件实例
    std::vector<std::shared_ptr<TagHandlerPlugin>> tagHandlerStorage_;

    // 标签处理器映射：标签名 -> 处理器指针列表（指向 tagHandlerStorage_ 中的插件，按优先级排序）
    std::unordered_map<std::string, std::vector<TagHandlerPlugin*>> tagHandlers_;

    // 标签处理器名称映射：插件名 -> 标签列表（用于卸载）
    std::unordered_map<std::string, std::vector<std::string>> handlerNameToTags_;
};

} // namespace markup_parser::plugin

#endif // MARKUP_PARSER_PLUGIN_PLUGIN_REGISTRY_HPP

