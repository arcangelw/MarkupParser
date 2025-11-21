/**
 * @file StyleTests.cpp
 * @brief Style 类单元测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "markup_parser/core/Style.hpp"

namespace markup_parser::core::tests {

class StyleTests : public ::testing::Test {
protected:
    void SetUp() override {
        // 测试前准备
    }
    
    void TearDown() override {
        // 测试后清理
    }
};

// 测试创建空样式
TEST_F(StyleTests, CreateEmptyStyle) {
    Style style;
    
    ASSERT_TRUE(style.isEmpty());
    ASSERT_FALSE(style.hasProperty("color"));
    ASSERT_EQ(style.getProperty("color"), "");
}

// 测试创建带属性的样式
TEST_F(StyleTests, CreateStyleWithProperties) {
    Style::PropertyMap props = {
        {"color", "red"},
        {"font-size", "16px"}
    };
    Style style(props);
    
    ASSERT_FALSE(style.isEmpty());
    ASSERT_TRUE(style.hasProperty("color"));
    ASSERT_EQ(style.getProperty("color"), "red");
    ASSERT_EQ(style.getProperty("font-size"), "16px");
}

// 测试样式不可变性
TEST_F(StyleTests, StyleImmutability) {
    Style style1;
    Style style2 = style1.withProperty("color", "red");
    
    // 原样式不应被修改
    ASSERT_FALSE(style1.hasProperty("color"));
    // 新样式应该有新属性
    ASSERT_TRUE(style2.hasProperty("color"));
    ASSERT_EQ(style2.getProperty("color"), "red");
}

// 测试样式合并
TEST_F(StyleTests, StyleMerge) {
    Style::PropertyMap props1 = {{"color", "red"}};
    Style::PropertyMap props2 = {{"font-size", "16px"}};
    
    Style style1(props1);
    Style style2(props2);
    Style merged = style1.merge(style2);
    
    ASSERT_TRUE(merged.hasProperty("color"));
    ASSERT_TRUE(merged.hasProperty("font-size"));
    ASSERT_EQ(merged.getProperty("color"), "red");
    ASSERT_EQ(merged.getProperty("font-size"), "16px");
}

// 测试样式合并覆盖
TEST_F(StyleTests, StyleMergeOverride) {
    Style::PropertyMap props1 = {{"color", "red"}};
    Style::PropertyMap props2 = {{"color", "blue"}};
    
    Style style1(props1);
    Style style2(props2);
    Style merged = style1.merge(style2);
    
    // 后合并的样式应该覆盖前面的
    ASSERT_EQ(merged.getProperty("color"), "blue");
}

} // namespace markup_parser::core::tests

