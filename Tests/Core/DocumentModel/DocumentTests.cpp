/**
 * @file DocumentTests.cpp
 * @brief Document 节点单元测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "markup_parser/core/Document.hpp"
#include "markup_parser/core/Element.hpp"
#include "markup_parser/core/Text.hpp"

namespace markup_parser::core::tests {

class DocumentTests : public ::testing::Test {
protected:
    void SetUp() override {
        // 测试前准备
    }
    
    void TearDown() override {
        // 测试后清理
    }
};

// 测试创建空文档
TEST_F(DocumentTests, CreateEmptyDocument) {
    Document doc;
    
    ASSERT_TRUE(doc.isEmpty());
    ASSERT_EQ(doc.getRoot(), nullptr);
}

// 测试创建带根元素的文档
TEST_F(DocumentTests, CreateDocumentWithRoot) {
    auto root = std::make_shared<Element>("html");
    Document doc(root);
    
    ASSERT_FALSE(doc.isEmpty());
    ASSERT_NE(doc.getRoot(), nullptr);
    ASSERT_EQ(doc.getRoot()->getTagName(), "html");
}

// 测试文档不可变性
TEST_F(DocumentTests, DocumentImmutability) {
    auto root = std::make_shared<Element>("div");
    Document doc1(root);
    
    auto text = std::make_shared<Text>("Hello");
    auto doc2 = doc1.appendChild(text);
    
    // 原文档不应被修改
    ASSERT_EQ(doc1.getRoot()->getChildren().size(), 0);
    // 新文档应该有子节点
    ASSERT_NE(doc2->getRoot(), nullptr);
    ASSERT_EQ(doc2->getRoot()->getChildren().size(), 1);
}

// 测试添加子节点到空文档
TEST_F(DocumentTests, AppendChildToEmptyDocument) {
    Document doc;
    auto text = std::make_shared<Text>("Hello");
    
    auto newDoc = doc.appendChild(text);
    
    ASSERT_FALSE(newDoc->isEmpty());
    ASSERT_NE(newDoc->getRoot(), nullptr);
    // 空文档添加子节点时，应该创建默认根元素（通过配置系统，禁止硬编码）
    ASSERT_EQ(newDoc->getRoot()->getTagName(), "div");
    ASSERT_EQ(newDoc->getRoot()->getChildren().size(), 1);
}

// 测试文档克隆
TEST_F(DocumentTests, DocumentClone) {
    auto root = std::make_shared<Element>("html");
    auto text = std::make_shared<Text>("Hello");
    root = root->appendChild(text);
    
    Document doc(root);
    auto cloned = doc.clone();
    
    ASSERT_NE(cloned, nullptr);
    ASSERT_NE(cloned->getRoot(), nullptr);
    ASSERT_EQ(cloned->getRoot()->getTagName(), "html");
    ASSERT_EQ(cloned->getRoot()->getChildren().size(), 1);
    
    // 克隆后修改不应影响原文档
    auto newRoot = std::make_shared<Element>("body");
    auto modified = cloned->withRoot(newRoot);
    ASSERT_EQ(doc.getRoot()->getTagName(), "html");
    ASSERT_EQ(modified->getRoot()->getTagName(), "body");
}

} // namespace markup_parser::core::tests

