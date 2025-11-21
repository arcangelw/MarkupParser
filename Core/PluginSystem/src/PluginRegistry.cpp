/**
 * @file PluginRegistry.cpp
 * @brief 插件注册表实现（线程安全）
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include "markup_parser/plugin/PluginRegistry.hpp"
#include <algorithm>
#include <sstream>

namespace markup_parser::plugin {

// ========== 解析器插件管理 ==========

void PluginRegistry::registerParser(std::unique_ptr<ParserPlugin> plugin) {
    if (!plugin) {
        return;
    }

    std::unique_lock<std::shared_mutex> lock(mutex_);
    
    // 将插件转换为 shared_ptr 并存储
    auto sharedPlugin = std::shared_ptr<ParserPlugin>(plugin.release());
    parserStorage_.push_back(sharedPlugin);
    
    // 为每个支持的格式注册插件指针
    for (const auto& format : sharedPlugin->supportedFormats()) {
        parsers_[format] = sharedPlugin.get();
    }
}

ParserPlugin* PluginRegistry::findParser(const std::string& format) const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    
    auto it = parsers_.find(format);
    if (it != parsers_.end()) {
        return it->second;
    }
    return nullptr;
}

std::vector<std::string> PluginRegistry::getRegisteredParserFormats() const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    
    std::vector<std::string> formats;
    formats.reserve(parsers_.size());
    for (const auto& [format, _] : parsers_) {
        formats.push_back(format);
    }
    return formats;
}

bool PluginRegistry::unregisterParser(const std::string& format) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    
    auto it = parsers_.find(format);
    if (it != parsers_.end()) {
        ParserPlugin* plugin = it->second;
        
        // 从映射中移除该格式
        parsers_.erase(it);
        
        // 检查是否还有其他格式使用该插件
        bool stillUsed = false;
        for (const auto& [fmt, ptr] : parsers_) {
            if (ptr == plugin) {
                stillUsed = true;
                break;
            }
        }
        
        // 如果没有其他格式使用，从存储中移除
        if (!stillUsed) {
            parserStorage_.erase(
                std::remove_if(parserStorage_.begin(), parserStorage_.end(),
                    [plugin](const auto& p) { return p.get() == plugin; }),
                parserStorage_.end()
            );
        }
        
        return true;
    }
    return false;
}

// ========== 序列化器插件管理 ==========

void PluginRegistry::registerSerializer(std::unique_ptr<SerializerPlugin> plugin) {
    if (!plugin) {
        return;
    }

    std::unique_lock<std::shared_mutex> lock(mutex_);
    
    // 将插件转换为 shared_ptr 并存储
    auto sharedPlugin = std::shared_ptr<SerializerPlugin>(plugin.release());
    serializerStorage_.push_back(sharedPlugin);
    
    std::string format = sharedPlugin->outputFormat();
    serializers_[format] = sharedPlugin.get();
}

SerializerPlugin* PluginRegistry::findSerializer(const std::string& format) const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    
    auto it = serializers_.find(format);
    if (it != serializers_.end()) {
        return it->second;
    }
    return nullptr;
}

std::vector<std::string> PluginRegistry::getRegisteredSerializerFormats() const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    
    std::vector<std::string> formats;
    formats.reserve(serializers_.size());
    for (const auto& [format, _] : serializers_) {
        formats.push_back(format);
    }
    return formats;
}

bool PluginRegistry::unregisterSerializer(const std::string& format) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    
    auto it = serializers_.find(format);
    if (it != serializers_.end()) {
        SerializerPlugin* plugin = it->second;
        serializers_.erase(it);
        
        // 从存储中移除
        serializerStorage_.erase(
            std::remove_if(serializerStorage_.begin(), serializerStorage_.end(),
                [plugin](const auto& p) { return p.get() == plugin; }),
            serializerStorage_.end()
        );
        
        return true;
    }
    return false;
}

// ========== 标签处理器插件管理 ==========

void PluginRegistry::registerTagHandler(std::unique_ptr<TagHandlerPlugin> handler) {
    if (!handler) {
        return;
    }

    std::unique_lock<std::shared_mutex> lock(mutex_);
    
    // 将处理器转换为 shared_ptr 并存储
    auto sharedHandler = std::shared_ptr<TagHandlerPlugin>(handler.release());
    tagHandlerStorage_.push_back(sharedHandler);
    
    std::string handlerName = sharedHandler->name();
    std::vector<std::string> supportedTags = sharedHandler->supportedTags();
    
    // 为每个支持的标签注册处理器
    for (const auto& tag : supportedTags) {
        auto& handlers = tagHandlers_[tag];
        
        // 按优先级插入（优先级高的在前）
        auto it = std::find_if(handlers.begin(), handlers.end(),
            [&sharedHandler](TagHandlerPlugin* h) {
                return h->priority() < sharedHandler->priority();
            });
        handlers.insert(it, sharedHandler.get());
    }
    
    // 记录处理器名称到标签的映射（用于卸载）
    handlerNameToTags_[handlerName] = supportedTags;
}

std::vector<TagHandlerPlugin*> PluginRegistry::findTagHandlers(const std::string& tagName) const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    
    auto it = tagHandlers_.find(tagName);
    if (it != tagHandlers_.end()) {
        return it->second; // 已经是指针列表
    }
    return {};
}

std::vector<std::string> PluginRegistry::getRegisteredTags() const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    
    std::vector<std::string> tags;
    tags.reserve(tagHandlers_.size());
    for (const auto& [tag, _] : tagHandlers_) {
        tags.push_back(tag);
    }
    return tags;
}

bool PluginRegistry::unregisterTagHandler(const std::string& name) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    
    auto it = handlerNameToTags_.find(name);
    if (it == handlerNameToTags_.end()) {
        return false;
    }
    
    // 从每个标签的处理器列表中移除
    for (const auto& tag : it->second) {
        auto& handlers = tagHandlers_[tag];
        handlers.erase(
            std::remove_if(handlers.begin(), handlers.end(),
                [&name](TagHandlerPlugin* h) {
                    return h->name() == name;
                }),
            handlers.end()
        );
        
        // 如果标签没有处理器了，删除该标签
        if (handlers.empty()) {
            tagHandlers_.erase(tag);
        }
    }
    
    // 从存储中移除
    tagHandlerStorage_.erase(
        std::remove_if(tagHandlerStorage_.begin(), tagHandlerStorage_.end(),
            [&name](const auto& h) { return h->name() == name; }),
        tagHandlerStorage_.end()
    );
    
    handlerNameToTags_.erase(it);
    return true;
}

// ========== 插件信息查询 ==========

std::string PluginRegistry::getPluginInfo() const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    
    std::ostringstream oss;
    oss << "Registered Parsers: " << parsers_.size() << "\n";
    oss << "Registered Serializers: " << serializers_.size() << "\n";
    oss << "Registered Tag Handlers: " << tagHandlers_.size() << "\n";
    return oss.str();
}

void PluginRegistry::clear() {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    
    parserStorage_.clear();
    parsers_.clear();
    serializerStorage_.clear();
    serializers_.clear();
    tagHandlerStorage_.clear();
    tagHandlers_.clear();
    handlerNameToTags_.clear();
}

} // namespace markup_parser::plugin

