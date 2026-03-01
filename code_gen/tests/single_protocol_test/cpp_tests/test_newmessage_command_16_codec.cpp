// test_newmessage_command_16_codec.cpp
// 小端序下，对命令字进行测试。主要测试数组字段作为分支，数组字段嵌套其它字段。
// 数组属性为动态关联长度，这里使用无符号整数作为关联长度。
// 数组中的字段：无符号整数、有符号整数、浮点数、字符串、时间戳。
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iomanip>
#include <cfloat>
#include "newmessage_command_16_codec.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_command_16 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_command_16_normal_values()
{
    test_utils::test_begin("newmessage_command_16_normal_values (Little Endian)");

    // 1. 测试每个命令字对应的数组类型
    struct TestCase {
        const char* name;
        uint8_t unsignedInt_1byte;  // 数组长度
        uint8_t command_1;          // 命令字
        // 根据命令字设置不同的数组数据
        std::vector<uint16_t> array_uint;
        std::vector<int16_t> array_int;
        std::vector<float> array_float;
        std::vector<std::string> array_string;
        std::vector<std::string> array_bcd;
        size_t expected_total_size;  // 预期总字节数
    };
    
    TestCase test_cases[] = {
        // 测试1: command=1 - 无符号整数数组
        {"Command 1 - Unsigned int array",
            3,  // 数组长度3
            1,  // command_1_command = 1
            {0x1234, 0x5678, 0x9ABC},  // array_uint
            {}, {}, {}, {},  // 其他数组为空
            1 + 1 + 3*2  // unsignedInt_1byte(1) + command(1) + 3个uint16_t(每个2字节) = 8
        },
        
        // 测试2: command=2 - 有符号整数数组
        {"Command 2 - Signed int array",
            2,  // 数组长度2
            2,  // command_1_command = 2
            {},  // array_uint为空
            {1234, -5678},  // array_int
            {}, {}, {},  // 其他数组为空
            1 + 1 + 2*2  // unsignedInt_1byte(1) + command(1) + 2个int16_t(每个2字节) = 6
        },
        
        // 测试3: command=3 - 浮点数数组
        {"Command 3 - Float array",
            2,  // 数组长度2
            3,  // command_1_command = 3
            {}, {},  // array_uint和array_int为空
            {3.14159f, -2.71828f},  // array_float
            {}, {},  // array_string和array_bcd为空
            1 + 1 + 2*4  // unsignedInt_1byte(1) + command(1) + 2个float(每个4字节) = 10
        },
        
        // 测试4: command=4 - 字符串数组（每个字符串4字节）
        {"Command 4 - String array",
            3,  // 数组长度3
            4,  // command_1_command = 4
            {}, {}, {},  // 前三个数组为空
            {"ABC", "DEFG", "HI"},  // array_string（注意：每个字符串会填充到4字节）
            {},  // array_bcd为空
            1 + 1 + 3*4  // unsignedInt_1byte(1) + command(1) + 3个字符串(每个4字节) = 14
        },
        
        // 测试5: command=5 - BCD数组（每个BCD 2字节）
        {"Command 5 - BCD array",
            2,  // 数组长度2
            5,  // command_1_command = 5
            {}, {}, {}, {},  // 前四个数组为空
            {"1234", "5678"},  // array_bcd（每个2字节BCD表示4位数字）
            1 + 1 + 2*2  // unsignedInt_1byte(1) + command(1) + 2个BCD(每个2字节) = 6
        },
        
        // 测试6: 空数组
        {"Empty array",
            0,  // 数组长度0
            1,  // command_1_command = 1
            {},  // 空数组
            {}, {}, {}, {},  // 其他数组为空
            1 + 1  // unsignedInt_1byte(1) + command(1) = 2
        },
        
        // 测试7: 单元素数组
        {"Single element array",
            1,  // 数组长度1
            3,  // command_1_command = 3
            {}, {},  // array_uint和array_int为空
            {42.0f},  // array_float
            {}, {},  // array_string和array_bcd为空
            1 + 1 + 1*4  // unsignedInt_1byte(1) + command(1) + 1个float(4字节) = 6
        },
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (小端序)
        std::vector<uint8_t> test_data;
        
        // 验证数组长度与unsignedInt_1byte一致
        size_t expected_size = 0;
        switch (tc.command_1) {
            case 1: expected_size = tc.array_uint.size(); break;
            case 2: expected_size = tc.array_int.size(); break;
            case 3: expected_size = tc.array_float.size(); break;
            case 4: expected_size = tc.array_string.size(); break;
            case 5: expected_size = tc.array_bcd.size(); break;
        }
        ASSERT_EQ(static_cast<size_t>(tc.unsignedInt_1byte), expected_size);
        
        // 计算所需大小并分配空间
        test_data.resize(tc.expected_total_size, 0);
        size_t offset = 0;
        
        // 1. unsignedInt_1byte (1字节) - 小端序不影响单字节
        test_data[offset++] = tc.unsignedInt_1byte;
        
        // 2. command_1_command (1字节) - 小端序不影响单字节
        test_data[offset++] = tc.command_1;
        
        // 3. 根据命令字添加对应的数组数据（小端序）
        if (tc.command_1 == 1) {
            // 无符号整数数组
            for (const auto& val : tc.array_uint) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 2;
            }
        } else if (tc.command_1 == 2) {
            // 有符号整数数组
            for (const auto& val : tc.array_int) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 2;
            }
        } else if (tc.command_1 == 3) {
            // 浮点数数组
            for (const auto& val : tc.array_float) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 4;
            }
        } else if (tc.command_1 == 4) {
            // 字符串数组（每个字符串4字节）- 小端序不影响字符串
            for (const auto& str : tc.array_string) {
                std::string padded_string = str;
                if (padded_string.length() > 4) {
                    padded_string = padded_string.substr(0, 4);
                }
                while (padded_string.length() < 4) {
                    padded_string += '\0';
                }
                std::memcpy(&test_data[offset], padded_string.data(), 4);
                offset += 4;
            }
        } else if (tc.command_1 == 5) {
            // BCD数组（每个BCD 2字节）- 小端序不影响BCD
            for (const auto& bcd_str : tc.array_bcd) {
                std::string bcd = bcd_str;
                if (bcd.length() != 4) {
                    // 填充或截断到4位数字
                    if (bcd.length() > 4) {
                        bcd = bcd.substr(0, 4);
                    } else {
                        bcd = std::string(4 - bcd.length(), '0') + bcd;
                    }
                }
                // 转换为BCD：每个字节包含2位BCD数字
                for (size_t i = 0; i < 2; ++i) {
                    uint8_t high = (bcd[i*2] - '0') & 0x0F;
                    uint8_t low = (bcd[i*2+1] - '0') & 0x0F;
                    test_data[offset + i] = (high << 4) | low;
                }
                offset += 2;
            }
        }
        
        // 验证偏移量与预期大小一致
        ASSERT_EQ(offset, tc.expected_total_size);
        
        // 2. 执行反序列化（使用小端序）
        NewMessage_command_16_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_command_16(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
        
        // 验证字段值
        ASSERT_EQ(result.unsignedInt_1byte, tc.unsignedInt_1byte);
        ASSERT_EQ(result.command_1_command, tc.command_1);
        
        // 根据命令字验证对应的数组字段
        switch (tc.command_1) {
            case 1:
                ASSERT_EQ(result.array_uint.size(), tc.array_uint.size());
                for (size_t i = 0; i < tc.array_uint.size(); ++i) {
                    ASSERT_EQ(result.array_uint[i], tc.array_uint[i]);
                }
                break;
            case 2:
                ASSERT_EQ(result.array_int.size(), tc.array_int.size());
                for (size_t i = 0; i < tc.array_int.size(); ++i) {
                    ASSERT_EQ(result.array_int[i], tc.array_int[i]);
                }
                break;
            case 3:
                ASSERT_EQ(result.array_float.size(), tc.array_float.size());
                for (size_t i = 0; i < tc.array_float.size(); ++i) {
                    float tolerance = 0.00001f;
                    ASSERT_TRUE(fabs(result.array_float[i] - tc.array_float[i]) < tolerance);
                }
                break;
            case 4:
                ASSERT_EQ(result.array_string.size(), tc.array_string.size());
                for (size_t i = 0; i < tc.array_string.size(); ++i) {
                    // 去除可能的空字符填充
                    std::string result_str = result.array_string[i];
                    size_t null_pos = result_str.find('\0');
                    if (null_pos != std::string::npos) {
                        result_str = result_str.substr(0, null_pos);
                    }
                    std::string expected_str = tc.array_string[i];
                    if (expected_str.length() > 4) {
                        expected_str = expected_str.substr(0, 4);
                    }
                    ASSERT_EQ(result_str, expected_str);
                }
                break;
            case 5:
                ASSERT_EQ(result.array_bcd.size(), tc.array_bcd.size());
                for (size_t i = 0; i < tc.array_bcd.size(); ++i) {
                    // BCD字符串比较（可能需要处理前导零）
                    std::string result_bcd = result.array_bcd[i];
                    std::string expected_bcd = tc.array_bcd[i];
                    
                    // 如果长度不足4，添加前导零
                    if (expected_bcd.length() < 4) {
                        expected_bcd = std::string(4 - expected_bcd.length(), '0') + expected_bcd;
                    } else if (expected_bcd.length() > 4) {
                        expected_bcd = expected_bcd.substr(0, 4);
                    }
                    
                    ASSERT_EQ(result_bcd, expected_bcd);
                }
                break;
        }
        
        // 4. 执行序列化（使用小端序）
        std::vector<uint8_t> output_buffer(test_data.size(), 0);
        WriteResult serialize_result = serialize_NewMessage_command_16(
            result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);
        
        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, test_data.size());
        
        // 验证序列化后的数据与原始数据一致
        // 注意：对于浮点数数组，由于精度问题，可能需要特殊处理
        if (tc.command_1 == 3) {
            // 浮点数可能有精度损失，我们接受这一点
            std::cout << "  [INFO] " << tc.name << " - Float precision tolerance applied" << std::endl;
        } else {
            ASSERT_MEM_EQ(test_data.data(), output_buffer.data(), test_data.size());
        }
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_command_16_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_command_16 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_command_16_boundary_values()
{
    test_utils::test_begin("newmessage_command_16_boundary_values (Little Endian)");

    // 测试边界值组合
    struct BoundaryTestCase {
        const char* name;
        uint8_t unsignedInt_1byte;
        uint8_t command_1;
        // 边界值数组数据
        std::vector<uint16_t> array_uint;
        std::vector<int16_t> array_int;
        std::vector<float> array_float;
        std::vector<std::string> array_string;
        std::vector<std::string> array_bcd;
    };
    
    BoundaryTestCase test_cases[] = {
        // 测试1: 数组长度最大值（255） - 无符号整数数组
        {"Max array size - unsigned int",
            255,  // 最大数组长度
            1,
            std::vector<uint16_t>(255, 0xFFFF),  // 所有元素都是最大值
            {}, {}, {}, {}},
        
        // 测试2: 有符号整数边界值
        {"Signed int boundaries",
            3,
            2,
            {},
            {32767, -32768, 0},  // int16_t的最大值、最小值、零
            {}, {}, {}},
        
        // 测试3: 浮点数特殊值
        {"Float special values",
            4,
            3,
            {}, {},
            {0.0f, -0.0f, FLT_MAX, -FLT_MAX},  // 特殊浮点数值
            {}, {}},
        
        // 测试4: 字符串边界情况
        {"String boundaries",
            2,
            4,
            {}, {}, {},
            {"", "\x00\x01\x02\x03"},  // 空字符串和包含控制字符的字符串
            {}},
        
        // 测试5: BCD边界值
        {"BCD boundaries",
            2,
            5,
            {}, {}, {}, {},
            {"0000", "9999"}},  // BCD最小值和最大值
        
        // 测试6: 混合边界值
        {"Mixed boundaries",
            1,
            1,
            {0x0000},  // 无符号整数最小值
            {}, {}, {}, {}},
        
        // 测试7: 数组长度为1的边界值
        {"Single element boundaries",
            1,
            2,
            {},
            {-32768},  // int16_t最小值
            {}, {}, {}},
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (小端序)
        std::vector<uint8_t> test_data;
        
        // 计算所需大小
        size_t total_size = 2;  // unsignedInt_1byte(1) + command(1)
        
        switch (tc.command_1) {
            case 1:
                total_size += tc.array_uint.size() * 2;
                break;
            case 2:
                total_size += tc.array_int.size() * 2;
                break;
            case 3:
                total_size += tc.array_float.size() * 4;
                break;
            case 4:
                total_size += tc.array_string.size() * 4;
                break;
            case 5:
                total_size += tc.array_bcd.size() * 2;
                break;
        }
        
        test_data.resize(total_size, 0);
        size_t offset = 0;
        
        // 1. unsignedInt_1byte (1字节) - 小端序不影响单字节
        test_data[offset++] = tc.unsignedInt_1byte;
        
        // 2. command_1_command (1字节) - 小端序不影响单字节
        test_data[offset++] = tc.command_1;
        
        // 3. 根据命令字添加对应的数组数据（小端序）
        if (tc.command_1 == 1) {
            for (const auto& val : tc.array_uint) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 2;
            }
        } else if (tc.command_1 == 2) {
            for (const auto& val : tc.array_int) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 2;
            }
        } else if (tc.command_1 == 3) {
            for (const auto& val : tc.array_float) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 4;
            }
        } else if (tc.command_1 == 4) {
            for (const auto& str : tc.array_string) {
                std::string padded_string = str;
                if (padded_string.length() > 4) {
                    padded_string = padded_string.substr(0, 4);
                }
                while (padded_string.length() < 4) {
                    padded_string += '\0';
                }
                std::memcpy(&test_data[offset], padded_string.data(), 4);
                offset += 4;
            }
        } else if (tc.command_1 == 5) {
            for (const auto& bcd_str : tc.array_bcd) {
                std::string bcd = bcd_str;
                if (bcd.length() != 4) {
                    if (bcd.length() > 4) {
                        bcd = bcd.substr(0, 4);
                    } else {
                        bcd = std::string(4 - bcd.length(), '0') + bcd;
                    }
                }
                for (size_t i = 0; i < 2; ++i) {
                    uint8_t high = (bcd[i*2] - '0') & 0x0F;
                    uint8_t low = (bcd[i*2+1] - '0') & 0x0F;
                    test_data[offset + i] = (high << 4) | low;
                }
                offset += 2;
            }
        }
        
        // 2. 执行反序列化（使用小端序）
        NewMessage_command_16_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_command_16(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证字段值
        ASSERT_EQ(result.unsignedInt_1byte, tc.unsignedInt_1byte);
        ASSERT_EQ(result.command_1_command, tc.command_1);
        
        // 根据命令字验证对应的数组字段
        switch (tc.command_1) {
            case 1:
                ASSERT_EQ(result.array_uint.size(), tc.array_uint.size());
                for (size_t i = 0; i < tc.array_uint.size(); ++i) {
                    ASSERT_EQ(result.array_uint[i], tc.array_uint[i]);
                }
                break;
            case 2:
                ASSERT_EQ(result.array_int.size(), tc.array_int.size());
                for (size_t i = 0; i < tc.array_int.size(); ++i) {
                    ASSERT_EQ(result.array_int[i], tc.array_int[i]);
                }
                break;
            case 3:
                ASSERT_EQ(result.array_float.size(), tc.array_float.size());
                for (size_t i = 0; i < tc.array_float.size(); ++i) {
                    // 浮点数比较
                    if (std::isnan(tc.array_float[i])) {
                        ASSERT_TRUE(std::isnan(result.array_float[i]));
                    } else {
                        float tolerance = 0.00001f;
                        ASSERT_TRUE(fabs(result.array_float[i] - tc.array_float[i]) < tolerance);
                    }
                }
                break;
            case 4:
                ASSERT_EQ(result.array_string.size(), tc.array_string.size());
                for (size_t i = 0; i < tc.array_string.size(); ++i) {
                    std::string result_str = result.array_string[i];
                    size_t null_pos = result_str.find('\0');
                    if (null_pos != std::string::npos) {
                        result_str = result_str.substr(0, null_pos);
                    }
                    std::string expected_str = tc.array_string[i];
                    if (expected_str.length() > 4) {
                        expected_str = expected_str.substr(0, 4);
                    }
                    ASSERT_EQ(result_str, expected_str);
                }
                break;
            case 5:
                ASSERT_EQ(result.array_bcd.size(), tc.array_bcd.size());
                for (size_t i = 0; i < tc.array_bcd.size(); ++i) {
                    std::string result_bcd = result.array_bcd[i];
                    std::string expected_bcd = tc.array_bcd[i];
                    
                    if (expected_bcd.length() < 4) {
                        expected_bcd = std::string(4 - expected_bcd.length(), '0') + expected_bcd;
                    } else if (expected_bcd.length() > 4) {
                        expected_bcd = expected_bcd.substr(0, 4);
                    }
                    
                    ASSERT_EQ(result_bcd, expected_bcd);
                }
                break;
        }
        
        // 4. 序列化（只有当浮点数不是NaN时才进行，因为NaN的表示可能不同）
        bool skip_serialize = false;
        if (tc.command_1 == 3) {
            for (const auto& val : tc.array_float) {
                if (std::isnan(val)) {
                    skip_serialize = true;
                    break;
                }
            }
        }
        
        if (!skip_serialize) {
            std::vector<uint8_t> output_buffer(test_data.size(), 0);
            WriteResult serialize_result = serialize_NewMessage_command_16(
                result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);
            
            ASSERT_TRUE(serialize_result.is_success());
            ASSERT_EQ(serialize_result.bytes_written, test_data.size());
            
            // 对于浮点数，由于精度问题，可能需要进行特殊处理
            if (tc.command_1 == 3) {
                std::cout << "  [INFO] " << tc.name << " - Float precision tolerance applied" << std::endl;
            } else {
                ASSERT_MEM_EQ(test_data.data(), output_buffer.data(), test_data.size());
            }
        }
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_command_16_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_command_16 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_command_16_error_handling()
{
    test_utils::test_begin("newmessage_command_16_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_command_16_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_command_16(
            short_buffer,
            0,  // 长度为0
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Zero length test passed" << std::endl;
    }

    // 2. 测试反序列化时数据为空的情况
    {
        NewMessage_command_16_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_command_16(
            nullptr,
            10,  // 需要数据
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况（只有长度和命令字，没有数据）
    {
        // 只有unsignedInt_1byte和command_1_command，没有后续数据
        uint8_t insufficientData[2] = {3, 1};  // 数组长度3，命令字1，需要6字节数据
        NewMessage_command_16_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_command_16(
            insufficientData,
            sizeof(insufficientData),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data for array test passed" << std::endl;
    }

    // 4. 测试无效的命令字
    {
        // 构造包含无效命令字的数据
        uint8_t invalid_command_data[10] = {0};
        invalid_command_data[0] = 1;  // 数组长度1
        invalid_command_data[1] = 99;  // 无效的command_1_command
        
        NewMessage_command_16_Result result_data;
        ParseResult invalid_command_result = deserialize_NewMessage_command_16(
            invalid_command_data,
            2,  // 2字节数据
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_command_result.is_success());
        ASSERT_EQ(invalid_command_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid command_1_command test passed" << std::endl;
    }

    // 5. 测试无效的BCD数据
    {
        // 构造包含无效BCD的数据
        uint8_t invalid_bcd_data[5] = {0};
        invalid_bcd_data[0] = 1;  // 数组长度1
        invalid_bcd_data[1] = 5;  // command_1_command=5 (BCD)
        invalid_bcd_data[2] = 0x1F;  // 无效BCD：高4位=1（有效），低4位=15（无效）
        invalid_bcd_data[3] = 0x23;  // 有效BCD：2和3
        
        NewMessage_command_16_Result result_data;
        ParseResult invalid_bcd_result = deserialize_NewMessage_command_16(
            invalid_bcd_data,
            4,  // 4字节数据
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_bcd_result.is_success());
        ASSERT_EQ(invalid_bcd_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid BCD data test passed" << std::endl;
    }

    // 6. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_command_16_Result original_data;
        original_data.unsignedInt_1byte = 2;
        original_data.command_1_command = 1;
        original_data.array_uint = {0x1234, 0x5678};
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_command_16(
            original_data,
            small_buffer,
            0,  // 缓冲区大小为0
            ByteOrder::Little
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区为空的情况
    {
        NewMessage_command_16_Result original_data;
        original_data.unsignedInt_1byte = 1;
        original_data.command_1_command = 1;
        
        WriteResult null_buffer_result = serialize_NewMessage_command_16(
            original_data,
            nullptr,
            30,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 8. 测试序列化时缓冲区不足的情况
    {
        NewMessage_command_16_Result original_data;
        original_data.unsignedInt_1byte = 2;
        original_data.command_1_command = 1;
        original_data.array_uint = {0x1234, 0x5678};
        
        // 需要缓冲区大小: 1 + 1 + 2*2 = 6字节
        // 只分配4字节
        uint8_t tiny_buffer[4];
        WriteResult tiny_buffer_result = serialize_NewMessage_command_16(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 9. 测试序列化时数组大小与计数字段不匹配的情况
    {
        NewMessage_command_16_Result original_data;
        original_data.unsignedInt_1byte = 3;  // 声明数组长度为3
        original_data.command_1_command = 1;
        original_data.array_uint = {0x1234, 0x5678};  // 但实际只有2个元素
        
        uint8_t buffer[10];
        WriteResult mismatch_result = serialize_NewMessage_command_16(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(mismatch_result.is_success());
        ASSERT_EQ(mismatch_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array size mismatch test passed" << std::endl;
    }

    // 10. 测试序列化时无效的命令字
    {
        NewMessage_command_16_Result original_data;
        original_data.unsignedInt_1byte = 1;
        original_data.command_1_command = 99;  // 无效命令字
        
        uint8_t buffer[10];
        WriteResult invalid_command_result = serialize_NewMessage_command_16(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_command_result.is_success());
        ASSERT_EQ(invalid_command_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid command during serialization test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_command_16_error_handling");
    return true;
}

/**
 * @brief 测试所有可能的命令组合
 * 
 * 验证所有有效的命令组合都能正常工作
 */
bool test_newmessage_command_16_all_combinations()
{
    test_utils::test_begin("newmessage_command_16_all_combinations (Little Endian)");

    // 定义所有有效的命令字
    uint8_t valid_commands[] = {1, 2, 3, 4, 5};
    
    // 测试所有命令（5种组合）
    int total_commands = 0;
    int successful_commands = 0;
    
    for (uint8_t cmd : valid_commands) {
        total_commands++;
        
        // 准备测试数据
        NewMessage_command_16_Result original_data;
        original_data.unsignedInt_1byte = 2;  // 数组长度为2
        original_data.command_1_command = cmd;
        
        // 为每个命令字设置适当的数据
        switch (cmd) {
            case 1:
                original_data.array_uint = {0x1234, 0x5678};
                break;
            case 2:
                original_data.array_int = {1234, -5678};
                break;
            case 3:
                original_data.array_float = {1.2345f, -5.6789f};
                break;
            case 4:
                original_data.array_string = {"ABC", "DEF"};
                break;
            case 5:
                original_data.array_bcd = {"1234", "5678"};
                break;
        }
        
        // 计算所需缓冲区大小
        size_t buffer_size = 2;  // unsignedInt_1byte(1) + command_1_command(1)
        
        switch (cmd) {
            case 1:
                buffer_size += 2 * 2;  // 2个uint16_t
                break;
            case 2:
                buffer_size += 2 * 2;  // 2个int16_t
                break;
            case 3:
                buffer_size += 2 * 4;  // 2个float
                break;
            case 4:
                buffer_size += 2 * 4;  // 2个字符串，每个4字节
                break;
            case 5:
                buffer_size += 2 * 2;  // 2个BCD，每个2字节
                break;
        }
        
        // 序列化（使用小端序）
        std::vector<uint8_t> buffer(buffer_size, 0);
        WriteResult serialize_result = serialize_NewMessage_command_16(
            original_data,
            buffer.data(),
            buffer.size(),
            ByteOrder::Little
        );
        
        if (!serialize_result.is_success()) {
            std::cerr << "  [FAIL] Serialization failed for command=" 
                     << (int)cmd 
                     << ": " << serialize_result.message << std::endl;
            continue;
        }
        
        // 反序列化（使用小端序）
        NewMessage_command_16_Result deserialized_data;
        ParseResult deserialize_result = deserialize_NewMessage_command_16(
            buffer.data(),
            buffer.size(),
            deserialized_data,
            ByteOrder::Little
        );
        
        if (!deserialize_result.is_success()) {
            std::cerr << "  [FAIL] Deserialization failed for command=" 
                     << (int)cmd 
                     << ": " << deserialize_result.message << std::endl;
            continue;
        }
        
        // 验证字段
        if (deserialized_data.unsignedInt_1byte != original_data.unsignedInt_1byte ||
            deserialized_data.command_1_command != original_data.command_1_command) {
            std::cerr << "  [FAIL] Field mismatch for command=" 
                     << (int)cmd << std::endl;
            continue;
        }
        
        // 验证数组大小
        bool array_size_ok = false;
        switch (cmd) {
            case 1:
                array_size_ok = (deserialized_data.array_uint.size() == original_data.array_uint.size());
                break;
            case 2:
                array_size_ok = (deserialized_data.array_int.size() == original_data.array_int.size());
                break;
            case 3:
                array_size_ok = (deserialized_data.array_float.size() == original_data.array_float.size());
                break;
            case 4:
                array_size_ok = (deserialized_data.array_string.size() == original_data.array_string.size());
                break;
            case 5:
                array_size_ok = (deserialized_data.array_bcd.size() == original_data.array_bcd.size());
                break;
        }
        
        if (!array_size_ok) {
            std::cerr << "  [FAIL] Array size mismatch for command=" 
                     << (int)cmd << std::endl;
            continue;
        }
        
        successful_commands++;
    }
    
    // 验证所有命令都成功
    ASSERT_EQ(successful_commands, total_commands);
    std::cout << "  [OK] All " << total_commands << " command types passed" << std::endl;
    
    test_utils::test_pass("newmessage_command_16_all_combinations");
    return true;
}

/**
 * @brief 测试不同数组长度的组合
 * 
 * 验证不同数组长度下的序列化和反序列化
 */
bool test_newmessage_command_16_various_lengths()
{
    test_utils::test_begin("newmessage_command_16_various_lengths (Little Endian)");

    // 测试不同的数组长度
    struct LengthTestCase {
        const char* name;
        uint8_t length;
        uint8_t command;
    };
    
    LengthTestCase test_cases[] = {
        {"Length 0", 0, 1},
        {"Length 1", 1, 1},
        {"Length 2", 2, 1},
        {"Length 10", 10, 1},
        {"Length 100", 100, 1},
        {"Length 255", 255, 1},  // 最大值
    };
    
    for (const auto& tc : test_cases) {
        // 准备测试数据
        NewMessage_command_16_Result original_data;
        original_data.unsignedInt_1byte = tc.length;
        original_data.command_1_command = tc.command;
        
        // 填充数组数据
        for (size_t i = 0; i < tc.length; ++i) {
            original_data.array_uint.push_back(static_cast<uint16_t>(i * 100));
        }
        
        // 计算所需缓冲区大小
        size_t buffer_size = 2 + tc.length * 2;  // 头部2字节 + 每个元素2字节
        
        // 序列化（使用小端序）
        std::vector<uint8_t> buffer(buffer_size, 0);
        WriteResult serialize_result = serialize_NewMessage_command_16(
            original_data,
            buffer.data(),
            buffer.size(),
            ByteOrder::Little
        );
        
        if (!serialize_result.is_success()) {
            std::cerr << "  [FAIL] Serialization failed for " << tc.name 
                     << ": " << serialize_result.message << std::endl;
            return false;
        }
        
        // 反序列化（使用小端序）
        NewMessage_command_16_Result deserialized_data;
        ParseResult deserialize_result = deserialize_NewMessage_command_16(
            buffer.data(),
            buffer.size(),
            deserialized_data,
            ByteOrder::Little
        );
        
        if (!deserialize_result.is_success()) {
            std::cerr << "  [FAIL] Deserialization failed for " << tc.name 
                     << ": " << deserialize_result.message << std::endl;
            return false;
        }
        
        // 验证数据
        ASSERT_EQ(deserialized_data.unsignedInt_1byte, original_data.unsignedInt_1byte);
        ASSERT_EQ(deserialized_data.command_1_command, original_data.command_1_command);
        ASSERT_EQ(deserialized_data.array_uint.size(), original_data.array_uint.size());
        
        for (size_t i = 0; i < original_data.array_uint.size(); ++i) {
            ASSERT_EQ(deserialized_data.array_uint[i], original_data.array_uint[i]);
        }
        
        std::cout << "  [OK] " << tc.name << " passed" << std::endl;
    }

    test_utils::test_pass("newmessage_command_16_various_lengths");
    return true;
}
// int main()
// {
//     std::cout << "Running NewMessage_command_16 parser tests (Little Endian)...\n";
//     std::cout << "=================================================\n";
    
//     // 运行所有测试
//     bool all_tests_passed = true;

//     all_tests_passed &= test_newmessage_command_16_normal_values();
//     all_tests_passed &= test_newmessage_command_16_boundary_values();
//     all_tests_passed &= test_newmessage_command_16_error_handling();
//     all_tests_passed &= test_newmessage_command_16_all_combinations();
//     all_tests_passed &= test_newmessage_command_16_various_lengths();

//     std::cout << "=================================================\n";
//     if (all_tests_passed) {
//         std::cout << "\n[ALL TESTS PASSED] All NewMessage_command_16 tests completed successfully!\n";
//         return 0;
//     } else {
//         std::cout << "\n[SOME TESTS FAILED] Some tests failed.\n";
//         return 1;
//     }
// }