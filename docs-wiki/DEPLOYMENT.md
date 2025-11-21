# Wiki 文档部署指南

本文档说明如何部署 MarkupParser 的 Wiki 文档。

## 方案选择

我们推荐使用 **MkDocs + GitHub Pages** 方案，原因：

1. ✅ **完全基于 Markdown**：与现有文档格式一致
2. ✅ **配置简单**：只需一个 `mkdocs.yml` 配置文件
3. ✅ **功能强大**：支持搜索、多主题、代码高亮等
4. ✅ **自动部署**：通过 GitHub Actions 自动部署到 GitHub Pages
5. ✅ **免费**：GitHub Pages 免费托管

## 本地预览

### 安装依赖

```bash
# 使用 pip
pip install -r requirements.txt

# 或使用 pipx（推荐）
pipx install mkdocs-material
pipx install mkdocs-git-revision-date-localized-plugin
```

### 启动本地服务器

```bash
mkdocs serve
```

访问 http://127.0.0.1:8000 查看文档。

### 构建静态站点

```bash
mkdocs build
```

生成的静态文件在 `site/` 目录。

## 部署到 GitHub Pages

### 方法一：使用 GitHub Actions（推荐）

1. 确保 `.github/workflows/docs.yml` 文件存在
2. 推送代码到 main 分支
3. GitHub Actions 会自动构建并部署到 GitHub Pages

### 方法二：手动部署

```bash
# 构建文档
mkdocs build

# 使用 mike 部署（推荐用于版本管理）
pip install mike
mike deploy 1.0.0

# 或使用 gh-pages 分支
mkdocs gh-deploy
```

## 配置 GitHub Pages

1. 进入仓库 Settings → Pages
2. Source 选择 "GitHub Actions"
3. 保存设置

## 自定义域名（可选）

1. 在仓库根目录创建 `CNAME` 文件
2. 添加您的域名，例如：`docs.yourdomain.com`
3. 在 DNS 中添加 CNAME 记录指向 `arcangelw.github.io`

## 其他方案

### 方案二：GitHub Wiki

GitHub 自带的 Wiki 功能，但功能有限：

- ✅ 简单易用
- ❌ 不支持自定义主题
- ❌ 不支持搜索
- ❌ 功能有限

**启用方式**：
1. 仓库页面点击 "Wiki" 标签
2. 创建首页
3. 开始编辑

### 方案三：Docusaurus

Facebook 开源的文档生成工具：

- ✅ 功能强大
- ✅ 支持 React 组件
- ❌ 配置较复杂
- ❌ 需要 Node.js

### 方案四：VitePress

Vue 团队出品的文档生成工具：

- ✅ 轻量快速
- ✅ 基于 Vite
- ❌ 需要 Node.js
- ❌ Vue 生态

## 推荐工作流

1. **开发阶段**：使用 `mkdocs serve` 本地预览
2. **提交代码**：推送到 main 分支
3. **自动部署**：GitHub Actions 自动构建并部署
4. **访问文档**：通过 GitHub Pages URL 访问

## 文档结构

```
docs-wiki/
├── index.md              # 首页
├── getting-started.md    # 快速开始
├── architecture/         # 架构文档
│   ├── overview.md
│   ├── core.md
│   └── swift.md
├── development/          # 开发文档
│   ├── guide.md
│   ├── api-design.md
│   └── swift-concurrency.md
└── api/                  # API 文档
    ├── swift.md
    └── cpp.md
```

## 更新文档

1. 编辑 `docs-wiki/` 目录下的 Markdown 文件
2. 本地预览：`mkdocs serve`
3. 提交并推送：文档会自动部署

---

**维护者**: 夜随风雨(arcangelw)

