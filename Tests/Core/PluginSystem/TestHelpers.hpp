/**
 * @file TestHelpers.hpp
 * @brief 测试辅助类（Mock 插件）
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#ifndef MARKUP_PARSER_TESTS_TEST_HELPERS_HPP
#define MARKUP_PARSER_TESTS_TEST_HELPERS_HPP

#include "markup_parser/plugin/ParserPlugin.hpp"
#include "markup_parser/plugin/SerializerPlugin.hpp"
#include "markup_parser/plugin/TagHandlerPlugin.hpp"
#include "markup_parser/core/Document.hpp"
#include "markup_parser/core/Element.hpp"
#include "markup_parser/core/Text.hpp"
#include <string>
#include <vector>
#include <map>

namespace markup_parser::tests {

// Mock 解析器插件
class MockParserPlugin : public plugin::ParserPlugin {
public:
    explicit MockParserPlugin(const std::string& name, const std::vector<std::string>& formats)
        : name_(name)
        , formats_(formats)
    {}

    std::string name() const override {
        return name_;
    }

    std::vector<std::string> supportedFormats() const override {
        return formats_;
    }

    std::unique_ptr<core::Document> parse(
        const std::string& input,
        const std::map<std::string, std::string>& options = {}
    ) override {
        (void)options;
        // 创建一个简单的文档
        auto root = std::make_shared<core::Element>("root");
        auto text = std::make_shared<core::Text>(input);
        root = root->appendChild(text);
        return std::make_unique<core::Document>(root);
    }

private:
    std::string name_;
    std::vector<std::string> formats_;
};

// Mock 序列化器插件
class MockSerializerPlugin : public plugin::SerializerPlugin {
public:
    explicit MockSerializerPlugin(const std::string& name, const std::string& format)
        : name_(name)
        , format_(format)
    {}

    std::string name() const override {
        return name_;
    }

    std::string outputFormat() const override {
        return format_;
    }

    std::string serialize(
        const core::Document& document,
        const std::map<std::string, std::string>& options = {}
    ) override {
        (void)options;
        (void)document;
        return "serialized";
    }

private:
    std::string name_;
    std::string format_;
};

// Mock 标签处理器插件
class MockTagHandlerPlugin : public plugin::TagHandlerPlugin {
public:
    explicit MockTagHandlerPlugin(
        const std::string& name,
        const std::vector<std::string>& tags,
        int priority = 0
    )
        : name_(name)
        , tags_(tags)
        , priority_(priority)
    {}

    std::string name() const override {
        return name_;
    }

    std::vector<std::string> supportedTags() const override {
        return tags_;
    }

    int priority() const override {
        return priority_;
    }

private:
    std::string name_;
    std::vector<std::string> tags_;
    int priority_;
};

} // namespace markup_parser::tests

#endif // MARKUP_PARSER_TESTS_TEST_HELPERS_HPP

