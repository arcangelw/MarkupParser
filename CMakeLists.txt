cmake_minimum_required(VERSION 3.15)
project(MarkupParser VERSION 1.0.0 LANGUAGES CXX)

# C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 编译选项
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# 输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 包含目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/DocumentModel/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/PluginSystem/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/Config/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/Threading/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/HTMLParser/include
)

# 核心库：Document Model
add_library(markup_parser_core
    Core/DocumentModel/src/Node.cpp
    Core/DocumentModel/src/Element.cpp
    Core/DocumentModel/src/Text.cpp
    Core/DocumentModel/src/Document.cpp
    Core/DocumentModel/src/Attribute.cpp
    Core/DocumentModel/src/Style.cpp
    Core/DocumentModel/src/Serialization.cpp
    Core/DocumentModel/src/JSONSerializer.cpp
)

target_include_directories(markup_parser_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/DocumentModel/include
)

# 配置系统库
add_library(markup_parser_config
    Core/Config/src/ConfigManager.cpp
    Core/Config/src/ConfigParser.cpp
)

target_include_directories(markup_parser_config PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/Config/include
)

target_link_libraries(markup_parser_config PUBLIC markup_parser_core)

# 线程安全工具库（待实现）
# add_library(markup_parser_threading
#     Core/Threading/src/ThreadSafe.cpp
#     Core/Threading/src/ThreadLocal.cpp
# )

# 插件系统库
add_library(markup_parser_plugin_system
    Core/PluginSystem/src/PluginRegistry.cpp
    Core/PluginSystem/src/ParserPlugin.cpp
    Core/PluginSystem/src/SerializerPlugin.cpp
    Core/PluginSystem/src/TagHandlerPlugin.cpp
)

target_include_directories(markup_parser_plugin_system PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/PluginSystem/include
)

target_link_libraries(markup_parser_plugin_system PUBLIC
    markup_parser_core
)

# 查找 libxml2 库
find_package(LibXml2 REQUIRED)

# HTML 解析器插件库（基于 libxml2 SAX）
add_library(markup_parser_html_parser
    Core/HTMLParser/src/HTMLParserPlugin.cpp
)

target_include_directories(markup_parser_html_parser PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/HTMLParser/include
    ${LIBXML2_INCLUDE_DIR}
)

target_link_libraries(markup_parser_html_parser PUBLIC
    markup_parser_core
    markup_parser_config
    markup_parser_plugin_system
    LibXml2::LibXml2
)

# 测试框架（Google Test）
enable_testing()

# 查找 Google Test
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    FetchContent_MakeAvailable(googletest)
endif()

# Document Model 测试
add_executable(test_document_model
    Tests/Core/DocumentModel/DocumentTests.cpp
    Tests/Core/DocumentModel/ElementTests.cpp
    Tests/Core/DocumentModel/TextTests.cpp
    Tests/Core/DocumentModel/NodeTests.cpp
    Tests/Core/DocumentModel/AttributeTests.cpp
    Tests/Core/DocumentModel/StyleTests.cpp
    Tests/Core/DocumentModel/SerializationTests.cpp
)

target_link_libraries(test_document_model
    markup_parser_core
    GTest::gtest
    GTest::gtest_main
)

add_test(NAME DocumentModelTests COMMAND test_document_model)

# 插件系统测试
add_executable(test_plugin_system
    Tests/Core/PluginSystem/PluginRegistryTests.cpp
    Tests/Core/PluginSystem/ParserPluginTests.cpp
    Tests/Core/PluginSystem/SerializerPluginTests.cpp
    Tests/Core/PluginSystem/TagHandlerPluginTests.cpp
)

target_link_libraries(test_plugin_system
    markup_parser_core
    markup_parser_plugin_system
    GTest::gtest
    GTest::gtest_main
)

add_test(NAME PluginSystemTests COMMAND test_plugin_system)

# 配置系统测试
add_executable(test_config
    Tests/Core/Config/ConfigManagerTests.cpp
)

target_link_libraries(test_config
    markup_parser_core
    markup_parser_config
    GTest::gtest
    GTest::gtest_main
)

add_test(NAME ConfigTests COMMAND test_config)

# HTML 解析器测试
add_executable(test_html_parser
    Tests/Core/HTMLParser/HTMLParserPluginTests.cpp
)

target_link_libraries(test_html_parser
    markup_parser_core
    markup_parser_config
    markup_parser_plugin_system
    markup_parser_html_parser
    GTest::gtest
    GTest::gtest_main
)

add_test(NAME HTMLParserTests COMMAND test_html_parser)

# 安装规则
install(TARGETS 
    markup_parser_core
    DESTINATION lib
)

install(DIRECTORY Core/DocumentModel/include/
    DESTINATION include/markup_parser/core
)

install(DIRECTORY Core/PluginSystem/include/
    DESTINATION include/markup_parser/plugin
)

install(DIRECTORY Core/Config/include/
    DESTINATION include/markup_parser/config
)

install(DIRECTORY Core/Threading/include/
    DESTINATION include/markup_parser/threading
)

install(DIRECTORY Core/HTMLParser/include/
    DESTINATION include/markup_parser/parsing
)

