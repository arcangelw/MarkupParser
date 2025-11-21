/**
 * @file NodeTests.cpp
 * @brief Node 基类单元测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "markup_parser/core/Node.hpp"
#include "markup_parser/core/Text.hpp"
#include "markup_parser/core/Element.hpp"

namespace markup_parser::core::tests {

class NodeTests : public ::testing::Test {
protected:
    void SetUp() override {
        // 测试前准备
    }
    
    void TearDown() override {
        // 测试后清理
    }
};

// 测试 Text 节点的类型
TEST_F(NodeTests, TextNodeType) {
    auto text = std::make_shared<Text>("Hello");
    ASSERT_EQ(text->getType(), NodeType::TEXT);
}

// 测试 Element 节点的类型
TEST_F(NodeTests, ElementNodeType) {
    auto element = std::make_shared<Element>("div");
    ASSERT_EQ(element->getType(), NodeType::ELEMENT);
}

// 测试节点克隆
TEST_F(NodeTests, NodeClone) {
    auto text = std::make_shared<Text>("Hello");
    auto cloned = text->clone();
    
    ASSERT_NE(cloned, nullptr);
    ASSERT_EQ(cloned->getType(), NodeType::TEXT);
    
    auto clonedText = std::dynamic_pointer_cast<const Text>(cloned);
    ASSERT_NE(clonedText, nullptr);
    ASSERT_EQ(clonedText->getContent(), "Hello");
}

} // namespace markup_parser::core::tests

