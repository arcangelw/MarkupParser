/**
 * @file TextTests.cpp
 * @brief Text 节点单元测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "markup_parser/core/Text.hpp"

namespace markup_parser::core::tests {

class TextTests : public ::testing::Test {
protected:
    void SetUp() override {
        // 测试前准备
    }
    
    void TearDown() override {
        // 测试后清理
    }
};

// 测试创建文本节点
TEST_F(TextTests, CreateTextNode) {
    auto text = std::make_shared<Text>("Hello, World!");
    
    ASSERT_NE(text, nullptr);
    ASSERT_EQ(text->getContent(), "Hello, World!");
    ASSERT_EQ(text->getType(), NodeType::TEXT);
}

// 测试空文本节点
TEST_F(TextTests, CreateEmptyTextNode) {
    auto text = std::make_shared<Text>("");
    
    ASSERT_NE(text, nullptr);
    ASSERT_EQ(text->getContent(), "");
}

// 测试文本节点不可变性
TEST_F(TextTests, TextImmutability) {
    auto text1 = std::make_shared<Text>("Original");
    auto text2 = text1->withContent("Modified");
    
    // 原节点不应被修改
    ASSERT_EQ(text1->getContent(), "Original");
    // 新节点应该有新内容
    ASSERT_EQ(text2->getContent(), "Modified");
}

// 测试文本节点克隆
TEST_F(TextTests, TextClone) {
    auto text = std::make_shared<Text>("Hello");
    auto cloned = text->clone();
    
    ASSERT_NE(cloned, nullptr);
    auto clonedText = std::dynamic_pointer_cast<const Text>(cloned);
    ASSERT_NE(clonedText, nullptr);
    ASSERT_EQ(clonedText->getContent(), "Hello");
    
    // 克隆后修改不应影响原节点
    auto modified = clonedText->withContent("World");
    ASSERT_EQ(text->getContent(), "Hello");
    ASSERT_EQ(modified->getContent(), "World");
}

} // namespace markup_parser::core::tests

