# MarkupParser 开发规范文档

## 📋 文档概述

本文档定义了 MarkupParser 项目的开发规范，包括开发流程、文档更新要求、单元测试规范等。

**核心原则**：
- 每个功能模块完成时，必须更新文档
- 必须补充完善的单元测试覆盖
- **所有测试必须运行通过才能继续下一个模块开发** ⭐⭐
- 所有测试必须通过才能合并代码
- **Swift Concurrency 支持**：所有异步 API 必须支持 Swift Concurrency ⭐

**版本**: 1.0.0  
**日期**: 2025  
**作者**: 夜随风雨(arcangelw)

---

## 目录

1. [开发流程规范](#1-开发流程规范)
2. [文档更新要求](#2-文档更新要求)
3. [单元测试规范](#3-单元测试规范)
4. [测试覆盖率要求](#4-测试覆盖率要求)
5. [代码审查清单](#5-代码审查清单)
6. [模块完成检查清单](#6-模块完成检查清单)

---

## 1. 开发流程规范

### 1.1 开发流程

```
1. 需求分析
   ↓
2. 设计文档更新（如需要）
   ↓
3. 代码实现
   ↓
4. 单元测试编写
   ↓
5. 测试通过验证
   ↓
6. 文档更新（必须）
   ↓
7. 代码审查
   ↓
8. 合并代码
```

### 1.2 分支管理

- **main**: 主分支，只接受通过所有测试的代码
- **develop**: 开发分支
- **feature/xxx**: 功能分支
- **fix/xxx**: 修复分支

### 1.3 提交规范

提交信息格式：
```
<type>(<scope>): <subject>

<body>

<footer>
```

类型（type）：
- `feat`: 新功能
- `fix`: 修复
- `docs`: 文档更新
- `test`: 测试相关
- `refactor`: 重构
- `perf`: 性能优化

示例：
```
feat(core): 实现 Document Model 核心数据结构

- 实现 Node、Element、Text 类
- 实现不可变设计
- 添加单元测试

Closes #123
```

---

## 2. 文档更新要求

### 2.1 文档更新时机

**每个功能模块节点完成时，必须更新以下文档**：

1. **核心实现文档** (`CORE_ARCHITECTURE.md`)
   - 新增功能模块的设计说明
   - API 接口文档
   - 使用示例

2. **平台实现文档** (`PLATFORM_SWIFT.md`)（如涉及 Swift 层）
   - Swift API 设计
   - 桥接层实现
   - 使用示例

3. **主架构文档** (`ARCHITECTURE.md`)
   - 更新架构图（如需要）
   - 更新实施计划状态
   - 更新相关章节

4. **README.md**
   - 更新功能列表
   - 更新使用示例
   - 更新快速开始指南

### 2.2 文档更新内容

#### 2.2.1 设计文档更新

每个模块完成时，必须包含：

1. **接口设计**
   ```cpp
   // 必须包含完整的接口定义
   class MyPlugin {
   public:
       // 所有公共方法必须有文档注释
       /// 功能描述
       /// @param param 参数说明
       /// @return 返回值说明
       void method(int param);
   };
   ```

2. **使用示例**
   ```cpp
   // 必须提供使用示例
   auto plugin = std::make_unique<MyPlugin>();
   plugin->method(42);
   ```

3. **配置说明**
   ```json
   // 如果涉及配置，必须提供配置示例
   {
     "my_plugin": {
       "option": "value"
     }
   }
   ```

#### 2.2.2 实施计划更新

在 `ARCHITECTURE.md` 或 `CORE_ARCHITECTURE.md` 中：

1. 标记已完成阶段为 ✅
2. 更新当前阶段为 ⭐
3. 记录完成日期和版本

示例：
```markdown
### 阶段一：Document Model（C++）✅ 已完成 (2025-01-15)
1. ✅ 实现核心数据结构（Node, Element, Text, Document）
2. ✅ 实现树操作（不可变设计）
3. ✅ 实现序列化/反序列化
4. ✅ 实现配置系统（禁止硬编码）
5. ✅ 单元测试（覆盖率 95%）

### 阶段二：插件系统框架（C++）⭐ 当前阶段
1. ✅ 设计插件接口
2. 🔄 实现插件注册表（进行中）
3. ⏳ 实现插件加载/卸载机制
```

### 2.3 文档更新检查清单

- [ ] 更新了相关设计文档
- [ ] 添加了接口文档注释
- [ ] 提供了使用示例
- [ ] 更新了实施计划状态
- [ ] 更新了 README.md（如需要）
- [ ] 文档格式正确，无拼写错误

---

## 3. 单元测试规范

### 3.1 测试文件组织

```
Tests/
├── Core/
│   ├── DocumentModel/
│   │   ├── DocumentTests.cpp
│   │   ├── ElementTests.cpp
│   │   └── TextTests.cpp
│   ├── PluginSystem/
│   │   └── PluginRegistryTests.cpp
│   └── Parsing/
│       └── HTMLParserTests.cpp
└── Swift/
    └── MarkupParserTests.swift
```

### 3.2 测试框架

- **C++**: 使用 Google Test (gtest)
- **Swift**: 使用 XCTest

### 3.3 测试编写规范

#### 3.3.1 C++ 测试示例

```cpp
// Tests/Core/DocumentModel/DocumentTests.cpp
#include <gtest/gtest.h>
#include "Core/DocumentModel/Document.hpp"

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

TEST_F(DocumentTests, CreateEmptyDocument) {
    // Arrange
    auto doc = std::make_unique<Document>();
    
    // Act & Assert
    ASSERT_NE(doc, nullptr);
    ASSERT_EQ(doc->getRoot(), nullptr);
}

TEST_F(DocumentTests, AppendChild) {
    // Arrange
    auto doc = std::make_unique<Document>();
    auto element = std::make_shared<Element>("div");
    
    // Act
    auto newDoc = doc->appendChild(element);
    
    // Assert
    ASSERT_NE(newDoc, nullptr);
    ASSERT_NE(newDoc->getRoot(), nullptr);
    ASSERT_EQ(newDoc->getRoot()->getTagName(), "div");
}

TEST_F(DocumentTests, Immutability) {
    // Arrange
    auto doc = std::make_unique<Document>();
    auto element = std::make_shared<Element>("div");
    
    // Act
    auto newDoc = doc->appendChild(element);
    
    // Assert: 原文档不应被修改
    ASSERT_EQ(doc->getRoot(), nullptr);
}

} // namespace markup_parser::core::tests
```

#### 3.3.2 Swift 测试示例

```swift
// Tests/Swift/MarkupParserTests.swift
import XCTest
@testable import MarkupParser

final class MarkupParserTests: XCTestCase {
    var parser: MarkupParser!
    
    override func setUp() {
        super.setUp()
        parser = MarkupParser()
    }
    
    override func tearDown() {
        parser = nil
        super.tearDown()
    }
    
    func testRenderHTML() throws {
        // Arrange
        let html = "<p>Hello, World!</p>"
        
        // Act
        let attributedString = try parser.renderHTML(html)
        
        // Assert
        XCTAssertNotNil(attributedString)
        XCTAssertEqual(attributedString.string, "Hello, World!")
    }
    
    func testConvertHTMLToMarkdown() throws {
        // Arrange
        let html = "<h1>Title</h1>"
        
        // Act
        let markdown = try parser.convertHTMLToMarkdown(html)
        
        // Assert
        XCTAssertEqual(markdown, "# Title\n")
    }
    
    // ✅ Swift Concurrency 测试示例
    func testRenderHTMLAsync() async throws {
        // Arrange
        let html = "<p>Hello, World!</p>"
        
        // Act
        let attributedString = try await parser.renderHTMLAsync(html)
        
        // Assert
        XCTAssertNotNil(attributedString)
        XCTAssertEqual(attributedString.string, "Hello, World!")
    }
    
    func testConvertAsync() async throws {
        // Arrange
        let html = "<h1>Title</h1>"
        
        // Act
        let markdown = try await parser.convertAsync(
            html,
            from: "html",
            to: "markdown"
        )
        
        // Assert
        XCTAssertEqual(markdown, "# Title\n")
    }
    
    func testConcurrentParsing() async throws {
        // Arrange
        let inputs = ["<p>1</p>", "<p>2</p>", "<p>3</p>"]
        
        // Act: 并发解析
        try await withThrowingTaskGroup(of: NSAttributedString.self) { group in
            for input in inputs {
                group.addTask {
                    try await self.parser.renderHTMLAsync(input)
                }
            }
            
            var results: [NSAttributedString] = []
            for try await result in group {
                results.append(result)
            }
            
            // Assert
            XCTAssertEqual(results.count, 3)
        }
    }
    
    func testTaskCancellation() async throws {
        // Arrange
        let parser = MarkupParser()
        let largeInput = String(repeating: "<p>Test</p>", count: 10000)
        
        // Act: 创建可取消的任务
        let task = Task {
            try await parser.parseAsync(largeInput)
        }
        
        // 立即取消
        task.cancel()
        
        // Assert: 应该抛出 CancellationError
        do {
            _ = try await task.value
            XCTFail("应该抛出 CancellationError")
        } catch is CancellationError {
            // 预期的错误
        }
    }
    
    @MainActor
    func testMainActorIsolation() async throws {
        // Arrange
        let parser = MarkupParser()
        let html = "<p>Test</p>"
        
        // Act: 在主线程执行
        let result = try await parser.renderHTMLAsync(html)
        
        // Assert: 确保在主线程
        XCTAssertTrue(Thread.isMainThread)
        XCTAssertNotNil(result)
    }
}
```

### 3.4 测试分类

#### 3.4.1 单元测试（Unit Tests）

- 测试单个函数/方法
- 测试边界条件
- 测试错误处理

#### 3.4.2 集成测试（Integration Tests）

- 测试模块间交互
- 测试插件系统
- 测试端到端流程

#### 3.4.3 性能测试（Performance Tests）

- 测试解析性能
- 测试渲染性能
- 测试内存使用

### 3.5 测试命名规范

- **C++**: `TEST_F(ClassName, TestCaseName)`
- **Swift**: `func testTestCaseName()`

测试用例命名应清晰描述测试内容：
- ✅ `testRenderHTMLWithSimpleParagraph`
- ✅ `testConvertHTMLToMarkdownWithHeading`
- ❌ `test1`
- ❌ `testFunction`

### 3.6 测试覆盖率要求

**每个模块必须达到以下覆盖率**：

- **核心模块（Document Model、插件系统）**: ≥ 95%
- **解析器插件**: ≥ 90%
- **序列化器插件**: ≥ 90%
- **标签处理器**: ≥ 85%
- **Swift API**: ≥ 90%

### 3.7 Swift Concurrency 测试要求 ⭐

**所有异步 API 必须编写并发测试**：

#### 3.7.1 异步测试要求

- ✅ 所有 `async` 函数必须有对应的异步测试
- ✅ 测试并发执行场景
- ✅ 测试任务取消场景
- ✅ 测试 Actor 隔离
- ✅ 测试 Main Actor 执行

#### 3.7.2 并发测试示例

```swift
// ✅ 必须测试异步 API
func testAsyncConversion() async throws {
    let result = try await parser.convertAsync("input", from: "html", to: "markdown")
    XCTAssertNotNil(result)
}

// ✅ 必须测试并发执行
func testConcurrentParsing() async throws {
    try await withThrowingTaskGroup(of: Document.self) { group in
        for input in inputs {
            group.addTask {
                try await parser.parseAsync(input)
            }
        }
        // 验证所有任务完成
    }
}

// ✅ 必须测试任务取消
func testCancellation() async throws {
    let task = Task {
        try await parser.parseLargeDocument(input)
    }
    task.cancel()
    // 验证取消行为
}
```

#### 3.7.3 Sendable 检查

**所有跨 actor 传递的类型必须符合 Sendable**：

```swift
// ✅ 必须验证 Sendable 一致性
func testSendableTypes() {
    let options = RenderOptions()  // 必须是 Sendable
    Task {
        // 跨 actor 传递必须是 Sendable
        await useOptions(options)
    }
}
```

### 3.8 测试运行要求

**所有测试必须通过才能合并代码**：

```bash
# C++ 测试
cd build
cmake ..
make
ctest --output-on-failure

# Swift 测试（包括并发测试）
swift test

# Swift 6 严格并发检查
swift test -Xswiftc -Xfrontend -Xswiftc -strict-concurrency

# 覆盖率检查
make coverage
```

---

## 4. 测试覆盖率要求

### 4.1 覆盖率工具

- **C++**: gcov + lcov
- **Swift**: Xcode Code Coverage

### 4.2 覆盖率报告

每个模块完成时，必须生成覆盖率报告：

```bash
# C++ 覆盖率报告
make coverage
open coverage/index.html

# Swift 覆盖率报告
xcodebuild test -scheme MarkupParser -enableCodeCoverage YES
```

### 4.3 覆盖率检查清单

- [ ] 核心模块覆盖率 ≥ 95%
- [ ] 插件模块覆盖率 ≥ 90%
- [ ] 所有公共 API 都有测试
- [ ] 边界条件都有测试
- [ ] 错误处理都有测试
- [ ] 生成了覆盖率报告

---

## 5. 代码审查清单

### 5.1 代码质量

- [ ] 代码遵循项目编码规范
- [ ] 没有硬编码（所有配置通过配置文件）
- [ ] 代码有适当的注释
- [ ] 函数/类有文档注释
- [ ] 没有未使用的代码
- [ ] 没有内存泄漏
- [ ] 线程安全（如需要）

### 5.2 设计规范

- [ ] 遵循设计原则（KISS、模块化、插件化）
- [ ] 接口设计合理
- [ ] 没有过度设计
- [ ] 符合架构设计文档

### 5.3 测试

- [ ] 所有测试通过
- [ ] 测试覆盖率达标
- [ ] 测试代码质量良好
- [ ] 测试覆盖了主要功能
- [ ] 测试覆盖了边界条件
- [ ] 测试覆盖了错误处理
- [ ] **Swift Concurrency 测试**：
  - [ ] 所有 async 函数有异步测试
  - [ ] 测试了并发执行场景
  - [ ] 测试了任务取消
  - [ ] 测试了 Actor 隔离
  - [ ] 测试了 Main Actor 执行

### 5.4 Swift Concurrency 规范 ⭐

- [ ] **Async/Await 使用**：
  - [ ] 所有异步操作使用 async/await（不使用 completion handler）
  - [ ] async 关键字位置正确（在 throws 之前）
  - [ ] 所有 await 调用都有适当的错误处理

- [ ] **Sendable 协议**：
  - [ ] 所有跨 actor 传递的类型符合 Sendable
  - [ ] 值类型自动符合 Sendable（如适用）
  - [ ] 类类型显式声明 Sendable（如适用）
  - [ ] 泛型类型使用条件 Sendable 一致性

- [ ] **Actor 使用**：
  - [ ] 共享可变状态使用 Actor 保护
  - [ ] Actor 方法正确使用同步/异步
  - [ ] nonisolated 方法只访问不可变状态
  - [ ] 避免使用锁，优先使用 Actor

- [ ] **Main Actor**：
  - [ ] UI 相关代码使用 @MainActor
  - [ ] UI 相关类型标记为 @MainActor
  - [ ] 确保 UI 更新在主线程执行

- [ ] **结构化并发**：
  - [ ] 使用 TaskGroup 进行动态并发
  - [ ] 使用 async-let 进行固定数量并发
  - [ ] 任务生命周期正确管理
  - [ ] 支持任务取消

- [ ] **Swift 6 兼容性**：
  - [ ] 通过 Swift 6 严格并发检查
  - [ ] 使用 @unchecked Sendable 时已确保线程安全
  - [ ] 优先使用 Actor 而非 @unchecked Sendable

### 5.5 文档

- [ ] 更新了设计文档
- [ ] 更新了 API 文档
- [ ] 更新了使用示例
- [ ] 更新了实施计划
- [ ] README.md 已更新（如需要）

---

## 6. 模块完成检查清单

### 6.1 代码实现

- [ ] 功能实现完成
- [ ] 代码通过编译
- [ ] 没有编译警告
- [ ] 代码符合编码规范
- [ ] 没有硬编码
- [ ] 线程安全（如需要）
- [ ] **Swift Concurrency 支持**（如涉及 Swift 层）：
  - [ ] 异步 API 使用 async/await
  - [ ] 跨 actor 类型符合 Sendable
  - [ ] 共享状态使用 Actor 保护
  - [ ] UI 代码使用 @MainActor
  - [ ] 通过 Swift 6 严格并发检查

### 6.2 单元测试

- [ ] 编写了单元测试
- [ ] **所有测试必须运行通过** ⭐ **重要：测试通过后才能继续下一个模块开发**
- [ ] 测试覆盖率达标（核心模块 ≥ 95%，插件模块 ≥ 90%）
- [ ] 测试代码质量良好
- [ ] 生成了覆盖率报告
- [ ] **Swift Concurrency 测试**（如涉及 Swift 层）：
  - [ ] 异步函数有异步测试
  - [ ] 测试了并发执行
  - [ ] 测试了任务取消
  - [ ] 测试了 Actor 隔离

### 6.3 文档更新

- [ ] 更新了设计文档
- [ ] 更新了 API 文档
- [ ] 提供了使用示例
- [ ] 更新了实施计划状态
- [ ] 更新了 README.md（如需要）

### 6.4 代码审查

- [ ] 代码审查通过
- [ ] 所有审查意见已处理
- [ ] 代码已合并到主分支

### 6.5 模块完成模板

每个模块完成时，使用以下模板记录：

```markdown
## 模块：Document Model

### 完成日期
2025-01-15

### 完成内容
- ✅ 实现核心数据结构（Node, Element, Text, Document）
- ✅ 实现树操作（不可变设计）
- ✅ 实现序列化/反序列化
- ✅ 实现配置系统（禁止硬编码）

### 测试覆盖率
- 单元测试覆盖率：95%
- 集成测试覆盖率：90%

### 文档更新
- ✅ 更新了 CORE_ARCHITECTURE.md
- ✅ 更新了 ARCHITECTURE.md 实施计划
- ✅ 添加了 API 文档注释

### 相关 PR
- #123: 实现 Document Model 核心数据结构

### 备注
无
```

---

## 7. CI/CD 集成

### 7.1 持续集成要求

所有代码合并前必须通过 CI：

- [ ] 代码编译通过
- [ ] 所有测试通过
- [ ] 测试覆盖率达标
- [ ] 代码格式检查通过
- [ ] 静态分析通过

### 7.2 CI 配置示例

```yaml
# .github/workflows/ci.yml
name: CI

on: [push, pull_request]

jobs:
  test:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v2
      - name: Build
        run: |
          mkdir build && cd build
          cmake ..
          make
      - name: Test
        run: |
          cd build
          ctest --output-on-failure
      - name: Coverage
        run: |
          make coverage
      - name: Upload Coverage
        uses: codecov/codecov-action@v2
```

---

## 8. 开发工具推荐

### 8.1 必需工具

- **编译器**: Clang/GCC (C++17+)
- **构建系统**: CMake, Bazel
- **测试框架**: Google Test, XCTest
- **覆盖率工具**: gcov, lcov, Xcode Code Coverage
- **代码格式化**: clang-format
- **静态分析**: clang-tidy

### 8.2 推荐工具

- **文档生成**: Doxygen (C++), Swift-DocC (Swift)
- **性能分析**: Instruments, Valgrind
- **内存检查**: AddressSanitizer, LeakSanitizer

---

## 9. 常见问题

### 9.1 测试覆盖率不达标怎么办？

1. 检查哪些代码未覆盖
2. 添加针对性的测试用例
3. 特别关注边界条件和错误处理

### 9.2 文档更新不及时怎么办？

1. 在 PR 描述中明确要求文档更新
2. 代码审查时检查文档更新
3. 使用文档更新检查清单

### 9.3 如何保证测试质量？

1. 遵循测试编写规范
2. 测试用例命名清晰
3. 覆盖主要功能、边界条件、错误处理
4. 定期审查测试代码

---

**文档版本**: 1.0.0  
**最后更新**: 2025  
**维护者**: 夜随风雨(arcangelw)

---

## 更新日志

### 版本 1.1（2025）

- ✅ **新增：Swift Concurrency 开发要求** ⭐
  - 添加 Swift Concurrency 测试要求章节
  - 添加异步测试编写规范
  - 添加并发测试示例
  - 添加 Sendable 检查要求
  - 添加 Swift 6 严格并发检查要求
  - 在代码审查清单中添加 Swift Concurrency 检查项
  - 在模块完成检查清单中添加 Swift Concurrency 检查项
  - 所有异步 API 必须编写并发测试
  - 所有跨 actor 类型必须符合 Sendable
  - 必须通过 Swift 6 严格并发检查

### 版本 1.0（2025）

- ✅ 初始版本
- ✅ 开发流程规范
- ✅ 文档更新要求
- ✅ 单元测试规范
- ✅ 测试覆盖率要求
- ✅ 代码审查清单
- ✅ 模块完成检查清单

