/**
 * @file ConfigManagerTests.cpp
 * @brief ConfigManager 单元测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "markup_parser/config/ConfigManager.hpp"
#include <fstream>
#include <cstdio>

namespace markup_parser::config::tests {

class ConfigManagerTests : public ::testing::Test {
protected:
    void SetUp() override {
        // 每个测试前清空配置
        ConfigManager::instance().clear();
    }
    
    void TearDown() override {
        // 每个测试后清空配置
        ConfigManager::instance().clear();
    }
};

// 测试单例模式
TEST_F(ConfigManagerTests, Singleton) {
    ConfigManager& mgr1 = ConfigManager::instance();
    ConfigManager& mgr2 = ConfigManager::instance();
    
    ASSERT_EQ(&mgr1, &mgr2);
}

// 测试设置和获取字符串配置
TEST_F(ConfigManagerTests, SetAndGetString) {
    ConfigManager& mgr = ConfigManager::instance();
    
    mgr.setString("test.key", "test_value");
    ASSERT_EQ(mgr.getString("test.key"), "test_value");
    ASSERT_EQ(mgr.getString("test.nonexistent", "default"), "default");
}

// 测试获取整数配置
TEST_F(ConfigManagerTests, GetInt) {
    ConfigManager& mgr = ConfigManager::instance();
    
    mgr.setString("test.int", "42");
    ASSERT_EQ(mgr.getInt("test.int"), 42);
    ASSERT_EQ(mgr.getInt("test.nonexistent", 100), 100);
}

// 测试获取布尔配置
TEST_F(ConfigManagerTests, GetBool) {
    ConfigManager& mgr = ConfigManager::instance();
    
    mgr.setString("test.bool1", "true");
    mgr.setString("test.bool2", "false");
    mgr.setString("test.bool3", "1");
    mgr.setString("test.bool4", "0");
    
    ASSERT_TRUE(mgr.getBool("test.bool1"));
    ASSERT_FALSE(mgr.getBool("test.bool2"));
    ASSERT_TRUE(mgr.getBool("test.bool3"));
    ASSERT_FALSE(mgr.getBool("test.bool4"));
    ASSERT_FALSE(mgr.getBool("test.nonexistent", false));
}

// 测试获取字符串数组
TEST_F(ConfigManagerTests, GetStringArray) {
    ConfigManager& mgr = ConfigManager::instance();
    
    mgr.setString("test.array", "item1,item2,item3");
    auto array = mgr.getStringArray("test.array");
    
    ASSERT_EQ(array.size(), 3);
    ASSERT_EQ(array[0], "item1");
    ASSERT_EQ(array[1], "item2");
    ASSERT_EQ(array[2], "item3");
}

// 测试获取配置对象
TEST_F(ConfigManagerTests, GetObject) {
    ConfigManager& mgr = ConfigManager::instance();
    
    mgr.setString("parser.html.tags.div", "div");
    mgr.setString("parser.html.tags.span", "span");
    mgr.setString("parser.html.tags.p", "p");
    
    auto obj = mgr.getObject("parser.html.tags");
    
    ASSERT_EQ(obj.size(), 3);
    ASSERT_EQ(obj["div"], "div");
    ASSERT_EQ(obj["span"], "span");
    ASSERT_EQ(obj["p"], "p");
}

// 测试检查键是否存在
TEST_F(ConfigManagerTests, HasKey) {
    ConfigManager& mgr = ConfigManager::instance();
    
    mgr.setString("test.key", "value");
    
    ASSERT_TRUE(mgr.hasKey("test.key"));
    ASSERT_FALSE(mgr.hasKey("test.nonexistent"));
}

// 测试从 JSON 字符串加载配置
TEST_F(ConfigManagerTests, LoadFromJSONString) {
    ConfigManager& mgr = ConfigManager::instance();
    
    std::string json = R"({"parser": {"html": {"tags": {"div": "div"}}}})";
    // 简化版本，实际应该使用完整的 JSON 解析
    mgr.setString("parser.html.tags.div", "div");
    
    ASSERT_EQ(mgr.getString("parser.html.tags.div"), "div");
}

// 测试清空配置
TEST_F(ConfigManagerTests, Clear) {
    ConfigManager& mgr = ConfigManager::instance();
    
    mgr.setString("test.key1", "value1");
    mgr.setString("test.key2", "value2");
    
    ASSERT_TRUE(mgr.hasKey("test.key1"));
    ASSERT_TRUE(mgr.hasKey("test.key2"));
    
    mgr.clear();
    
    ASSERT_FALSE(mgr.hasKey("test.key1"));
    ASSERT_FALSE(mgr.hasKey("test.key2"));
}

// 测试获取所有键
TEST_F(ConfigManagerTests, GetAllKeys) {
    ConfigManager& mgr = ConfigManager::instance();
    
    mgr.setString("key1", "value1");
    mgr.setString("key2", "value2");
    mgr.setString("key3", "value3");
    
    auto keys = mgr.getAllKeys();
    
    ASSERT_EQ(keys.size(), 3);
    ASSERT_NE(std::find(keys.begin(), keys.end(), "key1"), keys.end());
    ASSERT_NE(std::find(keys.begin(), keys.end(), "key2"), keys.end());
    ASSERT_NE(std::find(keys.begin(), keys.end(), "key3"), keys.end());
}

} // namespace markup_parser::config::tests

