# C++ Tools Index

版本: 1.0  
创建日期: 2026-02-01

---

## 目录用途

`tools/` 用于存放 **C++ 生成流程的本地工具链**（随项目仓库分发），主要服务于“生成后处理（post-process）”，例如自动格式化生成的 `.h/.cpp` 文件。

该目录中的工具 **不会** 被复制到生成产物（output）目录，仅在生成器运行时使用。

---

## clang-format（生成后自动格式化）

版本： 22.1.0-rc2

本项目在 C++ 生成完成后，会自动对本次生成的 `.h/.cpp` 运行 `clang-format -i`，用于解决：

- 代码与代码之间空行过多
- include 微模板导致的缩进/括号风格不一致

格式化风格：**K&R（BreakBeforeBraces: Attach）**。

调用入口：`generators/cpp/postprocess.js`（编排），执行实现：`generators/cpp/clang_format.js`。

### 平台与架构映射

运行时根据 `process.platform` + `process.arch` 选择对应可执行文件：

- **Windows x86_64**：`tools/win_x64/clang-format.exe`
- **Linux x86_64**：`tools/Linux_x64/clang-format`
- **macOS arm64**：`tools/mac_arm64/clang-format`

### 版本策略（固定版本）

`clang-format` 版本通过仓库内置的三平台二进制文件固定。升级时需要：

1. 同步替换三平台目录中的 `clang-format` 可执行文件
2. 确保三平台版本一致（可用 `clang-format --version` 验证）
3. 同步更新相关文档（本文件与 `cpp/_INDEX.md`）

