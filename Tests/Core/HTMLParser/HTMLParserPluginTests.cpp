/**
 * @file HTMLParserPluginTests.cpp
 * @brief HTML 解析器插件单元测试
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include <gtest/gtest.h>
#include "markup_parser/parsing/HTMLParserPlugin.hpp"
#include "markup_parser/core/Document.hpp"
#include "markup_parser/core/Element.hpp"
#include "markup_parser/core/Text.hpp"
#include "markup_parser/plugin/PluginRegistry.hpp"
#include "markup_parser/config/ConfigManager.hpp"

using namespace markup_parser::parsing;
using namespace markup_parser::core;
using namespace markup_parser::plugin;
using namespace markup_parser::config;

class HTMLParserPluginTests : public ::testing::Test {
protected:
    void SetUp() override {
        // 清理插件注册表和配置管理器
        PluginRegistry::instance().clear();
        ConfigManager::instance().clear();
        
        // 设置默认配置（禁止硬编码，通过配置系统管理）
        std::string defaultConfig = R"({
            "parser": {
                "html": {
                    "recover": "true",
                    "ignore_whitespace": "true",
                    "case_sensitive": "false",
                    "wrapper_tag": "body",
                    "temp_root_tag": "__root__",
                    "self_closing_tags": "br,hr,img,input,meta,link,area,base,col,embed,source,track,wbr",
                    "libxml2_options": {
                        "HTML_PARSE_NOERROR": "true",
                        "HTML_PARSE_NOWARNING": "true",
                        "HTML_PARSE_NONET": "true",
                        "HTML_PARSE_NOIMPLIED": "false",
                        "HTML_PARSE_COMPACT": "false"
                    }
                }
            }
        })";
        ConfigManager::instance().loadFromJSONString(defaultConfig);
    }

    void TearDown() override {
        PluginRegistry::instance().clear();
        ConfigManager::instance().clear();
    }
};

// 测试：解析空 HTML
TEST_F(HTMLParserPluginTests, ParseEmptyHTML) {
    HTMLParserPlugin parser;
    auto document = parser.parse("");
    
    ASSERT_NE(document, nullptr);
    EXPECT_TRUE(document->isEmpty());
}

// 测试：解析简单 HTML 标签
TEST_F(HTMLParserPluginTests, ParseSimpleTag) {
    HTMLParserPlugin parser;
    auto document = parser.parse("<div>Hello</div>");
    
    ASSERT_NE(document, nullptr);
    EXPECT_FALSE(document->isEmpty());
    
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->getTagName(), "div");
    
    auto children = root->getChildren();
    ASSERT_EQ(children.size(), 1);
    EXPECT_EQ(children[0]->getType(), NodeType::TEXT);
    
    auto textNode = std::dynamic_pointer_cast<const Text>(children[0]);
    ASSERT_NE(textNode, nullptr);
    EXPECT_EQ(textNode->getContent(), "Hello");
}

// 测试：解析带属性的 HTML 标签
TEST_F(HTMLParserPluginTests, ParseTagWithAttributes) {
    HTMLParserPlugin parser;
    auto document = parser.parse(R"(<div class="container" id="main">Content</div>)");
    
    ASSERT_NE(document, nullptr);
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    
    auto attributes = root->getAttributes();
    ASSERT_EQ(attributes.size(), 2);
    
    EXPECT_EQ(attributes[0].getName(), "class");
    EXPECT_EQ(attributes[0].getValue(), "container");
    EXPECT_EQ(attributes[1].getName(), "id");
    EXPECT_EQ(attributes[1].getValue(), "main");
}

// 测试：解析嵌套 HTML 标签
TEST_F(HTMLParserPluginTests, ParseNestedTags) {
    HTMLParserPlugin parser;
    auto document = parser.parse("<div><p>Paragraph</p></div>");
    
    ASSERT_NE(document, nullptr);
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->getTagName(), "div");
    
    auto children = root->getChildren();
    ASSERT_EQ(children.size(), 1);
    EXPECT_EQ(children[0]->getType(), NodeType::ELEMENT);
    
    auto pElement = std::dynamic_pointer_cast<const Element>(children[0]);
    ASSERT_NE(pElement, nullptr);
    EXPECT_EQ(pElement->getTagName(), "p");
    
    auto pChildren = pElement->getChildren();
    ASSERT_EQ(pChildren.size(), 1);
    EXPECT_EQ(pChildren[0]->getType(), NodeType::TEXT);
    
    auto textNode = std::dynamic_pointer_cast<const Text>(pChildren[0]);
    ASSERT_NE(textNode, nullptr);
    EXPECT_EQ(textNode->getContent(), "Paragraph");
}

// 测试：解析自闭合标签
TEST_F(HTMLParserPluginTests, ParseSelfClosingTag) {
    HTMLParserPlugin parser;
    auto document = parser.parse("<br/>");
    
    ASSERT_NE(document, nullptr);
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->getTagName(), "br");
    EXPECT_TRUE(root->getChildren().empty());
}

// 测试：解析 HTML 实体转义
TEST_F(HTMLParserPluginTests, ParseHTMLEntities) {
    HTMLParserPlugin parser;
    auto document = parser.parse("<div>&lt;div&gt;&amp;&quot;test&quot;</div>");
    
    ASSERT_NE(document, nullptr);
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    
    auto children = root->getChildren();
    ASSERT_EQ(children.size(), 1);
    
    auto textNode = std::dynamic_pointer_cast<const Text>(children[0]);
    ASSERT_NE(textNode, nullptr);
    EXPECT_EQ(textNode->getContent(), "<div>&\"test\"");
}

// 测试：解析多个同级标签
TEST_F(HTMLParserPluginTests, ParseMultipleSiblingTags) {
    HTMLParserPlugin parser;
    auto document = parser.parse("<div>First</div><div>Second</div>");
    
    ASSERT_NE(document, nullptr);
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    
    // 应该有两个 div 作为根的子节点
    auto children = root->getChildren();
    ASSERT_GE(children.size(), 1);
}

// 测试：解析带单引号属性的标签
TEST_F(HTMLParserPluginTests, ParseTagWithSingleQuoteAttributes) {
    HTMLParserPlugin parser;
    auto document = parser.parse(R"(<div class='test' id='123'>Content</div>)");
    
    ASSERT_NE(document, nullptr);
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    
    auto attributes = root->getAttributes();
    ASSERT_EQ(attributes.size(), 2);
    EXPECT_EQ(attributes[0].getName(), "class");
    EXPECT_EQ(attributes[0].getValue(), "test");
    EXPECT_EQ(attributes[1].getName(), "id");
    EXPECT_EQ(attributes[1].getValue(), "123");
}

// 测试：解析复杂嵌套结构
TEST_F(HTMLParserPluginTests, ParseComplexNestedStructure) {
    HTMLParserPlugin parser;
    auto document = parser.parse(
        "<html><head><title>Test</title></head><body><div><p>Content</p></div></body></html>"
    );
    
    ASSERT_NE(document, nullptr);
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->getTagName(), "html");
}

// 测试：解析选项（ignore_whitespace）
TEST_F(HTMLParserPluginTests, ParseWithOptions) {
    HTMLParserPlugin parser;
    
    // 测试忽略空白字符
    std::map<std::string, std::string> options;
    options["ignore_whitespace"] = "true";
    
    auto document = parser.parse("<div>  \n  Content  \n  </div>", options);
    ASSERT_NE(document, nullptr);
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    
    auto children = root->getChildren();
    if (!children.empty()) {
        auto textNode = std::dynamic_pointer_cast<const Text>(children[0]);
        if (textNode != nullptr) {
            // 空白字符应该被忽略或修剪
            std::string content = textNode->getContent();
            EXPECT_NE(content.find("Content"), std::string::npos);
        }
    }
}

// 测试：解析大小写不敏感
TEST_F(HTMLParserPluginTests, ParseCaseInsensitive) {
    HTMLParserPlugin parser;
    auto document = parser.parse("<DIV>Content</DIV>");
    
    ASSERT_NE(document, nullptr);
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    // 标签名应该被转换为小写（默认配置）
    EXPECT_EQ(root->getTagName(), "div");
}

// 测试：解析带空格的属性值
TEST_F(HTMLParserPluginTests, ParseAttributeWithSpaces) {
    HTMLParserPlugin parser;
    auto document = parser.parse(R"(<div class="test class name">Content</div>)");
    
    ASSERT_NE(document, nullptr);
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    
    auto attributes = root->getAttributes();
    ASSERT_EQ(attributes.size(), 1);
    EXPECT_EQ(attributes[0].getName(), "class");
    EXPECT_EQ(attributes[0].getValue(), "test class name");
}

// 测试：解析多个属性
TEST_F(HTMLParserPluginTests, ParseMultipleAttributes) {
    HTMLParserPlugin parser;
    auto document = parser.parse(
        R"(<div class="container" id="main" data-value="123">Content</div>)"
    );
    
    ASSERT_NE(document, nullptr);
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    
    auto attributes = root->getAttributes();
    ASSERT_EQ(attributes.size(), 3);
}

// 测试：解析文本和标签混合
TEST_F(HTMLParserPluginTests, ParseMixedTextAndTags) {
    HTMLParserPlugin parser;
    auto document = parser.parse("<div>Text before <span>span</span> text after</div>");
    
    ASSERT_NE(document, nullptr);
    auto root = document->getRoot();
    ASSERT_NE(root, nullptr);
    
    auto children = root->getChildren();
    ASSERT_GE(children.size(), 1);
}

// 测试：解析支持的格式
TEST_F(HTMLParserPluginTests, SupportedFormats) {
    HTMLParserPlugin parser;
    auto formats = parser.supportedFormats();
    
    ASSERT_EQ(formats.size(), 3);
    EXPECT_EQ(formats[0], "html");
    EXPECT_EQ(formats[1], "htm");
    EXPECT_EQ(formats[2], "xhtml");
}

// 测试：插件名称和版本
TEST_F(HTMLParserPluginTests, PluginInfo) {
    HTMLParserPlugin parser;
    
    EXPECT_EQ(parser.name(), "html");
    EXPECT_EQ(parser.version(), "1.0.0");
    EXPECT_FALSE(parser.description().empty());
}

