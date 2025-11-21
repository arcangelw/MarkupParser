/**
 * @file PluginRegistryTests.cpp
 * @brief PluginRegistry 单元测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "markup_parser/plugin/PluginRegistry.hpp"
#include "TestHelpers.hpp"

namespace markup_parser::plugin::tests {

class PluginRegistryTests : public ::testing::Test {
protected:
    void SetUp() override {
        // 每个测试前清空注册表
        PluginRegistry::instance().clear();
    }
    
    void TearDown() override {
        // 每个测试后清空注册表
        PluginRegistry::instance().clear();
    }
};

// 测试单例模式
TEST_F(PluginRegistryTests, Singleton) {
    PluginRegistry& reg1 = PluginRegistry::instance();
    PluginRegistry& reg2 = PluginRegistry::instance();
    
    ASSERT_EQ(&reg1, &reg2);
}

// 测试注册和查找解析器插件
TEST_F(PluginRegistryTests, RegisterAndFindParser) {
    auto plugin = std::make_unique<markup_parser::tests::MockParserPlugin>(
        "test_parser",
        std::vector<std::string>{"html", "xhtml"}
    );
    
    PluginRegistry::instance().registerParser(std::move(plugin));
    
    auto* found = PluginRegistry::instance().findParser("html");
    ASSERT_NE(found, nullptr);
    ASSERT_EQ(found->name(), "test_parser");
    
    auto* found2 = PluginRegistry::instance().findParser("xhtml");
    ASSERT_NE(found2, nullptr);
    ASSERT_EQ(found2->name(), "test_parser");
    
    auto* notFound = PluginRegistry::instance().findParser("markdown");
    ASSERT_EQ(notFound, nullptr);
}

// 测试获取已注册的解析器格式
TEST_F(PluginRegistryTests, GetRegisteredParserFormats) {
    auto plugin1 = std::make_unique<markup_parser::tests::MockParserPlugin>(
        "parser1",
        std::vector<std::string>{"html"}
    );
    auto plugin2 = std::make_unique<markup_parser::tests::MockParserPlugin>(
        "parser2",
        std::vector<std::string>{"markdown"}
    );
    
    PluginRegistry::instance().registerParser(std::move(plugin1));
    PluginRegistry::instance().registerParser(std::move(plugin2));
    
    auto formats = PluginRegistry::instance().getRegisteredParserFormats();
    ASSERT_EQ(formats.size(), 2);
}

// 测试卸载解析器插件
TEST_F(PluginRegistryTests, UnregisterParser) {
    auto plugin = std::make_unique<markup_parser::tests::MockParserPlugin>(
        "test_parser",
        std::vector<std::string>{"html"}
    );
    
    PluginRegistry::instance().registerParser(std::move(plugin));
    ASSERT_NE(PluginRegistry::instance().findParser("html"), nullptr);
    
    bool result = PluginRegistry::instance().unregisterParser("html");
    ASSERT_TRUE(result);
    ASSERT_EQ(PluginRegistry::instance().findParser("html"), nullptr);
}

// 测试注册和查找序列化器插件
TEST_F(PluginRegistryTests, RegisterAndFindSerializer) {
    auto plugin = std::make_unique<markup_parser::tests::MockSerializerPlugin>(
        "test_serializer",
        "html"
    );
    
    PluginRegistry::instance().registerSerializer(std::move(plugin));
    
    auto* found = PluginRegistry::instance().findSerializer("html");
    ASSERT_NE(found, nullptr);
    ASSERT_EQ(found->name(), "test_serializer");
    
    auto* notFound = PluginRegistry::instance().findSerializer("markdown");
    ASSERT_EQ(notFound, nullptr);
}

// 测试注册和查找标签处理器插件
TEST_F(PluginRegistryTests, RegisterAndFindTagHandler) {
    auto handler = std::make_unique<markup_parser::tests::MockTagHandlerPlugin>(
        "test_handler",
        std::vector<std::string>{"div", "span"},
        10
    );
    
    PluginRegistry::instance().registerTagHandler(std::move(handler));
    
    auto handlers = PluginRegistry::instance().findTagHandlers("div");
    ASSERT_EQ(handlers.size(), 1);
    ASSERT_EQ(handlers[0]->name(), "test_handler");
    ASSERT_EQ(handlers[0]->priority(), 10);
}

// 测试标签处理器优先级
TEST_F(PluginRegistryTests, TagHandlerPriority) {
    auto handler1 = std::make_unique<markup_parser::tests::MockTagHandlerPlugin>(
        "handler1",
        std::vector<std::string>{"div"},
        5
    );
    auto handler2 = std::make_unique<markup_parser::tests::MockTagHandlerPlugin>(
        "handler2",
        std::vector<std::string>{"div"},
        10
    );
    
    PluginRegistry::instance().registerTagHandler(std::move(handler1));
    PluginRegistry::instance().registerTagHandler(std::move(handler2));
    
    auto handlers = PluginRegistry::instance().findTagHandlers("div");
    ASSERT_EQ(handlers.size(), 2);
    // 优先级高的应该在前
    ASSERT_EQ(handlers[0]->priority(), 10);
    ASSERT_EQ(handlers[1]->priority(), 5);
}

// 测试清空注册表
TEST_F(PluginRegistryTests, Clear) {
    auto parser = std::make_unique<markup_parser::tests::MockParserPlugin>(
        "parser",
        std::vector<std::string>{"html"}
    );
    auto serializer = std::make_unique<markup_parser::tests::MockSerializerPlugin>(
        "serializer",
        "html"
    );
    
    PluginRegistry::instance().registerParser(std::move(parser));
    PluginRegistry::instance().registerSerializer(std::move(serializer));
    
    PluginRegistry::instance().clear();
    
    ASSERT_EQ(PluginRegistry::instance().findParser("html"), nullptr);
    ASSERT_EQ(PluginRegistry::instance().findSerializer("html"), nullptr);
}

} // namespace markup_parser::plugin::tests

