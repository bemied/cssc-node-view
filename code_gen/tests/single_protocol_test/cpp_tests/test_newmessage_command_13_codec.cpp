// test_newmessage_command_13_codec.cpp
// 大端序下，对命令字进行测试。主要测试数组字段作为分支，数组字段嵌套其它字段。
// 数组属性为固定元素个数，这里设置为3。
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
#include "newmessage_command_13_codec.h"
#include "protocol_timestamp.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_command_13 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_command_13_normal_values()
{
    test_utils::test_begin("newmessage_command_13_normal_values (Big Endian)");

    // 1. 测试每个命令字对应的数据字段
    struct TestCase {
        const char* name;
        uint8_t command_1;
        // 命令1对应的数据
        std::vector<uint16_t> array_uint;
        std::vector<int16_t> array_int;
        std::vector<float> array_float;
        std::vector<std::string> array_string;
        std::vector<std::string> array_bcd;
        std::vector<uint64_t> array_timestamp;
        size_t expected_total_size;  // 预期总字节数
    };
    
    TestCase test_cases[] = {
        // 测试1: command_1=1 - array_uint
        {"Command 1 - array_uint",
            1,  // command_1_command
            {0x1234, 0x5678, 0x9ABC},  // array_uint
            {}, {}, {}, {}, {},
            7  // 总字节数: 命令1(1) + 3个uint16_t(2*3) = 7
        },
        
        // 测试2: command_1=2 - array_int
        {"Command 2 - array_int",
            2,  // command_1_command
            {},
            {1000, -2000, 3000},  // array_int
            {}, {}, {}, {},
            7  // 总字节数: 命令1(1) + 3个int16_t(2*3) = 7
        },
        
        // 测试3: command_1=3 - array_float
        {"Command 3 - array_float",
            3,  // command_1_command
            {}, {},
            {1.234f, 5.678f, 9.012f},  // array_float
            {}, {}, {},
            13  // 总字节数: 命令1(1) + 3个float(4*3) = 13
        },
        
        // 测试4: command_1=4 - array_string
        {"Command 4 - array_string",
            4,  // command_1_command
            {}, {}, {},
            {"AB", "CD", "EF"},  // array_string (每个字符串2字节)
            {}, {},
            7  // 总字节数: 命令1(1) + 3个字符串(2*3) = 7
        },
        
        // 测试5: command_1=5 - array_bcd
        {"Command 5 - array_bcd",
            5,  // command_1_command
            {}, {}, {}, {},
            {"1234", "5678", "9012"},  // array_bcd (每个BCD 2字节，表示4位数字)
            {},
            7  // 总字节数: 命令1(1) + 3个BCD(2*3) = 7
        },
        
        // 测试6: command_1=6 - array_timestamp
        {"Command 6 - array_timestamp",
            6,  // command_1_command
            {}, {}, {}, {}, {},
            {1000ULL * 1000000, 2000ULL * 1000000, 3000ULL * 1000000},  // 纳秒值 (1ms, 2ms, 3ms)
            25  // 总字节数: 命令1(1) + 3个uint64_t(8*3) = 25
        },
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (大端序)
        std::vector<uint8_t> test_data;
        
        // 计算所需大小并分配空间
        size_t total_size = 1;  // command_1byte
        
        // 根据命令字计算数据大小
        if (tc.command_1 == 1) {
            total_size += 2 * 3;  // 3个uint16_t
        } else if (tc.command_1 == 2) {
            total_size += 2 * 3;  // 3个int16_t
        } else if (tc.command_1 == 3) {
            total_size += 4 * 3;  // 3个float
        } else if (tc.command_1 == 4) {
            total_size += 2 * 3;  // 3个字符串，每个2字节
        } else if (tc.command_1 == 5) {
            total_size += 2 * 3;  // 3个BCD，每个2字节
        } else if (tc.command_1 == 6) {
            total_size += 8 * 3;  // 3个uint64_t
        }
        
        // 验证预期大小
        ASSERT_EQ(total_size, tc.expected_total_size);
        
        test_data.resize(total_size, 0);
        size_t offset = 0;
        
        // 1. command_1 (1字节)
        test_data[offset++] = tc.command_1;
        
        // 根据command_1的值添加对应的数据
        if (tc.command_1 == 1) {
            // array_uint - 3个uint16_t
            for (const auto& val : tc.array_uint) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Big);
                offset += 2;
            }
        } else if (tc.command_1 == 2) {
            // array_int - 3个int16_t
            for (const auto& val : tc.array_int) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Big);
                offset += 2;
            }
        } else if (tc.command_1 == 3) {
            // array_float - 3个float
            for (const auto& val : tc.array_float) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Big);
                offset += 4;
            }
        } else if (tc.command_1 == 4) {
            // array_string - 3个字符串，每个2字节
            for (const auto& str : tc.array_string) {
                std::string padded_string = str;
                if (padded_string.length() > 2) {
                    padded_string = padded_string.substr(0, 2);
                }
                while (padded_string.length() < 2) {
                    padded_string += '\0';
                }
                std::memcpy(&test_data[offset], padded_string.data(), 2);
                offset += 2;
            }
        } else if (tc.command_1 == 5) {
            // array_bcd - 3个BCD，每个2字节(4位数字)
            for (const auto& bcd : tc.array_bcd) {
                std::string bcd_str = bcd;
                if (bcd_str.length() != 4) {
                    bcd_str = "0000";  // 默认值
                }
                // 转换为BCD：每个字节包含2位BCD数字
                for (size_t i = 0; i < 2; ++i) {
                    uint8_t high = (bcd_str[i*2] - '0') & 0x0F;
                    uint8_t low = (bcd_str[i*2+1] - '0') & 0x0F;
                    test_data[offset + i] = (high << 4) | low;
                }
                offset += 2;
            }
        } else if (tc.command_1 == 6) {
            // array_timestamp - 3个uint64_t (协议中是毫秒，需要转换为纳秒)
            for (const auto& ts : tc.array_timestamp) {
                // 时间戳在协议中是毫秒，但我们需要转换回毫秒进行序列化
                uint64_t millis = protocol_timestamp::nanos_to_millis(ts);
                write_with_byte_order(&test_data[offset], millis, ByteOrder::Big);
                offset += 8;
            }
        }
        
        // 2. 执行反序列化
        NewMessage_command_13_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_command_13(
            test_data.data(), test_data.size(), result, ByteOrder::Big);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
        
        // 验证命令字
        ASSERT_EQ(result.command_1_command, tc.command_1);
        
        // 根据命令字验证对应的数据字段
        if (tc.command_1 == 1) {
            ASSERT_EQ(result.array_uint.size(), 3);
            for (size_t i = 0; i < 3; ++i) {
                ASSERT_EQ(result.array_uint[i], tc.array_uint[i]);
            }
        } else if (tc.command_1 == 2) {
            ASSERT_EQ(result.array_int.size(), 3);
            for (size_t i = 0; i < 3; ++i) {
                ASSERT_EQ(result.array_int[i], tc.array_int[i]);
            }
        } else if (tc.command_1 == 3) {
            ASSERT_EQ(result.array_float.size(), 3);
            float tolerance = 0.00001f;
            for (size_t i = 0; i < 3; ++i) {
                ASSERT_TRUE(fabs(result.array_float[i] - tc.array_float[i]) < tolerance);
            }
        } else if (tc.command_1 == 4) {
            ASSERT_EQ(result.array_string.size(), 3);
            for (size_t i = 0; i < 3; ++i) {
                // 去除可能的空字符填充
                std::string result_string = result.array_string[i];
                size_t null_pos = result_string.find('\0');
                if (null_pos != std::string::npos) {
                    result_string = result_string.substr(0, null_pos);
                }
                std::string expected_string = tc.array_string[i];
                if (expected_string.length() > 2) {
                    expected_string = expected_string.substr(0, 2);
                }
                ASSERT_EQ(result_string, expected_string);
            }
        } else if (tc.command_1 == 5) {
            ASSERT_EQ(result.array_bcd.size(), 3);
            for (size_t i = 0; i < 3; ++i) {
                ASSERT_EQ(result.array_bcd[i], tc.array_bcd[i]);
            }
        } else if (tc.command_1 == 6) {
            ASSERT_EQ(result.array_timestamp.size(), 3);
            for (size_t i = 0; i < 3; ++i) {
                // 时间戳可能有微小误差（毫秒到纳秒的转换）
                uint64_t tolerance = 1000000;  // 1毫秒的误差范围
                ASSERT_TRUE(llabs((int64_t)result.array_timestamp[i] - (int64_t)tc.array_timestamp[i]) < tolerance);
            }
        }
        
        // 4. 执行序列化
        std::vector<uint8_t> output_buffer(test_data.size(), 0);
        WriteResult serialize_result = serialize_NewMessage_command_13(
            result, output_buffer.data(), output_buffer.size(), ByteOrder::Big);
        
        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, test_data.size());
        
        // 验证序列化后的数据与原始数据一致
        // 注意：对于浮点数和时间戳，可能会有精度损失，所以需要特殊处理
        if (tc.command_1 == 3 || tc.command_1 == 6) {
            // 对于浮点数和时间戳，重新解析并比较
            NewMessage_command_13_Result result2;
            ParseResult deserialize_result2 = deserialize_NewMessage_command_13(
                output_buffer.data(), output_buffer.size(), result2, ByteOrder::Big);
            ASSERT_TRUE(deserialize_result2.is_success());
            
            // 验证反序列化后的数据与原始结果一致
            ASSERT_EQ(result2.command_1_command, result.command_1_command);
            if (tc.command_1 == 3) {
                float tolerance = 0.00001f;
                for (size_t i = 0; i < 3; ++i) {
                    ASSERT_TRUE(fabs(result2.array_float[i] - result.array_float[i]) < tolerance);
                }
            } else if (tc.command_1 == 6) {
                uint64_t tolerance = 1000000;  // 1毫秒的误差范围
                for (size_t i = 0; i < 3; ++i) {
                    ASSERT_TRUE(llabs((int64_t)result2.array_timestamp[i] - (int64_t)result.array_timestamp[i]) < tolerance);
                }
            }
        } else {
            // 对于其他类型，可以直接比较二进制数据
            ASSERT_MEM_EQ(test_data.data(), output_buffer.data(), test_data.size());
        }
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_command_13_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_command_13 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_command_13_boundary_values()
{
    test_utils::test_begin("newmessage_command_13_boundary_values (Big Endian)");

    // 测试边界值组合
    struct BoundaryTestCase {
        const char* name;
        uint8_t command_1;
        // 命令1的边界值
        std::vector<uint16_t> array_uint;
        std::vector<int16_t> array_int;
        std::vector<float> array_float;
        std::vector<std::string> array_string;
        std::vector<std::string> array_bcd;
        std::vector<uint64_t> array_timestamp;
    };
    
    BoundaryTestCase test_cases[] = {
        // 测试1: 最小值边界
        {"Min values",
            1,
            {0x0000, 0x0000, 0x0000},  // array_uint
            {}, {}, {}, {}, {}},
        
        // 测试2: 最大值边界
        {"Max values",
            1,
            {0xFFFF, 0xFFFF, 0xFFFF},  // array_uint
            {}, {}, {}, {}, {}},
        
        // 测试3: 有符号整数边界
        {"Signed int boundaries",
            2,
            {},
            {-32768, 0, 32767},  // array_int
            {}, {}, {}, {}},
        
        // 测试4: 浮点数特殊值
        {"Float special values",
            3,
            {}, {},
            {0.0f, -FLT_MAX, FLT_MAX},  // array_float
            {}, {}, {}},
        
        // 测试5: 字符串边界
        {"String boundaries",
            4,
            {}, {}, {},
            {"\x00\x01", "\xFF\xFE", "AB"},  // array_string
            {}, {}},
        
        // 测试6: BCD边界
        {"BCD boundaries",
            5,
            {}, {}, {}, {},
            {"0000", "9999", "1234"},  // array_bcd
            {}},
        
        // 测试7: 时间戳边界
        {"Timestamp boundaries",
            6,
            {}, {}, {}, {}, {},
            {0ULL, 1000ULL * 1000000, 0ULL}},  // array_timestamp (注意最后一个可能溢出)
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (大端序)
        std::vector<uint8_t> test_data;
        
        // 计算所需大小
        size_t total_size = 1;  // command_1
        
        // 根据命令字计算数据大小
        if (tc.command_1 == 1) {
            total_size += 2 * 3;  // 3个uint16_t
        } else if (tc.command_1 == 2) {
            total_size += 2 * 3;  // 3个int16_t
        } else if (tc.command_1 == 3) {
            total_size += 4 * 3;  // 3个float
        } else if (tc.command_1 == 4) {
            total_size += 2 * 3;  // 3个字符串，每个2字节
        } else if (tc.command_1 == 5) {
            total_size += 2 * 3;  // 3个BCD，每个2字节
        } else if (tc.command_1 == 6) {
            total_size += 8 * 3;  // 3个uint64_t
        }
        
        test_data.resize(total_size, 0);
        size_t offset = 0;
        
        // 填充测试数据
        test_data[offset++] = tc.command_1;
        
        if (tc.command_1 == 1) {
            // array_uint
            for (const auto& val : tc.array_uint) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Big);
                offset += 2;
            }
        } else if (tc.command_1 == 2) {
            // array_int
            for (const auto& val : tc.array_int) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Big);
                offset += 2;
            }
        } else if (tc.command_1 == 3) {
            // array_float
            for (const auto& val : tc.array_float) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Big);
                offset += 4;
            }
        } else if (tc.command_1 == 4) {
            // array_string
            for (const auto& str : tc.array_string) {
                std::string padded_string = str;
                if (padded_string.length() > 2) {
                    padded_string = padded_string.substr(0, 2);
                }
                while (padded_string.length() < 2) {
                    padded_string += '\0';
                }
                std::memcpy(&test_data[offset], padded_string.data(), 2);
                offset += 2;
            }
        } else if (tc.command_1 == 5) {
            // array_bcd
            for (const auto& bcd : tc.array_bcd) {
                std::string bcd_str = bcd;
                if (bcd_str.length() != 4) {
                    bcd_str = "0000";
                }
                for (size_t i = 0; i < 2; ++i) {
                    uint8_t high = (bcd_str[i*2] - '0') & 0x0F;
                    uint8_t low = (bcd_str[i*2+1] - '0') & 0x0F;
                    test_data[offset + i] = (high << 4) | low;
                }
                offset += 2;
            }
        } else if (tc.command_1 == 6) {
            // array_timestamp - 注意最后一个值可能溢出，需要处理
            for (size_t i = 0; i < tc.array_timestamp.size(); ++i) {
                uint64_t millis = protocol_timestamp::nanos_to_millis(tc.array_timestamp[i]);
                write_with_byte_order(&test_data[offset], millis, ByteOrder::Big);
                offset += 8;
            }
        }
        
        // 2. 执行反序列化
        NewMessage_command_13_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_command_13(
            test_data.data(), test_data.size(), result, ByteOrder::Big);
        
        // 3. 验证反序列化结果
        if (tc.name == std::string("Timestamp boundaries") && tc.array_timestamp[2] == UINT64_MAX) {
            // UINT64_MAX 可能无法转换为毫秒，期望解析失败
            ASSERT_FALSE(deserialize_result.is_success());
            std::cout << "  [OK] " << tc.name << " - Expected overflow error" << std::endl;
        } else {
            ASSERT_TRUE(deserialize_result.is_success());
            
            // 验证命令字
            ASSERT_EQ(result.command_1_command, tc.command_1);
            
            // 根据命令字验证对应的数据字段
            if (tc.command_1 == 1) {
                ASSERT_EQ(result.array_uint.size(), 3);
                for (size_t i = 0; i < 3; ++i) {
                    ASSERT_EQ(result.array_uint[i], tc.array_uint[i]);
                }
            } else if (tc.command_1 == 2) {
                ASSERT_EQ(result.array_int.size(), 3);
                for (size_t i = 0; i < 3; ++i) {
                    ASSERT_EQ(result.array_int[i], tc.array_int[i]);
                }
            } else if (tc.command_1 == 3) {
                ASSERT_EQ(result.array_float.size(), 3);
                // 浮点数比较
                float tolerance = 0.00001f;
                for (size_t i = 0; i < 3; ++i) {
                    if (std::isnan(tc.array_float[i])) {
                        ASSERT_TRUE(std::isnan(result.array_float[i]));
                    } else {
                        ASSERT_TRUE(fabs(result.array_float[i] - tc.array_float[i]) < tolerance);
                    }
                }
            } else if (tc.command_1 == 4) {
                ASSERT_EQ(result.array_string.size(), 3);
                for (size_t i = 0; i < 3; ++i) {
                    std::string result_string = result.array_string[i];
                    size_t null_pos = result_string.find('\0');
                    if (null_pos != std::string::npos) {
                        result_string = result_string.substr(0, null_pos);
                    }
                    std::string expected_string = tc.array_string[i];
                    if (expected_string.length() > 2) {
                        expected_string = expected_string.substr(0, 2);
                    }
                    ASSERT_EQ(result_string, expected_string);
                }
            } else if (tc.command_1 == 5) {
                ASSERT_EQ(result.array_bcd.size(), 3);
                for (size_t i = 0; i < 3; ++i) {
                    ASSERT_EQ(result.array_bcd[i], tc.array_bcd[i]);
                }
            } else if (tc.command_1 == 6) {
                ASSERT_EQ(result.array_timestamp.size(), 3);
                for (size_t i = 0; i < 3; ++i) {
                    if (i == 2 && tc.array_timestamp[i] == UINT64_MAX) {
                        // 已经处理过溢出情况
                    } else {
                        uint64_t tolerance = 1000000;  // 1毫秒的误差范围
                        ASSERT_TRUE(llabs((int64_t)result.array_timestamp[i] - (int64_t)tc.array_timestamp[i]) < tolerance);
                    }
                }
            }
            
            // 4. 序列化（只有当浮点数不是NaN且时间戳没有溢出时才进行）
            bool skip_serialization = false;
            if (tc.command_1 == 3) {
                for (const auto& f : tc.array_float) {
                    if (std::isnan(f)) {
                        skip_serialization = true;
                        break;
                    }
                }
            } else if (tc.command_1 == 6) {
                for (size_t i = 0; i < 3; ++i) {
                    // 检查转换是否可能溢出
                    uint64_t millis = protocol_timestamp::nanos_to_millis(tc.array_timestamp[i]);
                    uint64_t back_to_nanos;
                    if (!protocol_timestamp::millis_to_nanos(millis, back_to_nanos)) {
                        skip_serialization = true;
                        break;
                    }
                }
            }
            
            if (!skip_serialization) {
                std::vector<uint8_t> output_buffer(test_data.size(), 0);
                WriteResult serialize_result = serialize_NewMessage_command_13(
                    result, output_buffer.data(), output_buffer.size(), ByteOrder::Big);
                
                ASSERT_TRUE(serialize_result.is_success());
                ASSERT_EQ(serialize_result.bytes_written, test_data.size());
                
                // 对于浮点数，由于精度问题，可能需要进行特殊处理
                if (tc.command_1 == 3 || tc.command_1 == 6) {
                    // 浮点数或时间戳可能有精度损失，我们重新解析并比较
                    NewMessage_command_13_Result result2;
                    ParseResult deserialize_result2 = deserialize_NewMessage_command_13(
                        output_buffer.data(), output_buffer.size(), result2, ByteOrder::Big);
                    ASSERT_TRUE(deserialize_result2.is_success());
                    
                    ASSERT_EQ(result2.command_1_command, result.command_1_command);
                    if (tc.command_1 == 3) {
                        float tolerance = 0.00001f;
                        for (size_t i = 0; i < 3; ++i) {
                            ASSERT_TRUE(fabs(result2.array_float[i] - result.array_float[i]) < tolerance);
                        }
                    } else if (tc.command_1 == 6) {
                        uint64_t tolerance = 1000000;  // 1毫秒的误差范围
                        for (size_t i = 0; i < 3; ++i) {
                            ASSERT_TRUE(llabs((int64_t)result2.array_timestamp[i] - (int64_t)result.array_timestamp[i]) < tolerance);
                        }
                    }
                } else {
                    ASSERT_MEM_EQ(test_data.data(), output_buffer.data(), test_data.size());
                }
            }
            
            std::cout << "  [OK] " << tc.name << std::endl;
        }
    }

    test_utils::test_pass("newmessage_command_13_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_command_13 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_command_13_error_handling()
{
    test_utils::test_begin("newmessage_command_13_error_handling (Big Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_command_13_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_command_13(
            short_buffer,
            0,  // 长度为0
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Zero length test passed" << std::endl;
    }

    // 2. 测试反序列化时数据为空的情况
    {
        NewMessage_command_13_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_command_13(
            nullptr,
            10,  // 需要数据
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况（只有命令字，没有数据）
    {
        // 只有command_1，没有后续数据
        uint8_t insufficientData[1] = {1};  // command_1=1，需要6字节数据(3个uint16_t)
        NewMessage_command_13_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_command_13(
            insufficientData,
            sizeof(insufficientData),
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data for command_1 test passed" << std::endl;
    }

    // 4. 测试无效的命令字
    {
        // 构造包含无效命令字的数据
        uint8_t invalid_command_data[10] = {0};
        invalid_command_data[0] = 99;  // 无效的command_1
        
        NewMessage_command_13_Result result_data;
        ParseResult invalid_command_result = deserialize_NewMessage_command_13(
            invalid_command_data,
            1,  // 1字节数据
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(invalid_command_result.is_success());
        ASSERT_EQ(invalid_command_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid command_1 test passed" << std::endl;
    }

    // 5. 测试无效的BCD数据
    {
        // 构造包含无效BCD的数据
        uint8_t invalid_bcd_data[7] = {0};
        invalid_bcd_data[0] = 5;  // command_1=5 (BCD)
        // 第一个BCD字节：高4位=1（有效），低4位=15（无效）
        invalid_bcd_data[1] = 0x1F;
        invalid_bcd_data[2] = 0x23;  // 有效BCD：2和3
        invalid_bcd_data[3] = 0x45;  // 有效BCD：4和5
        invalid_bcd_data[4] = 0x67;  // 有效BCD：6和7
        invalid_bcd_data[5] = 0x89;  // 有效BCD：8和9
        invalid_bcd_data[6] = 0x01;  // 有效BCD：0和1
        
        NewMessage_command_13_Result result_data;
        ParseResult invalid_bcd_result = deserialize_NewMessage_command_13(
            invalid_bcd_data,
            sizeof(invalid_bcd_data),
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(invalid_bcd_result.is_success());
        ASSERT_EQ(invalid_bcd_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid BCD data test passed" << std::endl;
    }

    // 6. 测试时间戳溢出
    {
        // 构造导致溢出的时间戳数据
        uint8_t overflow_timestamp_data[25] = {0};
        overflow_timestamp_data[0] = 6;  // command_1=6 (timestamp)
        
        // 填充一个会导致溢出的时间戳值
        uint64_t overflow_millis = UINT64_MAX / 1000000 + 1;  // 这个值在转换为纳秒时会溢出
        write_with_byte_order(&overflow_timestamp_data[1], overflow_millis, ByteOrder::Big);
        // 填充其他两个正常值
        write_with_byte_order(&overflow_timestamp_data[9], uint64_t(1000), ByteOrder::Big);
        write_with_byte_order(&overflow_timestamp_data[17], uint64_t(2000), ByteOrder::Big);
        
        NewMessage_command_13_Result result_data;
        ParseResult overflow_result = deserialize_NewMessage_command_13(
            overflow_timestamp_data,
            sizeof(overflow_timestamp_data),
            result_data,
            ByteOrder::Big
        );
        ASSERT_FALSE(overflow_result.is_success());
        ASSERT_EQ(overflow_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Timestamp overflow test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_command_13_Result original_data;
        original_data.command_1_command = 1;
        original_data.array_uint = {0x1234, 0x5678, 0x9ABC};
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_command_13(
            original_data,
            small_buffer,
            0,  // 缓冲区大小为0
            ByteOrder::Big
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 8. 测试序列化时缓冲区为空的情况
    {
        NewMessage_command_13_Result original_data;
        original_data.command_1_command = 1;
        original_data.array_uint = {0x1234, 0x5678, 0x9ABC};
        
        WriteResult null_buffer_result = serialize_NewMessage_command_13(
            original_data,
            nullptr,
            30,
            ByteOrder::Big
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 9. 测试序列化时缓冲区不足的情况
    {
        NewMessage_command_13_Result original_data;
        original_data.command_1_command = 1;
        original_data.array_uint = {0x1234, 0x5678, 0x9ABC};
        
        // 需要缓冲区大小: 1 + 2*3 = 7字节
        // 只分配5字节
        uint8_t tiny_buffer[5];
        WriteResult tiny_buffer_result = serialize_NewMessage_command_13(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Big
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 10. 测试序列化时数组大小不正确的情况
    {
        NewMessage_command_13_Result original_data;
        original_data.command_1_command = 1;
        original_data.array_uint = {0x1234, 0x5678};  // 只有2个元素，应该是3个
        
        uint8_t buffer[10];
        WriteResult wrong_size_result = serialize_NewMessage_command_13(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Big
        );
        ASSERT_FALSE(wrong_size_result.is_success());
        ASSERT_EQ(wrong_size_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Wrong array size test passed" << std::endl;
    }

    // 11. 测试序列化时无效的命令字
    {
        NewMessage_command_13_Result original_data;
        original_data.command_1_command = 99;  // 无效命令字
        
        uint8_t buffer[10];
        WriteResult invalid_command_result = serialize_NewMessage_command_13(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Big
        );
        ASSERT_FALSE(invalid_command_result.is_success());
        ASSERT_EQ(invalid_command_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid command during serialization test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_command_13_error_handling");
    return true;
}

/**
 * @brief 测试所有可能的命令组合
 * 
 * 验证所有有效的命令组合都能正常工作
 */
bool test_newmessage_command_13_all_combinations()
{
    test_utils::test_begin("newmessage_command_13_all_combinations (Big Endian)");

    // 定义所有有效的命令字
    uint8_t valid_commands[] = {1, 2, 3, 4, 5, 6};
    
    // 测试所有组合
    int total_combinations = 0;
    int successful_combinations = 0;
    
    for (uint8_t cmd : valid_commands) {
        total_combinations++;
        
        // 准备测试数据
        NewMessage_command_13_Result original_data;
        original_data.command_1_command = cmd;
        
        // 为每个命令字设置适当的数据
        if (cmd == 1) {
            original_data.array_uint = {0x1111, 0x2222, 0x3333};
        } else if (cmd == 2) {
            original_data.array_int = {111, -222, 333};
        } else if (cmd == 3) {
            original_data.array_float = {1.1f, 2.2f, 3.3f};
        } else if (cmd == 4) {
            original_data.array_string = {"AA", "BB", "CC"};
        } else if (cmd == 5) {
            original_data.array_bcd = {"1111", "2222", "3333"};
        } else if (cmd == 6) {
            original_data.array_timestamp = {1000000000ULL, 2000000000ULL, 3000000000ULL};
        }
        
        // 计算所需缓冲区大小
        size_t buffer_size = 1;  // command_1
        if (cmd == 1) {
            buffer_size += 2 * 3;
        } else if (cmd == 2) {
            buffer_size += 2 * 3;
        } else if (cmd == 3) {
            buffer_size += 4 * 3;
        } else if (cmd == 4) {
            buffer_size += 2 * 3;
        } else if (cmd == 5) {
            buffer_size += 2 * 3;
        } else if (cmd == 6) {
            buffer_size += 8 * 3;
        }
        
        // 序列化
        std::vector<uint8_t> buffer(buffer_size, 0);
        WriteResult serialize_result = serialize_NewMessage_command_13(
            original_data,
            buffer.data(),
            buffer.size(),
            ByteOrder::Big
        );
        
        if (!serialize_result.is_success()) {
            std::cerr << "  [FAIL] Serialization failed for command=" 
                     << (int)cmd 
                     << ": " << serialize_result.message << std::endl;
            continue;
        }
        
        // 反序列化
        NewMessage_command_13_Result deserialized_data;
        ParseResult deserialize_result = deserialize_NewMessage_command_13(
            buffer.data(),
            buffer.size(),
            deserialized_data,
            ByteOrder::Big
        );
        
        if (!deserialize_result.is_success()) {
            std::cerr << "  [FAIL] Deserialization failed for command=" 
                     << (int)cmd 
                     << ": " << deserialize_result.message << std::endl;
            continue;
        }
        
        // 验证命令字
        if (deserialized_data.command_1_command != cmd) {
            std::cerr << "  [FAIL] Command mismatch for command=" 
                     << (int)cmd << std::endl;
            continue;
        }
        
        successful_combinations++;
    }
    
    // 验证所有组合都成功
    ASSERT_EQ(successful_combinations, total_combinations);
    std::cout << "  [OK] All " << total_combinations << " command combinations passed" << std::endl;
    
    test_utils::test_pass("newmessage_command_13_all_combinations");
    return true;
}
// int main()
// {
//     std::cout << "Running NewMessage_command_13 parser tests (Big Endian)...\n";
//     std::cout << "=================================================\n";
    
//     // 运行所有测试
//     bool all_tests_passed = true;

//     all_tests_passed &= test_newmessage_command_13_normal_values();
//     all_tests_passed &= test_newmessage_command_13_boundary_values();
//     all_tests_passed &= test_newmessage_command_13_error_handling();
//     all_tests_passed &= test_newmessage_command_13_all_combinations();
    
//     std::cout << "=================================================\n";
//     if (all_tests_passed) {
//         std::cout << "\n[ALL TESTS PASSED] All NewMessage_command_13 tests completed successfully!\n";
//         return 0;
//     } else {
//         std::cout << "\n[SOME TESTS FAILED] Some tests failed.\n";
//         return 1;
//     }
// }