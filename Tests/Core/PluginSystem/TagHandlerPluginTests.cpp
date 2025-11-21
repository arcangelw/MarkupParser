/**
 * @file TagHandlerPluginTests.cpp
 * @brief TagHandlerPlugin 接口测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "TestHelpers.hpp"

namespace markup_parser::plugin::tests {

class TagHandlerPluginTests : public ::testing::Test {
protected:
    void SetUp() override {
    }
    
    void TearDown() override {
    }
};

// 测试 Mock 标签处理器插件
TEST_F(TagHandlerPluginTests, MockTagHandlerPlugin) {
    markup_parser::tests::MockTagHandlerPlugin plugin(
        "test_handler",
        std::vector<std::string>{"div", "span"},
        10
    );
    
    ASSERT_EQ(plugin.name(), "test_handler");
    auto tags = plugin.supportedTags();
    ASSERT_EQ(tags.size(), 2);
    ASSERT_EQ(tags[0], "div");
    ASSERT_EQ(tags[1], "span");
    ASSERT_EQ(plugin.priority(), 10);
}

} // namespace markup_parser::plugin::tests

