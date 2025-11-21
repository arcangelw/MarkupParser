/**
 * @file ConfigParser.cpp
 * @brief 配置文件解析器实现（JSON/YAML）
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include "markup_parser/config/ConfigParser.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

namespace markup_parser::config {

bool ConfigParser::parseJSON(const std::string& filePath, std::map<std::string, std::string>& config) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }
    
    std::ostringstream oss;
    oss << file.rdbuf();
    std::string jsonString = oss.str();
    
    return parseJSONString(jsonString, config);
}

bool ConfigParser::parseJSONString(const std::string& jsonString, std::map<std::string, std::string>& config) {
    // 简单的 JSON 解析实现
    // 注意：这是一个简化版本，实际项目中应该使用第三方库（如 nlohmann/json）
    
    std::string cleaned = jsonString;
    // 移除空白字符
    cleaned.erase(std::remove_if(cleaned.begin(), cleaned.end(),
                                  [](unsigned char c) { return std::isspace(c); }),
                  cleaned.end());
    
    // 简单的键值对解析（支持嵌套对象）
    flattenJSONObject(cleaned, "", config);
    
    return true;
}

void ConfigParser::flattenJSONObject(
    const std::string& jsonStr,
    const std::string& prefix,
    std::map<std::string, std::string>& config
) {
    (void)prefix; // 暂时未使用，后续实现完整 JSON 解析时会使用
    // 这是一个简化的实现，实际应该使用完整的 JSON 解析器
    // 这里只处理简单的键值对格式：{"key": "value", "key2": "value2"}
    
    size_t pos = 0;
    while (pos < jsonStr.length()) {
        // 查找键的开始（引号）
        size_t keyStart = jsonStr.find('"', pos);
        if (keyStart == std::string::npos) {
            break;
        }
        
        size_t keyEnd = jsonStr.find('"', keyStart + 1);
        if (keyEnd == std::string::npos) {
            break;
        }
        
        std::string key = jsonStr.substr(keyStart + 1, keyEnd - keyStart - 1);
        
        // 查找值的开始（冒号后的引号）
        size_t valueStart = jsonStr.find(':', keyEnd);
        if (valueStart == std::string::npos) {
            break;
        }
        
        valueStart = jsonStr.find('"', valueStart);
        if (valueStart == std::string::npos) {
            break;
        }
        
        size_t valueEnd = jsonStr.find('"', valueStart + 1);
        if (valueEnd == std::string::npos) {
            break;
        }
        
        std::string value = jsonStr.substr(valueStart + 1, valueEnd - valueStart - 1);
        
        // 构建完整键名（使用 prefix）
        std::string fullKey = prefix.empty() ? key : prefix + "." + key;
        config[fullKey] = value;
        
        pos = valueEnd + 1;
    }
}

bool ConfigParser::parseYAML(const std::string& filePath, std::map<std::string, std::string>& config) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }
    
    std::ostringstream oss;
    oss << file.rdbuf();
    std::string yamlString = oss.str();
    
    // 简单的 YAML 解析实现
    // 注意：这是一个简化版本，实际项目中应该使用第三方库（如 yaml-cpp）
    flattenYAMLObject(yamlString, "", config);
    
    return true;
}

void ConfigParser::flattenYAMLObject(
    const std::string& yamlStr,
    const std::string& prefix,
    std::map<std::string, std::string>& config
) {
    // 简单的 YAML 键值对解析（支持嵌套）
    // prefix 参数用于支持嵌套对象，当前实现中通过 keyStack 管理
    (void)prefix; // TODO: 完整实现时使用 prefix 作为根前缀
    
    std::istringstream iss(yamlStr);
    std::string line;
    std::vector<std::string> keyStack;
    
    while (std::getline(iss, line)) {
        // 去除前后空白
        line.erase(0, line.find_first_not_of(" \t"));
        line.erase(line.find_last_not_of(" \t") + 1);
        
        // 跳过空行和注释
        if (line.empty() || line[0] == '#') {
            continue;
        }
        
        // 计算缩进级别
        size_t indent = 0;
        while (indent < line.length() && line[indent] == ' ') {
            indent++;
        }
        
        // 调整 keyStack 到当前缩进级别
        size_t level = indent / 2; // 假设每级缩进 2 个空格
        while (keyStack.size() > level) {
            keyStack.pop_back();
        }
        
        // 查找键值对分隔符
        size_t colonPos = line.find(':');
        if (colonPos == std::string::npos) {
            continue;
        }
        
        std::string key = line.substr(indent, colonPos - indent);
        // 去除键的空白
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        
        std::string value = line.substr(colonPos + 1);
        // 去除值的空白
        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);
        
        // 移除值的引号（如果有）
        if ((value.front() == '"' && value.back() == '"') ||
            (value.front() == '\'' && value.back() == '\'')) {
            value = value.substr(1, value.length() - 2);
        }
        
        // 构建完整键名
        keyStack.push_back(key);
        std::string fullKey;
        for (size_t i = 0; i < keyStack.size(); ++i) {
            if (i > 0) {
                fullKey += ".";
            }
            fullKey += keyStack[i];
        }
        
        if (!value.empty()) {
            config[fullKey] = value;
        }
    }
}

} // namespace markup_parser::config

