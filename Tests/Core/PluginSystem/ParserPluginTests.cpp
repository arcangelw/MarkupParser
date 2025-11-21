/**
 * @file ParserPluginTests.cpp
 * @brief ParserPlugin 接口测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "TestHelpers.hpp"

namespace markup_parser::plugin::tests {

class ParserPluginTests : public ::testing::Test {
protected:
    void SetUp() override {
    }
    
    void TearDown() override {
    }
};

// 测试 Mock 解析器插件
TEST_F(ParserPluginTests, MockParserPlugin) {
    markup_parser::tests::MockParserPlugin plugin(
        "test_parser",
        std::vector<std::string>{"html", "xhtml"}
    );
    
    ASSERT_EQ(plugin.name(), "test_parser");
    auto formats = plugin.supportedFormats();
    ASSERT_EQ(formats.size(), 2);
    ASSERT_EQ(formats[0], "html");
    ASSERT_EQ(formats[1], "xhtml");
    
    auto doc = plugin.parse("test input");
    ASSERT_NE(doc, nullptr);
    ASSERT_FALSE(doc->isEmpty());
}

} // namespace markup_parser::plugin::tests

