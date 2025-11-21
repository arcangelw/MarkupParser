/**
 * @file SerializationTests.cpp
 * @brief 序列化/反序列化单元测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "markup_parser/core/JSONSerializer.hpp"
#include "markup_parser/core/Document.hpp"
#include "markup_parser/core/Element.hpp"
#include "markup_parser/core/Text.hpp"

namespace markup_parser::core::tests {

class SerializationTests : public ::testing::Test {
protected:
    void SetUp() override {
    }
    
    void TearDown() override {
    }
};

// 测试 JSON 序列化空文档
TEST_F(SerializationTests, SerializeEmptyDocument) {
    Document doc;
    JSONSerializer serializer;
    
    std::string result = serializer.serialize(doc);
    ASSERT_FALSE(result.empty());
    ASSERT_NE(result.find("document"), std::string::npos);
}

// 测试 JSON 序列化简单文档
TEST_F(SerializationTests, SerializeSimpleDocument) {
    auto root = std::make_shared<Element>("div");
    auto text = std::make_shared<Text>("Hello");
    root = root->appendChild(text);
    
    Document doc(root);
    JSONSerializer serializer;
    
    std::string result = serializer.serialize(doc);
    ASSERT_FALSE(result.empty());
    ASSERT_NE(result.find("div"), std::string::npos);
    ASSERT_NE(result.find("Hello"), std::string::npos);
}

// 测试 JSON 序列化格式化输出
TEST_F(SerializationTests, SerializePrettyPrint) {
    auto root = std::make_shared<Element>("div");
    Document doc(root);
    
    JSONSerializer serializer(true); // pretty print
    std::string result = serializer.serialize(doc);
    
    ASSERT_FALSE(result.empty());
    ASSERT_NE(result.find('\n'), std::string::npos); // 应该包含换行符
}

// 测试 JSON 反序列化
TEST_F(SerializationTests, DeserializeJSON) {
    // 简单的 JSON 文档
    std::string json = R"({"type":"document","root":{"type":"element","tag":"div","attributes":[],"children":[]}})";
    
    JSONDeserializer deserializer;
    auto doc = deserializer.deserialize(json);
    
    ASSERT_NE(doc, nullptr);
    ASSERT_FALSE(doc->isEmpty());
    ASSERT_NE(doc->getRoot(), nullptr);
    ASSERT_EQ(doc->getRoot()->getTagName(), "div");
}

// 测试 JSON 反序列化空文档
TEST_F(SerializationTests, DeserializeEmptyDocument) {
    std::string json = R"({"type":"document","root":null})";
    
    JSONDeserializer deserializer;
    auto doc = deserializer.deserialize(json);
    
    ASSERT_NE(doc, nullptr);
    ASSERT_TRUE(doc->isEmpty());
}

// 测试 JSON 字符串转义
TEST_F(SerializationTests, EscapeJsonString) {
    JSONSerializer serializer;
    
    auto text = std::make_shared<Text>("Hello \"World\"");
    auto root = std::make_shared<Element>("div");
    root = root->appendChild(text);
    
    Document doc(root);
    std::string result = serializer.serialize(doc);
    
    // 应该包含转义的引号
    ASSERT_NE(result.find("\\\""), std::string::npos);
}

} // namespace markup_parser::core::tests

