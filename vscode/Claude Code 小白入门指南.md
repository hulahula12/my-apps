# Claude Code 小白入门指南

> 从零开始，全面了解 Claude Code 是什么、怎么用、能干什么。

---

## 目录

1. [Claude Code 是什么？](#1-claude-code-是什么)
2. [安装 Claude Code](#2-安装-claude-code)
3. [基本使用方式](#3-基本使用方式)
4. [能做什么？（实战场景）](#4-能做什么实战场景)
5. [核心概念与功能](#5-核心概念与功能)
6. [常用斜杠命令](#6-常用斜杠命令)
7. [Skills（技能系统）](#7-skills技能系统)
8. [MCP（模型上下文协议）](#8-mcp模型上下文协议)
9. [设置与配置](#9-设置与配置)
10. [技巧与最佳实践](#10-技巧与最佳实践)

---

## 1. Claude Code 是什么？

**Claude Code** 是 Anthropic 公司推出的 **AI 编程助手**，它不是普通的聊天 AI，而是一个可以：

- 📖 **阅读**你的整个代码仓库
- ✏️ **编写和修改**代码文件
- 🔍 **搜索**代码中的内容
- 🖥️ **运行终端命令**（编译、测试、安装依赖等）
- 🌐 **搜索网页**获取最新信息
- 🤖 **自动完成复杂任务**而不仅仅是回答问题

它就像一个**会写代码、懂编程的超级助手**，你可以用自然语言告诉它要做什么，它会自己去完成。

### Claude Code 的三种形态

| 形态 | 说明 |
|------|------|
| **CLI（终端版）** | 在命令行中使用，功能最全，支持 `/plugin` |
| **VS Code 扩展** | 嵌入在 VS Code 编辑器里，方便边写代码边用 |
| **JetBrains 扩展** | 嵌入在 IntelliJ、PyCharm 等 IDE 中 |

---

## 2. 安装 Claude Code

### 2.1 终端版（CLI）

```bash
# 方式一：npm 全局安装（推荐，Windows/Mac/Linux 通用）
npm install -g @anthropic-ai/claude-code

# 方式二：Homebrew（仅 macOS）
brew install claude-code
```

安装完成后，在终端输入 `claude` 即可启动：

```bash
claude
```

首次使用需要登录你的 Anthropic 账号。

### 2.2 VS Code 扩展

在 VS Code 扩展市场搜索 **"Claude Code"**，点击安装即可。

安装后，使用 `Ctrl + Shift + P`，输入 `Claude Code` 即可打开对话面板。

### 2.3 JetBrains 扩展

在 JetBrains 插件市场搜索 **"Claude Code"**，安装后在侧边栏会出现 Claude 面板。

---

## 3. 基本使用方式

### 3.1 对话式操作（最常用）

就像和人聊天一样，直接告诉 Claude Code 你想做什么：

```
"帮我写一个 Python 爬虫，抓取天气预报"
"这段代码有什么问题？帮我修复一下"
"把这个函数改成异步的"
"给我解释一下这个项目的结构"
```

Claude Code 会：
1. **分析**你的需求
2. **搜索/阅读**相关代码
3. **执行操作**（写文件、运行命令）
4. **汇报结果**

### 3.2 斜杠命令

在对话中输入 `/` 开头的命令可以触发特定功能：

```
/help          # 查看帮助
/clear         # 清空对话历史
/init          # 为项目生成 CLAUDE.md 配置文件
/review        # 审查代码 PR
/code-review   # 代码质量审查
```

### 3.3 IDE 中的使用

在 VS Code / JetBrains 中：
- **选中代码** → 右键 → "Ask Claude" → 对选中代码提问
- **快捷键**打开对话面板 → 直接输入需求
- Claude 可以直接**编辑你的文件**，修改结果会出现在编辑器中

---

## 4. 能做什么？（实战场景）

### 🟢 场景一：写代码

```bash
# 示例对话
你："用 C++ 写一个贪吃蛇游戏，要有边框、分数显示、难度等级"
```

Claude Code 会：
1. 生成完整的 `.cpp` 文件
2. 使用 `g++` 编译
3. 如果有错误，自动修复
4. 运行游戏让你测试

### 🟢 场景二：修 Bug

```bash
你："运行的时候报错了，帮我看看"
# 直接把错误信息粘贴给 Claude
```

Claude Code 会：
1. 阅读错误日志
2. 定位出错的代码
3. 分析根本原因
4. 修复代码并重新编译验证

### 🟢 场景三：读懂陌生项目

```bash
你："帮我理解这个项目的代码结构"
```

Claude Code 会：
1. 扫描项目目录
2. 阅读关键文件
3. 总结项目架构、模块关系
4. 画出调用流程

### 🟢 场景四：重构代码

```bash
你："把 utils.py 里的重复代码提取出来，写成公共函数"
```

Claude Code 会：
1. 分析哪些代码重复
2. 设计合适的抽象
3. 修改所有调用处
4. 确保功能不变

### 🟢 场景五：写文档

```bash
你："给这个项目写一份 README"
```

Claude Code 会阅读代码后生成准确的项目文档，而不是泛泛的模板。

### 🟢 场景六：学习新技术

```bash
你："我想用 React 写一个 Todo 应用，教我一步步做"
```

Claude Code 会带你一步步完成，边写边解释。

### 🟢 场景七：自动化任务

```bash
你："把所有 .js 文件里的 var 改成 const/let"
你："给这个项目的每个函数加上类型注解"
你："跑一遍测试，把失败的用例修复掉"
```

### 🟢 场景八：研究查询

```bash
你："调研一下 Python 三大 Web 框架的优缺点"
```

Claude Code 会搜索网络、对比分析、给出结构化报告。

---

## 5. 核心概念与功能

### 5.1 CLAUDE.md（项目记忆文件）

在项目根目录放一个 `CLAUDE.md` 文件，告诉 Claude Code 项目的关键信息：

```markdown
# CLAUDE.md

## 项目说明
这是一个电商后台管理系统。

## 技术栈
- 前端：React + TypeScript
- 后端：Node.js + Express
- 数据库：PostgreSQL

## 常用命令
- npm run dev：启动开发服务器
- npm test：运行测试
```

有了这个文件，Claude Code 每次启动时会自动读取，**无需每次重复解释项目背景**。

> 使用 `/init` 命令可以让 Claude Code 自动生成这个文件。

### 5.2 Memory（记忆系统）

Claude Code 可以记住你告诉它的事情，跨会话保存：

```bash
"记住：我喜欢用单引号，缩进用 2 个空格"
"记住：这个项目不能用 ES Module，只能用 CommonJS"
```

记忆保存在 `~/.claude/projects/<项目名>/memory/` 中，下次开启对话依然有效。

### 5.3 权限系统

Claude Code 在执行操作前会征求你的同意。你可以配置权限级别：

- **每次询问**：默认模式，每个操作都要你确认
- **允许本次**：本次对话中自动允许
- **始终允许**：永久信任某类操作

### 5.4 Plan Mode（计划模式）

当你有一个复杂需求时，可以先进入计划模式：

```bash
"帮我规划一下怎么给这个项目加上用户认证系统"
```

Claude Code 会先**输出详细计划**，你审核通过后它才开始写代码，避免走弯路。

### 5.5 Worktree（工作隔离）

在 git 项目中，可以让 Claude Code 在独立的工作区中工作：

- 不影响你正在写的代码
- 完成后再合并回来
- 随时可以丢弃更改

---

## 6. 常用斜杠命令

| 命令 | 功能 |
|------|------|
| `/help` | 查看帮助和所有命令 |
| `/clear` | 清空对话历史 |
| `/init` | 分析项目并生成 CLAUDE.md |
| `/review` | 审查 PR / 代码变更 |
| `/code-review` | 代码质量审查（Bug + 优化建议） |
| `/simplify` | 仅做代码简化/优化 |
| `/security-review` | 安全审查 |
| `/deep-research` | 深度研究某个主题（搜索+验证+报告） |
| `/run` | 启动并运行你的应用 |
| `/verify` | 验证某个改动是否正确工作 |
| `/plugin` | 管理插件（仅 CLI 版） |
| `/loop` | 定时重复执行任务 |
| `/config` | 修改设置（主题、模型等） |

---

## 7. Skills（技能系统）

Skills 是可以安装的**能力扩展包**，给 Claude Code 增加专业能力。

### 安装 Skill

```bash
# 在 CLI 版中
/plugin marketplace add anthropics/skills
```

### 部分官方 Skills 介绍

| Skill | 功能 |
|-------|------|
| `deep-research` | 深度调研，多源搜索+交叉验证+生成引用报告 |
| `code-review` | 代码审查，找 Bug 和优化点 |
| `simplify` | 代码简化，消除冗余 |
| `security-review` | 安全检查 |
| `verify` | 验证代码改动是否生效 |
| `run` | 启动应用查看效果 |
| `loop` | 定时执行任务（如每 5 分钟检查部署状态） |
| `claude-api` | Claude API 使用参考 |
| `init` | 自动生成 CLAUDE.md |

---

## 8. MCP（模型上下文协议）

MCP 让 Claude Code 可以连接外部工具和数据源。

### 可以接什么？

- 📂 **文件系统**：读写本地文件
- 🗄️ **数据库**：直接查询 MySQL、PostgreSQL 等
- 🌐 **API**：调用第三方服务
- 📦 **Docker**：管理容器
- 🔧 **GitHub/GitLab**：管理 Issue、PR
- 以及社区开发的**任何连接器**

### 配置方式

在 `.claude/settings.json` 或全局 `~/.claude/settings.json` 中：

```json
{
  "mcpServers": {
    "database": {
      "type": "stdio",
      "command": "node",
      "args": ["./mcp-servers/db-server.js"]
    }
  }
}
```

---

## 9. 设置与配置

### 配置文件位置

| 作用域 | 路径 | 说明 |
|--------|------|------|
| 全局 | `~/.claude/settings.json` | 对所有项目生效 |
| 项目 | `.claude/settings.json` | 仅对当前项目生效 |
| 本地 | `.claude/settings.local.json` | 本地覆盖，不提交 git |

### 常见配置项

```json
{
  "model": "claude-sonnet-4-6",       // 使用的模型
  "theme": "dark",                      // 主题
  "permissions": {
    "allow": ["Bash(npm run *)"],      // 自动允许的命令
    "deny": ["Bash(rm -rf *)"]         // 始终禁止的命令
  },
  "hooks": {
    "PostToolUse": [                    // 工具执行后的钩子
      { "matcher": "Edit", "command": "npm run lint" }
    ]
  }
}
```

---

## 10. 技巧与最佳实践

### ✅ DO（推荐做法）

1. **小步快跑**：一次只提一个明确的需求，不要一口气说太多
2. **提供上下文**：把错误信息、相关文件路径告诉 Claude
3. **让 Claude 读代码**：不要手动粘贴大量代码，告诉它文件路径即可
4. **使用 CLAUDE.md**：为每个项目维护这个文件，省去每次解释
5. **先计划再执行**：复杂任务先用 plan mode 规划
6. **及时反馈**：结果不对就说，Claude 会修正

### ❌ DON'T（避免做法）

1. **不要盲目信任**：Claude 写的代码也需要你审查和测试
2. **不要跳过权限确认**：涉及删除、git 操作的命令最好亲自确认
3. **不要一次提交太多代码**：逐步提交，方便回溯
4. **不要忽略安全问题**：API 密钥、密码等不要直接放在对话里

### 💡 实用技巧

```bash
# 技巧 1：用 @ 引用文件
"帮我修复 @src/utils.ts 里的 bug"

# 技巧 2：选中代码后右键提问
# 在 VS Code 中选中代码 → 右键 → Ask Claude

# 技巧 3：拖拽文件到对话
# 直接把文件拖进 Claude Code 终端窗口

# 技巧 4：让 Claude 自己写 CLAUDE.md
/init

# 技巧 5：多轮对话迭代
你："写一个登录页面"
你："把背景改成深色"
你："加上表单验证"
你："把按钮改成圆角的"
# Claude 会记住前面的上下文一步步改
```

---

## 快速上手 Checklist

- [ ] 安装 Claude Code（CLI 或 IDE 扩展）
- [ ] 登录 Anthropic 账号
- [ ] 在项目根目录运行 `/init` 生成 CLAUDE.md
- [ ] 尝试第一个任务："帮我解释一下这个项目"
- [ ] 尝试修改代码："给这个函数加上错误处理"
- [ ] 尝试创建新文件："写一个 xxx 功能"
- [ ] 探索更多斜杠命令（输入 `/` 查看列表）
- [ ] 配置常用权限，减少重复确认

---

> 💬 **记住**：Claude Code 是你的编程伙伴，不是替代品。它帮你省去重复劳动，让你专注于创造性的部分。不懂就问，做错了就说，和它对话就像和一个有经验的同事结对编程一样。
