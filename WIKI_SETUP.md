# Wiki 文档设置指南

## 📚 推荐方案：MkDocs + GitHub Pages

我们推荐使用 **MkDocs + GitHub Pages** 来生成和托管 Wiki 文档。

### 为什么选择 MkDocs？

1. ✅ **完全基于 Markdown**：与现有文档格式完全一致
2. ✅ **配置简单**：只需一个 `mkdocs.yml` 配置文件
3. ✅ **功能强大**：
   - 支持搜索
   - 多主题（Material 主题美观现代）
   - 代码高亮
   - 响应式设计
   - 移动端友好
4. ✅ **自动部署**：通过 GitHub Actions 自动部署
5. ✅ **免费**：GitHub Pages 免费托管
6. ✅ **版本管理**：支持多版本文档

## 🚀 快速开始

### 1. 安装依赖

```bash
pip install -r requirements.txt
```

### 2. 本地预览

```bash
mkdocs serve
```

访问 http://127.0.0.1:8000 查看文档。

### 3. 构建文档

```bash
mkdocs build
```

生成的静态文件在 `site/` 目录。

### 4. 部署到 GitHub Pages

#### 自动部署（推荐）

1. 确保 `.github/workflows/docs.yml` 文件存在
2. 推送代码到 main 分支
3. GitHub Actions 会自动构建并部署

#### 手动部署

```bash
mkdocs gh-deploy
```

## 📁 文档结构

```
MarkupParser/
├── mkdocs.yml              # MkDocs 配置文件
├── requirements.txt        # Python 依赖
├── docs-wiki/              # Wiki 文档源文件
│   ├── index.md
│   ├── getting-started.md
│   ├── architecture/
│   ├── development/
│   └── api/
├── docs/                   # 完整设计文档
│   ├── ARCHITECTURE.md
│   ├── CORE_ARCHITECTURE.md
│   ├── PLATFORM_SWIFT.md
│   └── DEVELOPMENT_GUIDE.md
└── .github/workflows/
    └── docs.yml            # 自动部署工作流
```

## 🔧 配置说明

### mkdocs.yml

主要配置项：

- `site_name`: 站点名称
- `theme`: 主题配置（Material 主题）
- `nav`: 导航结构
- `plugins`: 插件配置（搜索、Git 日期等）
- `markdown_extensions`: Markdown 扩展

### 自定义配置

编辑 `mkdocs.yml` 可以：

- 修改主题颜色
- 添加 Google Analytics
- 配置搜索语言
- 添加自定义 CSS

## 📝 更新文档

1. 编辑 `docs-wiki/` 目录下的 Markdown 文件
2. 本地预览：`mkdocs serve`
3. 提交并推送：文档会自动部署到 GitHub Pages

## 🌐 访问文档

部署后，文档可通过以下 URL 访问：

```
https://arcangelw.github.io/MarkupParser/
```

## 🔄 其他方案对比

| 方案 | 优点 | 缺点 | 推荐度 |
|------|------|------|--------|
| **MkDocs + GitHub Pages** | 功能强大、配置简单、免费 | 需要 Python | ⭐⭐⭐⭐⭐ |
| GitHub Wiki | 简单易用 | 功能有限、不支持搜索 | ⭐⭐⭐ |
| Docusaurus | 功能强大、React 生态 | 配置复杂、需要 Node.js | ⭐⭐⭐⭐ |
| VitePress | 轻量快速 | 需要 Node.js、Vue 生态 | ⭐⭐⭐⭐ |
| GitBook | 功能强大 | 商业产品、有免费限制 | ⭐⭐⭐ |

## 📖 相关资源

- [MkDocs 官方文档](https://www.mkdocs.org/)
- [Material for MkDocs](https://squidfunk.github.io/mkdocs-material/)
- [GitHub Pages 文档](https://docs.github.com/en/pages)

## 🆘 常见问题

### Q: 如何添加新页面？

A: 在 `docs-wiki/` 目录下创建新的 Markdown 文件，然后在 `mkdocs.yml` 的 `nav` 部分添加链接。

### Q: 如何修改主题？

A: 编辑 `mkdocs.yml` 中的 `theme` 部分，可以修改颜色、字体等。

### Q: 如何添加代码示例？

A: 使用标准的 Markdown 代码块，MkDocs 会自动高亮。

### Q: 如何支持多语言？

A: 使用 `mkdocs-material` 的国际化功能，或创建多个文档目录。

---

**维护者**: 夜随风雨(arcangelw)

