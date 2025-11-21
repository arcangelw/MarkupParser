/**
 * @file HTMLParserPlugin.cpp
 * @brief HTML 解析器插件实现（基于 libxml2 SAX，最简设计）
 * @author 夜随风雨(arcangelw)
 * @date 2025
 */

#include "markup_parser/parsing/HTMLParserPlugin.hpp"
#include <libxml/HTMLparser.h>
#include <algorithm>
#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <sstream>
#include <iostream>

namespace markup_parser::parsing {

// ========== 构造函数和基本方法 ==========

HTMLParserPlugin::HTMLParserPlugin() = default;

std::string HTMLParserPlugin::name() const {
    return "html";
}

std::vector<std::string> HTMLParserPlugin::supportedFormats() const {
    return {"html", "htm", "xhtml"};
}

std::string HTMLParserPlugin::version() const {
    return "1.0.0";
}

std::string HTMLParserPlugin::description() const {
    return "HTML parser plugin based on libxml2 SAX parser";
}

// ========== 解析入口 ==========

std::unique_ptr<core::Document> HTMLParserPlugin::parse(
    const std::string& input,
    const std::map<std::string, std::string>& options
) {
    ParseOptions parseOptions = loadParseOptions(options);
    return parseHTML(input, parseOptions);
}

HTMLParserPlugin::ParseOptions HTMLParserPlugin::loadParseOptions(
    const std::map<std::string, std::string>& options
) const {
    auto& config = config::ConfigManager::instance();
    
    ParseOptions parseOptions;
    
    // 从配置系统或用户选项加载
    std::string recoverStr = options.count("recover") > 0 
        ? options.at("recover")
        : config.getString("parser.html.recover", "true");
    parseOptions.recover = (recoverStr == "true" || recoverStr == "1");
    
    std::string ignoreWhitespaceStr = options.count("ignore_whitespace") > 0
        ? options.at("ignore_whitespace")
        : config.getString("parser.html.ignore_whitespace", "true");
    parseOptions.ignoreWhitespace = (ignoreWhitespaceStr == "true" || ignoreWhitespaceStr == "1");
    
    std::string caseSensitiveStr = options.count("case_sensitive") > 0
        ? options.at("case_sensitive")
        : config.getString("parser.html.case_sensitive", "false");
    parseOptions.caseSensitive = (caseSensitiveStr == "true" || caseSensitiveStr == "1");
    
    return parseOptions;
}

// ========== 核心解析实现（最简设计） ==========

std::unique_ptr<core::Document> HTMLParserPlugin::parseHTML(
    const std::string& html,
    const ParseOptions& parseOptions
) {
    // 初始化解析上下文
    ParseContext context;
    auto& config = config::ConfigManager::instance();
    std::string tempRootTag = config.getString("parser.html.temp_root_tag", "__root__");
    context.tempRoot = std::make_shared<core::Element>(tempRootTag);
    context.elementStack.push(context.tempRoot);
    context.ignoreWhitespace = parseOptions.ignoreWhitespace;
    context.caseSensitive = parseOptions.caseSensitive;
    context.registry = &plugin::PluginRegistry::instance();  // 在解析前设置，避免在回调中访问单例
    
    // 准备自闭合标签集合（避免在SAX回调中访问配置）
    std::string selfClosingTags = config.getString(
        "parser.html.self_closing_tags",
        "br,hr,img,input,meta,link,area,base,col,embed,source,track,wbr"
    );
    std::istringstream iss(selfClosingTags);
    std::string tag;
    auto trimTag = [](const std::string& str) -> std::string {
        size_t start = str.find_first_not_of(" \t\n\r");
        if (start == std::string::npos) return "";
        size_t end = str.find_last_not_of(" \t\n\r");
        return str.substr(start, end - start + 1);
    };
    while (std::getline(iss, tag, ',')) {
        std::string trimmed = trimTag(tag);
        if (!trimmed.empty()) {
            if (!context.caseSensitive) {
                std::transform(trimmed.begin(), trimmed.end(), trimmed.begin(), ::tolower);
            }
            context.selfClosingTags.insert(trimmed);
        }
    }

    // 设置 SAX 处理器
    htmlSAXHandler saxHandler;
    std::memset(&saxHandler, 0, sizeof(htmlSAXHandler));
    saxHandler.startElement = onStartElement;
    saxHandler.endElement = onEndElement;
    saxHandler.characters = onCharacters;
    saxHandler.cdataBlock = onCDataBlock;
    saxHandler.comment = onComment;
    saxHandler.error = onError;
    saxHandler.warning = onWarning;

    // 构建解析选项
    int options = 0;
    if (parseOptions.recover) {
        options |= HTML_PARSE_RECOVER;
    }
    options |= HTML_PARSE_NOERROR | HTML_PARSE_NOWARNING | HTML_PARSE_NONET;

    // 创建解析上下文（最简方法：htmlCreateMemoryParserCtxt）
    htmlParserCtxtPtr ctxt = htmlCreateMemoryParserCtxt(html.c_str(), static_cast<int>(html.length()));
    if (ctxt == nullptr) {
        return nullptr;
    }

    // 设置 SAX 处理器和选项
    ctxt->sax = &saxHandler;
    ctxt->userData = &context;
    ctxt->options = options;

    // 执行解析（使用 RAII 确保资源释放）
    htmlParseDocument(ctxt);

    // 处理剩余文本（在释放前）
    flushCurrentText(context);

    // 保存数据（在释放前）
    // 注意：context.tempRoot 已经在每次 appendChild 时同步更新了
    bool hasError = context.hasError;
    std::cerr << "[DEBUG] Before saving data, hasError=" << hasError << std::endl;
    std::shared_ptr<core::Element> tempRoot = context.tempRoot;
    std::cerr << "[DEBUG] tempRoot tag=" << tempRoot->getTagName() << ", children=" << tempRoot->getChildren().size() << std::endl;
    
    // 释放资源（确保即使有异常也会释放）
    std::cerr << "[DEBUG] Freeing parser context" << std::endl;
    htmlFreeParserCtxt(ctxt);
    std::cerr << "[DEBUG] Parser context freed" << std::endl;

    // 处理错误
    if (hasError) {
        return std::make_unique<core::Document>();
    }

    // 提取结果（从最新的 tempRoot）
    auto children = tempRoot->getChildren();
    std::cerr << "[DEBUG] Final tempRoot children count=" << children.size() << std::endl;
    if (!children.empty()) {
        auto firstChild = std::dynamic_pointer_cast<const core::Element>(children[0]);
        if (firstChild) {
            std::cerr << "[DEBUG] First child tag=" << firstChild->getTagName() << std::endl;
        }
    }

    // 提取实际内容（跳过 libxml2 自动添加的 html/body 标签）
    return extractDocument(children, config);
}

// ========== SAX 回调函数 ==========

void HTMLParserPlugin::onStartElement(void* ctx, const xmlChar* name, const xmlChar** attrs) {
    auto* context = static_cast<ParseContext*>(ctx);
    if (!context || !name) {
        std::cerr << "[DEBUG] onStartElement: invalid context or name" << std::endl;
        return;
    }
    std::cerr << "[DEBUG] onStartElement: " << name << ", stack size=" << context->elementStack.size() << std::endl;

    // 处理文本（内联实现，避免创建实例）
    if (!context->currentText.empty()) {
        std::string text = context->currentText;
        context->currentText.clear();
        // 简单的trim实现
        auto trimText = [](const std::string& str) -> std::string {
            size_t start = str.find_first_not_of(" \t\n\r");
            if (start == std::string::npos) return "";
            size_t end = str.find_last_not_of(" \t\n\r");
            return str.substr(start, end - start + 1);
        };
        if (!context->ignoreWhitespace || !trimText(text).empty()) {
            auto textNode = std::make_shared<core::Text>(context->ignoreWhitespace ? trimText(text) : text);
            if (!context->elementStack.empty()) {
                auto oldParent = context->elementStack.top();
                auto newParent = oldParent->appendChild(textNode);
                context->elementStack.pop();
                context->elementStack.push(newParent);
                
                // 如果更新的是 tempRoot，同步更新 context.tempRoot 引用
                if (oldParent == context->tempRoot) {
                    context->tempRoot = newParent;
                }
            }
        }
    }

    // 创建元素
    std::string tagName(reinterpret_cast<const char*>(name));
    if (!context->caseSensitive) {
        std::transform(tagName.begin(), tagName.end(), tagName.begin(), ::tolower);
    }

    // 解析属性
    std::vector<core::Attribute> attributes;
    if (attrs) {
        for (int i = 0; attrs[i] != nullptr; i += 2) {
            std::string attrName(reinterpret_cast<const char*>(attrs[i]));
            // 布尔属性：如果 attrs[i+1] 为 nullptr，使用空字符串（符合 HTML 标准）
            std::string attrValue = (attrs[i + 1] != nullptr) 
                ? std::string(reinterpret_cast<const char*>(attrs[i + 1]))
                : "";
            attributes.emplace_back(attrName, attrValue);
        }
    }

    // 查找标签处理器（使用预设置的 registry 指针，避免访问单例）
    std::shared_ptr<core::Element> element;
    if (context->registry) {
        auto handlers = context->registry->findTagHandlers(tagName);
        element = (!handlers.empty())
            ? handlers[0]->handleStartTag(tagName, attributes)
            : std::make_shared<core::Element>(tagName, attributes);
    } else {
        element = std::make_shared<core::Element>(tagName, attributes);
    }

    // 添加到栈顶元素
    if (!context->elementStack.empty()) {
        auto oldParent = context->elementStack.top();
        std::cerr << "[DEBUG] onStartElement: oldParent tag=" << oldParent->getTagName() 
                  << ", children=" << oldParent->getChildren().size() << std::endl;
        auto newParent = oldParent->appendChild(element);
        context->elementStack.pop();
        context->elementStack.push(newParent);
        std::cerr << "[DEBUG] onStartElement: newParent tag=" << newParent->getTagName() 
                  << ", children=" << newParent->getChildren().size() << std::endl;
        
        // 如果更新的是 tempRoot，同步更新 context.tempRoot 引用
        if (oldParent == context->tempRoot) {
            std::cerr << "[DEBUG] onStartElement: updating tempRoot" << std::endl;
            context->tempRoot = newParent;
        }
    } else {
        std::cerr << "[DEBUG] onStartElement: elementStack is empty!" << std::endl;
    }

    // 检查自闭合标签（使用预准备的集合）
    bool isSelfClosing = context->selfClosingTags.find(tagName) != context->selfClosingTags.end();

    // 推入栈（非自闭合标签）
    if (!isSelfClosing) {
        context->elementStack.push(element);
    }
}

void HTMLParserPlugin::onEndElement(void* ctx, const xmlChar* name) {
    auto* context = static_cast<ParseContext*>(ctx);
    if (!context || !name) {
        std::cerr << "[DEBUG] onEndElement: invalid context or name" << std::endl;
        return;
    }
    std::cerr << "[DEBUG] onEndElement: " << name << ", stack size=" << context->elementStack.size() << std::endl;

    // 简单的trim lambda
    auto trimText = [](const std::string& str) -> std::string {
        size_t start = str.find_first_not_of(" \t\n\r");
        if (start == std::string::npos) return "";
        size_t end = str.find_last_not_of(" \t\n\r");
        return str.substr(start, end - start + 1);
    };

    // 处理文本（内联实现）
    if (!context->currentText.empty()) {
        std::string text = context->currentText;
        context->currentText.clear();
        if (!context->ignoreWhitespace || !trimText(text).empty()) {
            auto textNode = std::make_shared<core::Text>(context->ignoreWhitespace ? trimText(text) : text);
            if (!context->elementStack.empty()) {
                auto oldParent = context->elementStack.top();
                auto newParent = oldParent->appendChild(textNode);
                context->elementStack.pop();
                context->elementStack.push(newParent);
                
                // 如果更新的是 tempRoot，同步更新 context.tempRoot 引用
                if (oldParent == context->tempRoot) {
                    context->tempRoot = newParent;
                }
            }
        }
    }

    // 弹出匹配的元素
    std::string tagName(reinterpret_cast<const char*>(name));
    if (!context->caseSensitive) {
        std::transform(tagName.begin(), tagName.end(), tagName.begin(), ::tolower);
    }

    // 从栈中弹出匹配的元素
    std::stack<std::shared_ptr<core::Element>> tempStack;
    while (!context->elementStack.empty()) {
        auto element = context->elementStack.top();
        context->elementStack.pop();
        
        if (element->getTagName() == tagName) {
            // 找到匹配，处理标签处理器（使用预设置的 registry 指针）
            if (context->registry) {
                auto handlers = context->registry->findTagHandlers(tagName);
                if (!handlers.empty()) {
                    // 转换为非 const（标签处理器可能需要修改元素）
                    std::shared_ptr<core::Element> mutableElement = 
                        std::const_pointer_cast<core::Element>(element);
                    handlers[0]->handleEndTag(tagName, mutableElement);
                }
            }
            break;
        }
        tempStack.push(element);
    }

    // 恢复栈
    while (!tempStack.empty()) {
        context->elementStack.push(tempStack.top());
        tempStack.pop();
    }
}

void HTMLParserPlugin::onCharacters(void* ctx, const xmlChar* chars, int length) {
    auto* context = static_cast<ParseContext*>(ctx);
    if (!context || !chars || length <= 0) return;

    std::string text(reinterpret_cast<const char*>(chars), static_cast<size_t>(length));
    context->currentText.append(text);
    std::cerr << "[DEBUG] onCharacters: length=" << length << ", text=[" << text << "]" << std::endl;
}

void HTMLParserPlugin::onCDataBlock(void* ctx, const xmlChar* cdata, int length) {
    auto* context = static_cast<ParseContext*>(ctx);
    if (!context || !cdata || length <= 0) return;

    context->currentText.append(reinterpret_cast<const char*>(cdata), static_cast<size_t>(length));
}

void HTMLParserPlugin::onComment(void* ctx, const xmlChar* comment) {
    // 注释默认忽略
    (void)ctx;
    (void)comment;
}

void HTMLParserPlugin::onError(void* ctx, const char* format, ...) {
    auto* context = static_cast<ParseContext*>(ctx);
    if (!context || !format) return;

    va_list args;
    va_start(args, format);
    char buffer[1024];
    std::vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    context->hasError = true;
    context->errorMessage = buffer;
}

void HTMLParserPlugin::onWarning(void* ctx, const char* format, ...) {
    // 警告默认忽略
    (void)ctx;
    (void)format;
}

// ========== 辅助方法 ==========

std::vector<core::Attribute> HTMLParserPlugin::parseAttributes(const xmlChar** attrs) const {
    std::vector<core::Attribute> attributes;
    if (!attrs) return attributes;

    for (int i = 0; attrs[i] != nullptr; i += 2) {
        std::string name(reinterpret_cast<const char*>(attrs[i]));
        std::string value = (attrs[i + 1] != nullptr) 
            ? std::string(reinterpret_cast<const char*>(attrs[i + 1]))
            : name; // 布尔属性
        attributes.emplace_back(name, value);
    }

    return attributes;
}

std::shared_ptr<core::Element> HTMLParserPlugin::handleStartTag(
    const std::string& tagName,
    const std::vector<core::Attribute>& attributes
) const {
    // 查找标签处理器
    auto& registry = plugin::PluginRegistry::instance();
    auto handlers = registry.findTagHandlers(tagName);
    
    if (!handlers.empty()) {
        return handlers[0]->handleStartTag(tagName, attributes);
    }

    // 默认创建标准元素
    return std::make_shared<core::Element>(tagName, attributes);
}

bool HTMLParserPlugin::isSelfClosingTag(const std::string& tagName) const {
    auto& config = config::ConfigManager::instance();
    std::string selfClosingTags = config.getString(
        "parser.html.self_closing_tags",
        "br,hr,img,input,meta,link,area,base,col,embed,source,track,wbr"
    );

    std::istringstream iss(selfClosingTags);
    std::string tag;
    while (std::getline(iss, tag, ',')) {
        std::string trimmed = trim(tag);
        if (trimmed == tagName) {
            return true;
        }
    }
    return false;
}

std::string HTMLParserPlugin::normalizeTagName(const std::string& tagName, bool caseSensitive) const {
    if (caseSensitive) {
        return tagName;
    }
    std::string result = tagName;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

void HTMLParserPlugin::flushCurrentText(ParseContext& context) const {
    if (context.currentText.empty()) return;

    std::string text = context.currentText;
    context.currentText.clear();

    // 处理空白字符
    if (context.ignoreWhitespace) {
        text = trim(text);
        if (text.empty()) return;
    }

    // 创建文本节点
    auto textNode = std::make_shared<core::Text>(text);

    // 添加到栈顶元素
    if (!context.elementStack.empty()) {
        auto newParent = context.elementStack.top()->appendChild(textNode);
        context.elementStack.pop();
        context.elementStack.push(newParent);
    }
}

std::string HTMLParserPlugin::trim(const std::string& str) const {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

bool HTMLParserPlugin::isWhitespace(char c) const {
    return std::isspace(static_cast<unsigned char>(c));
}

// ========== 文档提取（处理 libxml2 自动添加的 html/body 标签） ==========

std::unique_ptr<core::Document> HTMLParserPlugin::extractDocument(
    const std::vector<std::shared_ptr<const core::Node>>& children,
    config::ConfigManager& config
) const {
    if (children.empty()) {
        return std::make_unique<core::Document>();
    }

    // 如果只有一个子节点，检查是否是 html 或 body
    if (children.size() == 1) {
        auto firstChild = std::dynamic_pointer_cast<const core::Element>(children[0]);
        if (firstChild) {
            std::string tagName = firstChild->getTagName();
            
            // html -> body -> content
            if (tagName == "html") {
                auto htmlChildren = firstChild->getChildren();
                if (htmlChildren.size() == 1) {
                    auto bodyElement = std::dynamic_pointer_cast<const core::Element>(htmlChildren[0]);
                    if (bodyElement && bodyElement->getTagName() == "body") {
                        auto bodyChildren = bodyElement->getChildren();
                        if (bodyChildren.size() == 1) {
                            auto root = std::dynamic_pointer_cast<const core::Element>(bodyChildren[0]);
                            if (root) {
                                return std::make_unique<core::Document>(root);
                            }
                        } else if (bodyChildren.size() > 1) {
                            // 多个根元素，使用 body 作为包装
                            return std::make_unique<core::Document>(bodyElement);
                        }
                    }
                }
            }
            // body -> content
            else if (tagName == "body") {
                auto bodyChildren = firstChild->getChildren();
                if (bodyChildren.size() == 1) {
                    auto root = std::dynamic_pointer_cast<const core::Element>(bodyChildren[0]);
                    if (root) {
                        return std::make_unique<core::Document>(root);
                    }
                } else if (bodyChildren.size() > 1) {
                    return std::make_unique<core::Document>(firstChild);
                }
            }
            // 其他情况，直接使用
            else {
                return std::make_unique<core::Document>(firstChild);
            }
        }
    }

    // 多个根元素，创建包装
    std::string wrapperTag = config.getString("parser.html.wrapper_tag", "body");
    auto wrapper = std::make_shared<core::Element>(wrapperTag);
    for (const auto& child : children) {
        wrapper = wrapper->appendChild(child);
    }
    return std::make_unique<core::Document>(wrapper);
}

} // namespace markup_parser::parsing
