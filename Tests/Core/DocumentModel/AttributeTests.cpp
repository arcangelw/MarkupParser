/**
 * @file AttributeTests.cpp
 * @brief Attribute 类单元测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "markup_parser/core/Attribute.hpp"

namespace markup_parser::core::tests {

class AttributeTests : public ::testing::Test {
protected:
    void SetUp() override {
        // 测试前准备
    }
    
    void TearDown() override {
        // 测试后清理
    }
};

// 测试创建属性
TEST_F(AttributeTests, CreateAttribute) {
    Attribute attr("id", "main");
    
    ASSERT_EQ(attr.getName(), "id");
    ASSERT_EQ(attr.getValue(), "main");
}

// 测试属性比较
TEST_F(AttributeTests, AttributeComparison) {
    Attribute attr1("id", "main");
    Attribute attr2("id", "main");
    Attribute attr3("class", "container");
    
    ASSERT_EQ(attr1, attr2);
    ASSERT_NE(attr1, attr3);
}

// 测试空属性值
TEST_F(AttributeTests, EmptyAttributeValue) {
    Attribute attr("data-empty", "");
    
    ASSERT_EQ(attr.getName(), "data-empty");
    ASSERT_EQ(attr.getValue(), "");
}

} // namespace markup_parser::core::tests

