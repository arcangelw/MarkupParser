/**
 * @file ElementTests.cpp
 * @brief Element 节点单元测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "markup_parser/core/Element.hpp"
#include "markup_parser/core/Text.hpp"
#include "markup_parser/core/Attribute.hpp"

namespace markup_parser::core::tests {

class ElementTests : public ::testing::Test {
protected:
    void SetUp() override {
        // 测试前准备
    }
    
    void TearDown() override {
        // 测试后清理
    }
};

// 测试创建元素节点
TEST_F(ElementTests, CreateElementNode) {
    auto element = std::make_shared<Element>("div");
    
    ASSERT_NE(element, nullptr);
    ASSERT_EQ(element->getTagName(), "div");
    ASSERT_EQ(element->getType(), NodeType::ELEMENT);
}

// 测试元素节点属性
TEST_F(ElementTests, ElementAttributes) {
    std::vector<Attribute> attrs = {
        Attribute("id", "main"),
        Attribute("class", "container")
    };
    
    auto element = std::make_shared<Element>("div", attrs);
    
    ASSERT_EQ(element->getAttributes().size(), 2);
    ASSERT_EQ(element->getAttribute("id"), "main");
    ASSERT_EQ(element->getAttribute("class"), "container");
    ASSERT_TRUE(element->hasAttribute("id"));
    ASSERT_FALSE(element->hasAttribute("style"));
}

// 测试元素节点不可变性
TEST_F(ElementTests, ElementImmutability) {
    auto element1 = std::make_shared<Element>("div");
    auto element2 = element1->addAttribute(Attribute("id", "test"));
    
    // 原节点不应被修改
    ASSERT_FALSE(element1->hasAttribute("id"));
    // 新节点应该有新属性
    ASSERT_TRUE(element2->hasAttribute("id"));
    ASSERT_EQ(element2->getAttribute("id"), "test");
}

// 测试添加子节点
TEST_F(ElementTests, AppendChild) {
    auto element = std::make_shared<Element>("div");
    auto text = std::make_shared<Text>("Hello");
    
    auto newElement = element->appendChild(text);
    
    ASSERT_EQ(element->getChildren().size(), 0); // 原节点不变
    ASSERT_EQ(newElement->getChildren().size(), 1); // 新节点有子节点
    
    auto child = std::dynamic_pointer_cast<const Text>(newElement->getChildren()[0]);
    ASSERT_NE(child, nullptr);
    ASSERT_EQ(child->getContent(), "Hello");
}

// 测试元素节点克隆
TEST_F(ElementTests, ElementClone) {
    auto text = std::make_shared<Text>("Hello");
    auto element = std::make_shared<Element>("div");
    element = element->appendChild(text);
    
    auto cloned = element->clone();
    ASSERT_NE(cloned, nullptr);
    
    auto clonedElement = std::dynamic_pointer_cast<const Element>(cloned);
    ASSERT_NE(clonedElement, nullptr);
    ASSERT_EQ(clonedElement->getTagName(), "div");
    ASSERT_EQ(clonedElement->getChildren().size(), 1);
}

} // namespace markup_parser::core::tests

