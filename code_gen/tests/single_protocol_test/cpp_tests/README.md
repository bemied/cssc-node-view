# 概述

这是一个完整的协议报文解析框架测试套件，用于验证各个字段生成的C++代码是否正确。

## 📁 目录结构

```
test_generate_code/
├── generated_code       # 存放生成的C++代码文件
│   ├── newmessage_array_1_parser.cpp  # 协议报文newmessage_array_1生成的.cpp文件   
│   ├── newmessage_array_1_parser.h    # 协议报文newmessage_array_1生成的.h文件
│   ├── newmessage_array_1_raw.cpp     ## 协议报文newmessage_array_1生成的raw.cpp文件
│   ├── newmessage_array_1_raw.h       # 协议报文newmessage_array_1生成的raw.h文件
│   ├── newmessage_array_1_struct.cpp    # 测试newmessage_array_1生成的struct.cpp文件 
│   ├── newmessage_array_1_struct.h    # 测试newmessage_array_1生成的struct.h文件
│   ├── newmessage_array_2_parser.cpp  # 协议报文newmessage_array_2生成的.cpp文件
│   ├── newmessage_array_2_parser.h    # 协议报文newmessage_array_2生成的.h文件
│   ……
│   ├── generated_code_common.h    # 协议通用工具模块头文件
│   └── generated_code_timestamp.h # 时间戳转换模块头文件
├── CMakeLists.txt       # CMake构建配置文件
├── main.cpp             # 测试主程序，包含测试管理器
├── test_framework.h     # 测试框架头文件，提供断言宏和工具函数
├── test_newmessage_array_1_parser.cpp  # 测试生成的newmessage_array_1_parser.cpp
├── test_newmessage_array_2_parser.cpp  # 测试生成的newmessage_array_2_parser.cpp
……
└── README.md            # 本文档
```

## 🚀 快速开始

### 手动构建（跨平台）

```bash
# 在test_generate_code文件夹中创建构建目录
mkdir build
cd build

# 使用CMake生成构建系统
cmake ..

# 编译项目
make

# 运行所有测试
./bin/generated_code_tests --all

# 运行特定模块测试
./bin/generated_code_tests --array         # 仅运行数组字段测试函数
./bin/generated_code_tests --bcd           # 仅运行bcd码字段测试函数
./bin/generated_code_tests --biefield      # 仅运行位域字段测试函数
./bin/generated_code_tests --command       # 仅运行命令字字段测试函数
./bin/generated_code_tests --encode        # 仅运行编码字段测试函数
./bin/generated_code_tests --float         # 仅运行浮点数字段测试函数
./bin/generated_code_tests --messageld     # 仅运行报文标识字段测试函数
./bin/generated_code_tests --pad_res       # 仅运行填充和保留字字段测试函数
./bin/generated_code_tests --signedint     # 仅运行有符号整数字段测试函数
./bin/generated_code_tests --string        # 仅运行字符串字段测试函数
./bin/generated_code_tests --struct        # 仅运行结构体字段测试函数
./bin/generated_code_tests --timestamp     # 仅运行时间戳字段测试函数
./bin/generated_code_tests --unsignedint   # 仅运行无符号整数字段测试函数
./bin/generated_code_tests --comprehensive # 仅运行综合测试测试函数

# 列出所有可用测试模块
./bin/generated_code_tests --list

# 显示帮助信息
./bin/generated_code_tests --help
```

## 📋 测试覆盖

1. 数组字段相关协议报文测试（大端序、小端序、三种数组属性、有效性条件设置）
2. bcd码字段相关协议报文测试（大端序、小端序、取值范围、有效性条件设置）
3. 位域字段相关协议报文测试（大端序、小端序、多字节、有效性条件设置、不同的位域属性）
4. 命令字字段相关协议报文测试（大端序、小端序、多字节、有效性条件设置、分支嵌套）
5. 编码字段相关协议报文测试（大端序、小端序、多字节、有效性条件设置、不同的编码属性）
6. 浮点数字段相关协议报文测试（大端序、小端序、4字节、8字节、取值范围、有效性条件设置）
7. 报文标识字段相关协议报文测试（大端序、小端序、多字节、不同的报文标识值）
8. 填充和保留字字段相关协议报文测试（大端序、小端序、多字节占位）
9. 有符号整数字段相关协议报文测试（大端序、小端序、取值范围、有效性条件设置）
10. 字符串字段相关协议报文测试（大端序、小端序、定长字符串、变长字符串、有效性条件设置）
11. 结构体字段相关协议报文测试（大端序、小端序、有效性条件设置、结构体嵌套）
12. 时间戳字段相关协议报文测试（大端序、小端序、不同的时间单位转换）
13. 无符号整数字段相关协议报文测试（大端序、小端序、取值范围、有效性条件设置）
14. 综合测试（结合所有的字段设计一些符合现实中使用的协议）

## 🎯 测试框架特点

- ✅ **零依赖**：无需 GoogleTest 等第三方测试框架
- ✅ **简洁断言**：`ASSERT_EQ`, `ASSERT_TRUE`, `ASSERT_MEM_EQ` 等
- ✅ **清晰输出**：显示测试名称、序列化数据（十六进制）
- ✅ **异常捕获**：自动捕获和报告测试异常
- ✅ **统计汇总**：显示通过/失败测试数量

## 📊 测试输出示例

1、运行所有字段的测试
./bin/generated_code_tests --all

输出如下：

```
========================================
Generated Code Test Framework - 完整测试
========================================

模块测试: array_tests
========================================
运行: test_newmessage_array_1_normal_values
Test: newmessage_array_1_normal_values (Big Endian)
[PASS] newmessage_array_1_normal_values
[PASS] test_newmessage_array_1_normal_values
......
......

模块测试: bcd_tests
========================================
运行: test_newmessage_bcd_1_normal
Test: newmessage_bcd_1_normal (Big Endian)
[PASS] newmessage_bcd_1_normal
[PASS] test_newmessage_bcd_1_normal
......
......

模块测试: biefield_tests
......
......

模块测试: unsignedint_tests
========================================
运行: test_newmessage_unsignedint_1_normal_values
Test: newmessage_unsignedint_1_normal_values (Big Endian)
[PASS] newmessage_unsignedint_1_normal_values
[PASS] test_newmessage_unsignedint_1_normal_values
......
......

========================================
测试套件总体结果:
========================================
总测试用例: 613
通过: 613
失败: 0
成功率: 100.000000%
========================================

🎉 恭喜！所有测试用例全部通过！
```
2、运行单个模块测试
例如运行BCD码字段测试模块：
./bin/generated_code_tests --bcd

输出如下：

```
运行模块测试: bcd_tests
========================================
运行: test_newmessage_bcd_1_normal
Test: newmessage_bcd_1_normal (Big Endian)
[PASS] newmessage_bcd_1_normal
[PASS] test_newmessage_bcd_1_normal
运行: test_newmessage_bcd_1_with_leading_zeros
Test: newmessage_bcd_1_with_leading_zeros (Big Endian)
[PASS] newmessage_bcd_1_with_leading_zeros
[PASS] test_newmessage_bcd_1_with_leading_zeros
......
......

========================================
模块 bcd_tests 测试完成:
总测试: 56
失败: 0
成功率: 100%
========================================

## 添加新测试函数或者文件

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
    "generated_code_new",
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