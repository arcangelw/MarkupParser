# 更新日志

本文档记录 MarkupParser 项目的所有重要变更。

格式基于 [Keep a Changelog](https://keepachangelog.com/zh-CN/1.0.0/)，
版本号遵循 [语义化版本](https://semver.org/lang/zh-CN/)。

## [1.0.0] - 2025-01-XX

### 新增

#### 核心架构
- ✅ 基于 Document Model 的三层架构设计
- ✅ 统一的中间数据模型，支持任意格式之间的同级转换
- ✅ 插件化架构设计（Parser、Serializer、TagHandler）
- ✅ 线程安全设计，支持多线程并发操作

#### 功能特性
- ✅ HTML 解析器插件设计
- ✅ Markdown 解析器插件设计
- ✅ HTML 序列化器插件设计
- ✅ Markdown 序列化器插件设计
- ✅ 标签处理器插件系统（支持默认 W3C 标准处理器和自定义处理器）
- ✅ 富文本渲染器设计

#### 平台支持
- ✅ Swift 平台实现设计
- ✅ Swift Concurrency 完整支持（async/await, actors, structured concurrency）
- ✅ Swift 6 严格并发检查支持
- ✅ C++ 核心层设计（平台无关）

#### 构建系统
- ✅ Swift Package Manager (SPM) 支持
- ✅ Bazel 构建系统支持
- ✅ 两种构建系统的兼容性设计

#### 设计原则
- ✅ 最简化原则（KISS）
- ✅ 模块化设计
- ✅ 插件热插拔式可扩展
- ✅ **禁止硬编码** - 所有配置、映射关系通过配置文件或注册机制管理

#### 文档
- ✅ 完整架构设计文档（ARCHITECTURE.md）
- ✅ 核心架构设计文档（CORE_ARCHITECTURE.md）
- ✅ Swift 平台实现文档（PLATFORM_SWIFT.md）
- ✅ 开发规范文档（DEVELOPMENT_GUIDE.md）
- ✅ Swift API 设计规范（基于 Apple 官方指南）
- ✅ Swift Concurrency 设计规范

### 设计亮点

1. **同级转换能力** ⭐
   - 通过统一的 Document Model，实现任意格式之间的同级转换
   - HTML ↔ Markdown ↔ 富文本 ↔ RTF 等任意组合
   - 只需实现 N 个 Parser + N 个 Serializer，避免 N×N 转换器实现

2. **插件化架构**
   - 解析器、序列化器、标签处理器均采用插件化设计
   - 运行时动态加载/卸载插件
   - 支持第三方扩展，无需修改核心代码

3. **线程安全**
   - 整个框架实现线程安全
   - 支持多线程并发解析、渲染、转换
   - Document Model 采用不可变设计

4. **Swift Concurrency 支持**
   - 所有异步 API 使用 async/await
   - 使用 Actor 保护共享状态
   - 支持结构化并发（Task、TaskGroup）
   - 支持 Swift 6 严格并发检查

### 技术规范

- **C++ 标准**: C++17 或更高
- **Swift 版本**: Swift 5.9+，完整支持 Swift 6.0+
- **平台支持**: iOS 13.0+, macOS 10.15+, watchOS 6.0+, tvOS 13.0+
- **构建系统**: Swift Package Manager, Bazel
- **测试覆盖率要求**: 核心模块 ≥ 95%，插件模块 ≥ 90%

---

## [未发布]

### 计划中

- [ ] Document Model 核心实现
- [ ] 插件系统框架实现
- [ ] HTML 解析器插件实现
- [ ] Markdown 解析器插件实现
- [ ] HTML/Markdown 序列化器插件实现
- [ ] 标签处理器插件实现
- [ ] Swift 桥接层实现
- [ ] Swift API 实现
- [ ] 单元测试和集成测试

---

**维护者**: 夜随风雨(arcangelw)

