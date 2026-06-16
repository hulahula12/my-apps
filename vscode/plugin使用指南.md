# Claude Code Plugin 使用指南

## 什么是 Plugin？

Plugin 是 Claude Code 的扩展机制，允许你安装第三方插件来增强功能。插件可以添加新的斜杠命令、技能（Skills）、MCP 服务器等。

---

## 安装插件

在 **Claude Code CLI**（终端版）中使用以下命令：

```bash
/plugin marketplace add <作者>/<插件名>
```

### 示例

```bash
# 安装 anthropic 官方技能包
/plugin marketplace add anthropics/skills

# 安装其他社区插件
/plugin marketplace add some-author/cool-plugin
```

---

## 其他常用命令

```bash
# 查看 marketplace 中可用的插件
/plugin marketplace list

# 搜索插件
/plugin marketplace search <关键词>

# 查看已安装的插件
/plugin list

# 卸载插件
/plugin remove <插件名>

# 更新插件
/plugin update <插件名>
```

---

## ⚠️ 环境限制

`/plugin` 命令**仅在 Claude Code CLI（终端版）中可用**，以下环境**不支持**：

| 环境 | 支持 /plugin？ |
|------|:---:|
| Claude Code CLI（终端） | ✅ |
| Claude Code VS Code 扩展 | ❌ |
| Claude Code JetBrains 扩展 | ❌ |
| claude.ai 网页版 | ❌ |

如果你当前在 **VS Code 扩展**中看到 `/plugin isn't available in this environment`，这是正常的——需要切换到终端版 Claude Code 才能使用。

---

## 替代方案：在 VS Code 扩展中安装 Skills

虽然 VS Code 扩展不支持 `/plugin`，但你可以手动配置 Skills 和 MCP 服务器：

### 手动添加 Skill

1. 在项目根目录创建 `.claude/skills/` 文件夹
2. 将 skill 的 `.md` 文件放入该文件夹
3. 重启 Claude Code 即可识别

### 手动添加 MCP 服务器

编辑 `.claude/settings.json` 或 `~/.claude/settings.json`：

```json
{
  "mcpServers": {
    "my-server": {
      "type": "stdio",
      "command": "node",
      "args": ["./path/to/server.js"]
    }
  }
}
```

---

## 如何获取 Claude Code CLI？

如果你还没有安装终端版 Claude Code：

```bash
# npm 全局安装
npm install -g @anthropic-ai/claude-code

# 或使用 Homebrew (macOS)
brew install claude-code
```

安装后在终端运行 `claude` 即可进入 CLI 环境，那里就能使用 `/plugin` 了。