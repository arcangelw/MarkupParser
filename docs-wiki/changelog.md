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
- ✅ 标签处理器插件系统
- ✅ 富文本渲染器设计

#### 平台支持
- ✅ Swift 平台实现设计
- ✅ Swift Concurrency 完整支持
- ✅ Swift 6 严格并发检查支持
- ✅ C++ 核心层设计（平台无关）

#### 构建系统
- ✅ Swift Package Manager (SPM) 支持
- ✅ Bazel 构建系统支持

#### 文档
- ✅ 完整架构设计文档
- ✅ 核心架构设计文档
- ✅ Swift 平台实现文档
- ✅ 开发规范文档
- ✅ Wiki 文档

---

**维护者**: 夜随风雨(arcangelw)

完整更新日志请参考 [CHANGELOG.md](../../CHANGELOG.md)。

