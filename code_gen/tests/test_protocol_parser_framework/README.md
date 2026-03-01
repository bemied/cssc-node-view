# 概述

这是一个完整的协议解析框架测试套件，用于验证协议解析框架中各个模块的功能正确性。测试套件包含对协议通用工具、时间戳转换和校验和算法的全面测试。。

## 📁 目录结构

```
protocol_parser_tests/
├── CMakeLists.txt          # CMake构建配置文件
├── main.cpp               # 测试主程序，包含测试管理器
├── test_framework.h      # 测试框架头文件，提供断言宏和工具函数
├── test_protocol_common.cpp    # 协议通用工具模块测试
├── test_protocol_checksum.cpp  # 校验和算法模块测试
├── test_protocol_timestamp.cpp # 时间戳转换模块测试
└── README.md             # 本文档
```

## 🚀 快速开始

### 手动构建（跨平台）

```bash
# 创建构建目录
mkdir build
cd build

# 使用CMake生成构建系统
cmake ..

# 编译项目
make

# 运行所有测试
./bin/protocol_tests --all

# 运行特定模块测试
./bin/protocol_tests --common      # 仅运行协议通用工具测试
./bin/protocol_tests --checksum    # 仅运行校验和算法测试
./bin/protocol_tests --timestamp   # 仅运行时间戳转换测试

# 列出所有可用测试模块
./bin/protocol_tests --list

# 显示帮助信息
./bin/protocol_tests --help
```

## 📋 测试覆盖

### 1. protocol_common (协议通用工具)
✅ 反序列化结果处理：DeserializeResult结构体测试
✅ 序列化结果处理：SerializeResult结构体测试
✅ 上下文管理：DeserializeContext和SerializeContext测试
✅ 字节序处理：字节序检测、字节反转、读写函数测试
✅ 通用序列化/反序列化：无符号/有符号整数、浮点数（单精度/双精度）、BCD编码、字符串（定长/变长）
✅ 辅助功能：填充跳过（字节/位）、范围验证、错误消息获取

### 2. protocol_checksum (校验和算法)
✅ 求和校验和 (Checksum_Sum)：累加和计算，溢出处理
✅ 异或校验和 (Checksum_XOR)：逐字节异或运算
✅ 通用CRC校验和 (Checksum_CRC)：支持8/16/32位CRC，位反转配置
✅ Modbus CRC16 (Checksum_CRC16_Modbus)：标准Modbus协议CRC实现

### 3. protocol_timestamp (时间戳转换)
✅ 时间单位到纳秒的转换：秒 → 纳秒 (seconds_to_nanos)、毫秒 → 纳秒 (millis_to_nanos)、微秒 → 纳秒 (micros_to_nanos)、一天内的毫秒数 → 纳秒 (day_millis_to_nanos)、一天内的0.1毫秒数 → 纳秒 (day_0_1_millis_to_nanos)
✅ 纳秒到时间单位的转换：纳秒 → 秒 (nanos_to_seconds)、纳秒 → 毫秒 (nanos_to_millis)、纳秒 → 微秒 (nanos_to_micros)、纳秒 → 一天内的毫秒数 (nanos_to_day_millis)、纳秒 → 一天内的0.1毫秒数 (nanos_to_day_0_1_millis)

## 🎯 测试框架特点

- ✅ **零依赖**：无需 GoogleTest 等第三方测试框架
- ✅ **简洁断言**：`ASSERT_EQ`, `ASSERT_TRUE`, `ASSERT_MEM_EQ` 等
- ✅ **清晰输出**：显示测试名称、序列化数据（十六进制）
- ✅ **异常捕获**：自动捕获和报告测试异常
- ✅ **统计汇总**：显示通过/失败测试数量

## 📊 测试输出示例

```
========================================
Protocol Parser Framework - 完整测试套件
========================================

模块测试: protocol_common
========================================
运行: test_DeserializeResult
Test: DeserializeResult
[PASS] DeserializeResult
[PASS] test_DeserializeResult
......
......

模块测试: protocol_checksum
========================================
运行: test_Checksum_Sum
Test: Checksum_Sum
[PASS] Checksum_Sum
[PASS] test_Checksum_Sum
......
......

模块测试: protocol_timestamp
========================================
运行: test_seconds_to_nanos
Test: seconds_to_nanos
[PASS] seconds_to_nanos
[PASS] test_seconds_to_nanos
......
......

========================================
测试套件总体结果:
========================================
总测试用例: 52
通过: 52
失败: 0
成功率: 100%
========================================

🎉 恭喜！所有测试用例全部通过！
```

### 添加新测试

1. 创建新的测试函数
bool test_example_function() {
    test_utils::test_begin("example_function");
    
    // 测试代码
    int result = example_function(42);
    
    // 断言验证
    ASSERT_EQ(result, 84);
    
    test_utils::test_pass("example_function");
    return true;
}
2. 在 `main.cpp` 中声明并注册测试函数
// 在 main.cpp 的 TestManager 构造函数中添加
TestModule new_module = {
    "protocol_new",
    {
        {"test_new_function1", test_new_function1},
        {"test_new_function2", test_new_function2},
        // 更多测试函数...
    }
};
modules_.push_back(new_module);
3. 若需要添加新的测试文件，请确保在CMakeLists.txt中添加新的源文件，并重复步骤1和2

## 🔧 系统要求

编译器：支持C++14标准的编译器（GCC 5+、Clang 3.8+、MSVC 2015+）
构建系统：CMake 3.10+
操作系统：Linux、macOS、Windows（支持C++14）

## 🐛 故障排查

1、CMake找不到源文件
  确保项目目录结构与CMakeLists.txt中配置的一致
  检查头文件路径是否正确

2、编译错误：未定义的引用
  确保所有测试函数都在main.cpp中有声明
  检查函数签名是否一致

3、测试失败：浮点数比较问题
  浮点数测试使用容差比较，避免精度问题
  如果需要调整容差，修改测试代码中的比较阈值

## 🤝 贡献
1、编写新的测试用例时，请遵循现有代码风格
2、确保测试覆盖边界情况和异常情况
3、为复杂的测试逻辑添加详细注释
4、测试函数应返回bool值（true表示成功，false表示失败）
5、使用提供的断言宏进行验证