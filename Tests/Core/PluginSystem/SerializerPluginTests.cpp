/**
 * @file SerializerPluginTests.cpp
 * @brief SerializerPlugin 接口测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "TestHelpers.hpp"
#include "markup_parser/core/Document.hpp"

namespace markup_parser::plugin::tests {

class SerializerPluginTests : public ::testing::Test {
protected:
    void SetUp() override {
    }
    
    void TearDown() override {
    }
};

// 测试 Mock 序列化器插件
TEST_F(SerializerPluginTests, MockSerializerPlugin) {
    markup_parser::tests::MockSerializerPlugin plugin(
        "test_serializer",
        "html"
    );
    
    ASSERT_EQ(plugin.name(), "test_serializer");
    ASSERT_EQ(plugin.outputFormat(), "html");
    
    auto root = std::make_shared<core::Element>("root");
    core::Document doc(root);
    
    std::string result = plugin.serialize(doc);
    ASSERT_EQ(result, "serialized");
}

} // namespace markup_parser::plugin::tests

