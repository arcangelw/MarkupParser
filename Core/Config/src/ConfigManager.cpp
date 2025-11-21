/**
 * @file ConfigManager.cpp
 * @brief 配置管理器实现（线程安全）
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include "markup_parser/config/ConfigManager.hpp"
#include "markup_parser/config/ConfigParser.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

namespace markup_parser::config {

bool ConfigManager::loadFromJSON(const std::string& filePath) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    
    std::map<std::string, std::string> parsedConfig;
    if (!ConfigParser::parseJSON(filePath, parsedConfig)) {
        return false;
    }
    
    // 合并到现有配置
    for (const auto& [key, value] : parsedConfig) {
        config_[key] = value;
    }
    
    return true;
}

bool ConfigManager::loadFromYAML(const std::string& filePath) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    
    std::map<std::string, std::string> parsedConfig;
    if (!ConfigParser::parseYAML(filePath, parsedConfig)) {
        return false;
    }
    
    // 合并到现有配置
    for (const auto& [key, value] : parsedConfig) {
        config_[key] = value;
    }
    
    return true;
}

bool ConfigManager::loadFromJSONString(const std::string& jsonString) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    
    std::map<std::string, std::string> parsedConfig;
    if (!ConfigParser::parseJSONString(jsonString, parsedConfig)) {
        return false;
    }
    
    // 合并到现有配置
    for (const auto& [key, value] : parsedConfig) {
        config_[key] = value;
    }
    
    return true;
}

std::string ConfigManager::getString(const std::string& key, const std::string& defaultValue) const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    
    auto it = config_.find(key);
    if (it != config_.end()) {
        return it->second;
    }
    return defaultValue;
}

int ConfigManager::getInt(const std::string& key, int defaultValue) const {
    std::string value = getString(key);
    if (value.empty()) {
        return defaultValue;
    }
    
    try {
        return std::stoi(value);
    } catch (...) {
        return defaultValue;
    }
}

bool ConfigManager::getBool(const std::string& key, bool defaultValue) const {
    std::string value = getString(key);
    if (value.empty()) {
        return defaultValue;
    }
    
    // 转换为小写
    std::string lowerValue = value;
    std::transform(lowerValue.begin(), lowerValue.end(), lowerValue.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    return (lowerValue == "true" || lowerValue == "1" || lowerValue == "yes");
}

std::vector<std::string> ConfigManager::getStringArray(const std::string& key) const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    
    std::vector<std::string> result;
    std::string value = getString(key);
    
    if (value.empty()) {
        return result;
    }
    
    // 简单的数组解析（逗号分隔）
    std::istringstream iss(value);
    std::string item;
    while (std::getline(iss, item, ',')) {
        // 去除前后空格
        item.erase(0, item.find_first_not_of(" \t"));
        item.erase(item.find_last_not_of(" \t") + 1);
        if (!item.empty()) {
            result.push_back(item);
        }
    }
    
    return result;
}

std::map<std::string, std::string> ConfigManager::getObject(const std::string& key) const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    
    std::map<std::string, std::string> result;
    std::string prefix = key + ".";
    
    for (const auto& [k, v] : config_) {
        if (k.find(prefix) == 0) {
            std::string subKey = k.substr(prefix.length());
            result[subKey] = v;
        }
    }
    
    return result;
}

bool ConfigManager::hasKey(const std::string& key) const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    return config_.find(key) != config_.end();
}

void ConfigManager::setString(const std::string& key, const std::string& value) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    config_[key] = value;
}

void ConfigManager::clear() {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    config_.clear();
}

std::vector<std::string> ConfigManager::getAllKeys() const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    
    std::vector<std::string> keys;
    keys.reserve(config_.size());
    for (const auto& [key, _] : config_) {
        keys.push_back(key);
    }
    return keys;
}

std::vector<std::string> ConfigManager::parseKeyPath(const std::string& key) const {
    std::vector<std::string> path;
    std::istringstream iss(key);
    std::string segment;
    
    while (std::getline(iss, segment, '.')) {
        path.push_back(segment);
    }
    
    return path;
}

} // namespace markup_parser::config

