# 开发规范

本文档定义 MarkupParser 项目的开发规范。

## 开发流程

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

## 文档更新要求

**每个功能模块节点完成时，必须更新以下文档**：

1. 相关设计文档
2. API 文档
3. 使用示例
4. 实施计划状态

## 单元测试规范

### 测试覆盖率要求

- **核心模块**: ≥ 95%
- **解析器插件**: ≥ 90%
- **序列化器插件**: ≥ 90%
- **Swift API**: ≥ 90%

### Swift Concurrency 测试

所有异步 API 必须编写并发测试：

```swift
func testAsyncConversion() async throws {
    let result = try await parser.convertAsync("input", from: "html", to: "markdown")
    XCTAssertNotNil(result)
}
```

## 代码审查清单

- [ ] 代码遵循项目编码规范
- [ ] 没有硬编码
- [ ] 所有测试通过
- [ ] 测试覆盖率达标
- [ ] 更新了相关文档
- [ ] Swift Concurrency 规范检查

详细规范请参考 [完整开发规范文档](../../docs/DEVELOPMENT_GUIDE.md)。

