# single_protocol_gtest

基于 **GoogleTest** 的单协议 C++ 编解码单元测试套件。

本目录与 `single_protocol_test/` 功能等价，区别在于测试框架从自定义轻量断言框架迁移到了 GoogleTest，以获得更丰富的测试输出、更好的 IDE 集成和跨平台 CTest 支持。

## 目录结构

```
single_protocol_gtest/
├── CMakeLists.txt           # CMake 构建配置（入口）
├── README.md                # 本文件
├── configs/                 # JSON 协议配置文件（代码生成输入）
│   ├── NewMessage_*.json    # 各类型单协议测试配置
│   ├── test_direction_send.json
│   └── test_direction_receive.json
├── cpp_tests/               # GoogleTest 单元测试源码
│   ├── gtest_helpers.h      # GTest 桥接头文件（替代 test_framework.h）
│   └── test_*_codec.cpp     # 133 个测试文件，共 624 个 TEST 用例
├── generated/               # 生成的 C++ 协议编解码代码（需先运行代码生成）
│   └── <protocol_name>/     # 每个协议一个子目录
│       ├── *_codec.h/cpp
│       ├── *_raw.h/cpp
│       └── protocol_types.h
└── output/                  # 构建产出目录（可忽略）
```

## 前置条件

### 1. GoogleTest 源码

GoogleTest **1.12.1**（最后一个支持 C++11 的版本）需要以源码形式放置在：

```
tests/third_party/googletest-1.12.1/
```

确保该目录下包含 GoogleTest 的 `CMakeLists.txt`。

### 2. 生成 C++ 协议代码

`generated/` 目录初始为空，需要先运行代码生成器填充：

```bash
# 从项目根目录执行，遍历 configs/ 下所有 JSON 生成对应 C++ 代码
# 具体命令取决于你的代码生成器配置
node src/main.js --config tests/single_protocol_gtest/configs/<config>.json \
                 --output tests/single_protocol_gtest/generated/
```

或者使用已有的 `run_tests.sh` 脚本的代码生成阶段。

### 3. 工具链要求

| 工具    | 最低版本 | 说明                          |
| ------- | -------- | ----------------------------- |
| CMake   | 3.14     | 需要 `gtest_discover_tests()` |
| C++ 编译器 | C++11 | GCC / Clang / MSVC 均可      |
| CTest   | -        | 随 CMake 一起安装              |

## 构建与运行

### 方式一：CMake + CTest（推荐）

```bash
cd tests/single_protocol_gtest

# 配置
cmake -B build -S .

# 构建
cmake --build build

# 运行所有测试
cd build && ctest --output-on-failure

# 或：运行单个测试可执行文件，查看详细输出
./build/test_newmessage_unsignedint_1_codec --gtest_color=yes
```

### 方式二：筛选运行特定测试

```bash
# 只运行 NormalValues 测试用例
./build/test_newmessage_unsignedint_1_codec --gtest_filter="*NormalValues*"

# 列出所有测试用例（不执行）
./build/test_newmessage_unsignedint_1_codec --gtest_list_tests

# CTest 按名称筛选
ctest -R "unsignedint" --output-on-failure
```

### 方式三：生成测试报告

```bash
# JUnit XML 格式（可集成 CI）
./build/test_newmessage_unsignedint_1_codec --gtest_output=xml:report.xml
```

## 关键文件说明

### `gtest_helpers.h`

桥接头文件，所有测试文件通过 `#include "gtest_helpers.h"` 引入，提供：

- **`ASSERT_MEM_EQ(a, b, size)`** — 内存比较断言宏，兼容原有自定义框架用法
- **`ErrorCode` 的 `operator<<`** — 使 GTest 能正确打印 `ErrorCode` 枚举值
- **`test_utils::print_hex()`** — 调试辅助函数，以十六进制格式打印二进制数据

### `CMakeLists.txt`

- 为每个 `test_*_codec.cpp` 自动创建独立可执行目标
- 自动关联对应的 `generated/<protocol_name>/` 子目录源码
- 通过 `gtest_discover_tests()` 自动注册到 CTest
- 链接 `gtest_main`（无需手动编写 `main()` 函数）

## 测试命名约定

| 层级       | 格式                        | 示例                                    |
| ---------- | --------------------------- | --------------------------------------- |
| 文件名     | `test_<protocol>_codec.cpp` | `test_newmessage_unsignedint_1_codec.cpp` |
| 测试套件   | `<PascalProtocol>Codec`     | `NewmessageUnsignedint1Codec`           |
| 测试用例   | `<PascalName>`              | `NormalValues`, `BoundaryValues`, `ErrorHandling` |

GoogleTest 输出示例：

```
[==========] Running 3 tests from 1 test suite.
[----------] 3 tests from NewmessageUnsignedint1Codec
[ RUN      ] NewmessageUnsignedint1Codec.NormalValues
[       OK ] NewmessageUnsignedint1Codec.NormalValues (0 ms)
[ RUN      ] NewmessageUnsignedint1Codec.BoundaryValues
[       OK ] NewmessageUnsignedint1Codec.BoundaryValues (0 ms)
[ RUN      ] NewmessageUnsignedint1Codec.ErrorHandling
[       OK ] NewmessageUnsignedint1Codec.ErrorHandling (0 ms)
[==========] 3 tests from 1 test suite ran. (0 ms total)
[  PASSED  ] 3 tests.
```

## 与 single_protocol_test 的关系

| 对比项       | `single_protocol_test`     | `single_protocol_gtest`       |
| ------------ | -------------------------- | ----------------------------- |
| 测试框架     | 自定义 `test_framework.h`  | GoogleTest 1.12.1             |
| 构建方式     | `run_tests.sh` (g++ 直接编译) | CMake + CTest                |
| 测试入口     | 手动 `main.cpp` + 函数指针 | `gtest_main` 自动发现         |
| 断言失败行为 | `return false`             | GTest 致命断言 (`ASSERT_*`)   |
| 测试发现     | 手动注册                   | `gtest_discover_tests()` 自动 |
| 跨平台       | macOS/Linux                | macOS/Linux/Windows           |
| CI 集成      | 退出码                     | JUnit XML / CTest 原生        |

## 转换工具

测试文件由 `tests/scripts/convert_to_gtest.cjs` 从 `single_protocol_test/cpp_tests/` 自动转换生成。如需重新转换：

```bash
node tests/scripts/convert_to_gtest.cjs
```
