// test_newmessage_command_10_codec.cpp
// 小端序下，对1字节、2字节命令字字段进行测试。
// 命令分支：位域、编码、数组、结构体。
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iomanip>
#include <cfloat>
#include "newmessage_command_10_codec.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_command_10 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_command_10_normal_values()
{
    test_utils::test_begin("newmessage_command_10_normal_values (Little Endian)");

    // 1. 测试每个命令字对应的数据字段
    struct TestCase {
        const char* name;
        uint8_t command_1;
        uint16_t command_2;
        // 命令1对应的数据
        uint16_t bitfield_1_raw;  // 位域原始值
        uint64_t process_value;   // process位段值
        std::string process_meaning; // process位段含义
        uint16_t encode_1_value;  // 编码值
        std::string encode_1_meaning; // 编码含义
        std::vector<uint16_t> array_1_data; // 数组数据
        uint16_t struct_1_uint;  // 结构体无符号整数
        std::string struct_1_string; // 结构体字符串
        // 命令2对应的数据
        uint16_t bitfield_2_raw;  // 位域原始值
        uint64_t color_value;     // color位段值
        std::string color_meaning; // color位段含义
        uint16_t encode_2_value;  // 编码值
        std::string encode_2_meaning; // 编码含义
        std::vector<uint16_t> array_2_data; // 数组数据
        uint16_t struct_2_uint;  // 结构体无符号整数
        std::string struct_2_string; // 结构体字符串
        size_t expected_total_size;  // 预期总字节数
    };
    
    // 准备数组数据
    std::vector<uint16_t> array_data_1 = {0x1234, 0x5678, 0x9ABC};
    std::vector<uint16_t> array_data_2 = {0x1111, 0x2222, 0x3333};
    
    TestCase test_cases[] = {
        // 测试1: command_1byte=1, command_2byte=100
        {"Command 1 and 100",
            1,  // command_1byte_command
            100, // command_2byte_command
            0x0001,  // bitfield_1_raw (process=1) 0x0001
            1, "end",  // process位段
            0, "",  // 不使用
            {}, 0, "",  // 不使用
            0x0001,  // bitfield_2_raw (color=1) 0x0001
            1, "red",  // color位段
            0, "",  // 不使用
            {}, 0, "",  // 不使用
            7  // 总字节数: 命令1(1) + 数据1(2) + 命令2(2) + 数据2(2) = 7
        },
        
        // 测试2: command_1byte=2, command_2byte=200
        {"Command 2 and 200",
            2,  // command_1byte_command
            200, // command_2byte_command
            0, 0, "",  // 不使用
            0x0000, "create",  // encode_1_2byte 0x0000
            {}, 0, "",  // 不使用
            0, 0, "",  // 不使用
            0x0001, "phone",  // encode_2_2byte 0x0001
            {}, 0, "",  // 不使用
            7  // 总字节数: 命令1(1) + 数据1(2) + 命令2(2) + 数据2(2) = 7
        },
        
        // 测试3: command_1byte=3, command_2byte=300
        {"Command 3 and 300",
            3,  // command_1byte_command
            300, // command_2byte_command
            0, 0, "",  // 不使用
            0, "",  // 不使用
            array_data_1, 0, "",  // array_1_uint
            0, 0, "",  // 不使用
            0, "",  // 不使用
            array_data_2, 0, "",  // array_2_uint
            15  // 总字节数: 命令1(1) + 数据1(6) + 命令2(2) + 数据2(6) = 15
        },
        
        // 测试4: command_1byte=4, command_2byte=400
        {"Command 4 and 400",
            4,  // command_1byte_command
            400, // command_2byte_command
            0, 0, "",  // 不使用
            0, "",  // 不使用
            {}, 0xABCD, "Test",  // struct_1_uint - 保持原值，write_with_byte_order会处理字节序
            0, 0, "",  // 不使用
            0, "",  // 不使用
            {}, 0x1234, "Data",  // struct_2_uint - 保持原值，write_with_byte_order会处理字节序
            15  // 总字节数: 命令1(1) + 数据1(2+4) + 命令2(2) + 数据2(2+4) = 15
        },
    };
    
    // 重新计算每个测试用例的实际大小
    test_cases[0].expected_total_size = 1 + 2 + 2 + 2;  // 1+2+2+2=7
    test_cases[1].expected_total_size = 1 + 2 + 2 + 2;  // 1+2+2+2=7
    test_cases[2].expected_total_size = 1 + (3*2) + 2 + (3*2);  // 1+6+2+6=15
    test_cases[3].expected_total_size = 1 + (2+4) + 2 + (2+4);  // 1+6+2+6=15
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (小端序)
        std::vector<uint8_t> test_data;
        
        // 根据命令字和数据类型计算总大小
        size_t total_size = 0;
        
        // command_1byte (1字节)
        total_size += 1;
        // 根据command_1byte的值添加对应的数据
        if (tc.command_1 == 1) total_size += 2;      // bitfield_1_2byte
        else if (tc.command_1 == 2) total_size += 2; // encode_1_2byte
        else if (tc.command_1 == 3) total_size += 6; // array_1_uint (3个uint16_t)
        else if (tc.command_1 == 4) total_size += 6; // struct_1_1 (2+4)
        
        // command_2byte (2字节)
        total_size += 2;
        // 根据command_2byte的值添加对应的数据
        if (tc.command_2 == 100) total_size += 2;    // bitfield_2_2byte
        else if (tc.command_2 == 200) total_size += 2; // encode_2_2byte
        else if (tc.command_2 == 300) total_size += 6; // array_2_uint (3个uint16_t)
        else if (tc.command_2 == 400) total_size += 6; // struct_2_2 (2+4)
        
        // 验证预期大小
        ASSERT_EQ(total_size, tc.expected_total_size);
        
        test_data.resize(total_size, 0);
        size_t offset = 0;
        
        // 1. command_1byte (1字节)
        test_data[offset++] = tc.command_1;
        
        // 根据command_1byte的值添加对应的数据（小端序）
        if (tc.command_1 == 1) {
            // bitfield_1_2byte - 小端序
            write_with_byte_order(&test_data[offset], tc.bitfield_1_raw, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_1 == 2) {
            // encode_1_2byte - 小端序
            write_with_byte_order(&test_data[offset], tc.encode_1_value, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_1 == 3) {
            // array_1_uint (固定长度3) - 小端序
            for (const auto& val : tc.array_1_data) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 2;
            }
        } else if (tc.command_1 == 4) {
            // struct_1_1 - 小端序
            write_with_byte_order(&test_data[offset], tc.struct_1_uint, ByteOrder::Little);
            offset += 2;
            
            // string_1_1_4byte - 字符串没有字节序问题
            std::string padded_string = tc.struct_1_string;
            if (padded_string.length() > 4) {
                padded_string = padded_string.substr(0, 4);
            }
            while (padded_string.length() < 4) {
                padded_string += '\0';
            }
            std::memcpy(&test_data[offset], padded_string.data(), 4);
            offset += 4;
        }
        
        // 2. command_2byte (2字节) - 小端序
        write_with_byte_order(&test_data[offset], tc.command_2, ByteOrder::Little);
        offset += 2;
        
        // 根据command_2byte的值添加对应的数据（小端序）
        if (tc.command_2 == 100) {
            // bitfield_2_2byte - 小端序
            write_with_byte_order(&test_data[offset], tc.bitfield_2_raw, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_2 == 200) {
            // encode_2_2byte - 小端序
            write_with_byte_order(&test_data[offset], tc.encode_2_value, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_2 == 300) {
            // array_2_uint (固定长度3) - 小端序
            for (const auto& val : tc.array_2_data) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 2;
            }
        } else if (tc.command_2 == 400) {
            // struct_2_2 - 小端序
            write_with_byte_order(&test_data[offset], tc.struct_2_uint, ByteOrder::Little);
            offset += 2;
            
            // string_2_2_4byte - 字符串没有字节序问题
            std::string padded_string = tc.struct_2_string;
            if (padded_string.length() > 4) {
                padded_string = padded_string.substr(0, 4);
            }
            while (padded_string.length() < 4) {
                padded_string += '\0';
            }
            std::memcpy(&test_data[offset], padded_string.data(), 4);
            offset += 4;
        }
        
        // 2. 执行反序列化
        NewMessage_command_10_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_command_10(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
        
        // 验证命令字
        ASSERT_EQ(result.command_1byte_command, tc.command_1);
        ASSERT_EQ(result.command_2byte_command, tc.command_2);
        
        // 根据命令字验证对应的数据字段
        if (tc.command_1 == 1) {
            ASSERT_EQ(result.bitfield_1_2byte.process, tc.process_value);
            ASSERT_EQ(result.bitfield_1_2byte.process_meaning, tc.process_meaning);
        } else if (tc.command_1 == 2) {
            ASSERT_EQ(result.encode_1_2byte_value, tc.encode_1_value);
            ASSERT_EQ(result.encode_1_2byte_meaning, tc.encode_1_meaning);
        } else if (tc.command_1 == 3) {
            ASSERT_EQ(result.array_1_uint.size(), tc.array_1_data.size());
            for (size_t i = 0; i < tc.array_1_data.size(); ++i) {
                ASSERT_EQ(result.array_1_uint[i], tc.array_1_data[i]);
            }
        } else if (tc.command_1 == 4) {
            ASSERT_EQ(result.struct_1_1.unsignedInt_1_1_2byte, tc.struct_1_uint);
            // 去除可能的空字符填充
            std::string result_string = result.struct_1_1.string_1_1_4byte;
            size_t null_pos = result_string.find('\0');
            if (null_pos != std::string::npos) {
                result_string = result_string.substr(0, null_pos);
            }
            std::string expected_string = tc.struct_1_string;
            if (expected_string.length() > 4) {
                expected_string = expected_string.substr(0, 4);
            }
            ASSERT_EQ(result_string, expected_string);
        }
        
        // 验证命令2的数据字段
        if (tc.command_2 == 100) {
            ASSERT_EQ(result.bitfield_2_2byte.color, tc.color_value);
            ASSERT_EQ(result.bitfield_2_2byte.color_meaning, tc.color_meaning);
        } else if (tc.command_2 == 200) {
            ASSERT_EQ(result.encode_2_2byte_value, tc.encode_2_value);
            ASSERT_EQ(result.encode_2_2byte_meaning, tc.encode_2_meaning);
        } else if (tc.command_2 == 300) {
            ASSERT_EQ(result.array_2_uint.size(), tc.array_2_data.size());
            for (size_t i = 0; i < tc.array_2_data.size(); ++i) {
                ASSERT_EQ(result.array_2_uint[i], tc.array_2_data[i]);
            }
        } else if (tc.command_2 == 400) {
            ASSERT_EQ(result.struct_2_2.unsignedInt_2_2_2byte, tc.struct_2_uint);
            // 去除可能的空字符填充
            std::string result_string = result.struct_2_2.string_2_2_4byte;
            size_t null_pos = result_string.find('\0');
            if (null_pos != std::string::npos) {
                result_string = result_string.substr(0, null_pos);
            }
            std::string expected_string = tc.struct_2_string;
            if (expected_string.length() > 4) {
                expected_string = expected_string.substr(0, 4);
            }
            ASSERT_EQ(result_string, expected_string);
        }
        
        // 4. 执行序列化
        std::vector<uint8_t> output_buffer(test_data.size(), 0);
        WriteResult serialize_result = serialize_NewMessage_command_10(
            result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);
        
        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, test_data.size());
        
        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data.data(), output_buffer.data(), test_data.size());
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_command_10_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_command_10 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_command_10_boundary_values()
{
    test_utils::test_begin("newmessage_command_10_boundary_values (Little Endian)");

    // 测试边界值组合
    struct BoundaryTestCase {
        const char* name;
        uint8_t command_1;
        uint16_t command_2;
        // 命令1的边界值
        uint16_t bitfield_1_raw;
        uint16_t encode_1_value;
        std::vector<uint16_t> array_1_data;
        uint16_t struct_1_uint;
        std::string struct_1_string;
        // 命令2的边界值
        uint16_t bitfield_2_raw;
        uint16_t encode_2_value;
        std::vector<uint16_t> array_2_data;
        uint16_t struct_2_uint;
        std::string struct_2_string;
    };
    
    std::vector<uint16_t> max_array = {0xFFFF, 0xFFFF, 0xFFFF};
    std::vector<uint16_t> min_array = {0x0000, 0x0000, 0x0000};
    std::vector<uint16_t> mixed_array = {0x00FF, 0xFF00, 0x1234};
    
    BoundaryTestCase test_cases[] = {
        // 测试1: 最小值边界
        {"Min values",
            1, 100,  // commands
            0x0000, 0, {}, 0, "",
            0x0000, 0, {}, 0, ""
        },
        
        // 测试2: 最大值边界
        {"Max values",
            1, 100,  // commands
            0x0003, 0, {}, 0, "",  // process最大值为3(2位)
            0x0003, 0, {}, 0, ""
        }, // color最大值为3(2位)
        
        // 测试3: 数组边界
        {"Array boundaries",
            3, 300,  // commands
            0, 0, max_array, 0, "",
            0, 0, min_array, 0, ""
        },
        
        // 测试4: 字符串边界
        {"String boundaries",
            4, 400,  // commands
            0, 0, {}, 0xFFFF, "\x00\x01\x02\x03",
            0, 0, {}, 0x0000, "\xFF\xFE\xFD\xFC"
        },
        
        // 测试5: 混合字节序的数组
        {"Mixed byte order array",
            3, 300,  // commands
            0, 0, mixed_array, 0, "",
            0, 0, mixed_array, 0, ""
        },
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (小端序)
        std::vector<uint8_t> test_data;
        
        // 计算所需大小并分配空间
        size_t total_size = 1;  // command_1byte
        if (tc.command_1 == 1) total_size += 2;
        else if (tc.command_1 == 2) total_size += 2;
        else if (tc.command_1 == 3) total_size += 6;  // 3 * 2字节
        else if (tc.command_1 == 4) total_size += 6;  // 2 + 4字节
        
        total_size += 2;  // command_2byte
        if (tc.command_2 == 100) total_size += 2;
        else if (tc.command_2 == 200) total_size += 2;
        else if (tc.command_2 == 300) total_size += 6;  // 3 * 2字节
        else if (tc.command_2 == 400) total_size += 6;  // 2 + 4字节
        
        test_data.resize(total_size, 0);
        size_t offset = 0;
        
        // 填充测试数据（小端序）
        // command_1byte
        test_data[offset++] = tc.command_1;
        
        if (tc.command_1 == 1) {
            write_with_byte_order(&test_data[offset], tc.bitfield_1_raw, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_1 == 2) {
            write_with_byte_order(&test_data[offset], tc.encode_1_value, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_1 == 3) {
            for (const auto& val : tc.array_1_data) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 2;
            }
        } else if (tc.command_1 == 4) {
            write_with_byte_order(&test_data[offset], tc.struct_1_uint, ByteOrder::Little);
            offset += 2;
            
            std::string padded_string = tc.struct_1_string;
            if (padded_string.length() > 4) {
                padded_string = padded_string.substr(0, 4);
            }
            while (padded_string.length() < 4) {
                padded_string += '\0';
            }
            std::memcpy(&test_data[offset], padded_string.data(), 4);
            offset += 4;
        }
        
        // command_2byte - 小端序
        write_with_byte_order(&test_data[offset], tc.command_2, ByteOrder::Little);
        offset += 2;
        
        if (tc.command_2 == 100) {
            write_with_byte_order(&test_data[offset], tc.bitfield_2_raw, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_2 == 200) {
            write_with_byte_order(&test_data[offset], tc.encode_2_value, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_2 == 300) {
            for (const auto& val : tc.array_2_data) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 2;
            }
        } else if (tc.command_2 == 400) {
            write_with_byte_order(&test_data[offset], tc.struct_2_uint, ByteOrder::Little);
            offset += 2;
            
            std::string padded_string = tc.struct_2_string;
            if (padded_string.length() > 4) {
                padded_string = padded_string.substr(0, 4);
            }
            while (padded_string.length() < 4) {
                padded_string += '\0';
            }
            std::memcpy(&test_data[offset], padded_string.data(), 4);
            offset += 4;
        }
        
        // 2. 执行反序列化
        NewMessage_command_10_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_command_10(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证命令字
        ASSERT_EQ(result.command_1byte_command, tc.command_1);
        ASSERT_EQ(result.command_2byte_command, tc.command_2);
        
        // 根据命令字验证对应的数据字段
        if (tc.command_1 == 1) {
            // 验证位段解析
            uint64_t expected_process = (tc.bitfield_1_raw & 0x03);  // 低字节的0-1位
            ASSERT_EQ(result.bitfield_1_2byte.process, expected_process);
        } else if (tc.command_1 == 2) {
            ASSERT_EQ(result.encode_1_2byte_value, tc.encode_1_value);
        } else if (tc.command_1 == 3) {
            ASSERT_EQ(result.array_1_uint.size(), tc.array_1_data.size());
            for (size_t i = 0; i < tc.array_1_data.size(); ++i) {
                ASSERT_EQ(result.array_1_uint[i], tc.array_1_data[i]);
            }
        } else if (tc.command_1 == 4) {
            ASSERT_EQ(result.struct_1_1.unsignedInt_1_1_2byte, tc.struct_1_uint);
            // 去除可能的空字符填充
            std::string result_string = result.struct_1_1.string_1_1_4byte;
            size_t null_pos = result_string.find('\0');
            if (null_pos != std::string::npos) {
                result_string = result_string.substr(0, null_pos);
            }
            std::string expected_string = tc.struct_1_string;
            if (expected_string.length() > 4) {
                expected_string = expected_string.substr(0, 4);
            }
            ASSERT_EQ(result_string, expected_string);
        }
        
        if (tc.command_2 == 100) {
            // 验证位段解析
            uint64_t expected_color = (tc.bitfield_2_raw & 0x03);  // 低字节的0-1位
            ASSERT_EQ(result.bitfield_2_2byte.color, expected_color);
        } else if (tc.command_2 == 200) {
            ASSERT_EQ(result.encode_2_2byte_value, tc.encode_2_value);
        } else if (tc.command_2 == 300) {
            ASSERT_EQ(result.array_2_uint.size(), tc.array_2_data.size());
            for (size_t i = 0; i < tc.array_2_data.size(); ++i) {
                ASSERT_EQ(result.array_2_uint[i], tc.array_2_data[i]);
            }
        } else if (tc.command_2 == 400) {
            ASSERT_EQ(result.struct_2_2.unsignedInt_2_2_2byte, tc.struct_2_uint);
            // 去除可能的空字符填充
            std::string result_string = result.struct_2_2.string_2_2_4byte;
            size_t null_pos = result_string.find('\0');
            if (null_pos != std::string::npos) {
                result_string = result_string.substr(0, null_pos);
            }
            std::string expected_string = tc.struct_2_string;
            if (expected_string.length() > 4) {
                expected_string = expected_string.substr(0, 4);
            }
            ASSERT_EQ(result_string, expected_string);
        }
        
        // 4. 序列化
        std::vector<uint8_t> output_buffer(test_data.size(), 0);
        WriteResult serialize_result = serialize_NewMessage_command_10(
            result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, test_data.size());
        
        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data.data(), output_buffer.data(), test_data.size());
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_command_10_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_command_10 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_command_10_error_handling()
{
    test_utils::test_begin("newmessage_command_10_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_command_10_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_command_10(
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
        NewMessage_command_10_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_command_10(
            nullptr,
            10,  // 需要数据
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况（只有命令字，没有数据）
    {
        // 只有command_1byte，没有后续数据
        uint8_t insufficientData[1] = {1};  // command_1byte=1，需要2字节数据
        NewMessage_command_10_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_command_10(
            insufficientData,
            sizeof(insufficientData),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data for command_1byte test passed" << std::endl;
    }

    // 4. 测试无效的命令字
    {
        // 构造包含无效命令字的数据
        uint8_t invalid_command_data[10] = {0};
        invalid_command_data[0] = 99;  // 无效的command_1byte
        invalid_command_data[1] = 0x12;  // 一些数据
        invalid_command_data[2] = 0x34;
        
        NewMessage_command_10_Result result_data;
        ParseResult invalid_command_result = deserialize_NewMessage_command_10(
            invalid_command_data,
            3,  // 3字节数据
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_command_result.is_success());
        ASSERT_EQ(invalid_command_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid command_1byte test passed" << std::endl;
    }

    // 5. 测试数组数据不足的情况
    {
        // command_1byte=3 (数组) 但数据不足
        uint8_t insufficient_array_data[4] = {0};
        insufficient_array_data[0] = 3;  // command_1byte=3
        insufficient_array_data[1] = 0x12;  // 第一个元素低字节
        insufficient_array_data[2] = 0x34;  // 第一个元素高字节
        // 缺少第二和第三个元素
        
        NewMessage_command_10_Result result_data;
        ParseResult insufficient_array_result = deserialize_NewMessage_command_10(
            insufficient_array_data,
            sizeof(insufficient_array_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_array_result.is_success());
        ASSERT_EQ(insufficient_array_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient array data test passed" << std::endl;
    }

    // 6. 测试字符串数据不足的情况
    {
        // command_1byte=4 (结构体) 但字符串数据不足
        uint8_t insufficient_string_data[4] = {0};
        insufficient_string_data[0] = 4;  // command_1byte=4
        insufficient_string_data[1] = 0x12;  // uint16_t低字节
        insufficient_string_data[2] = 0x34;  // uint16_t高字节
        // 缺少4字节字符串
        
        NewMessage_command_10_Result result_data;
        ParseResult insufficient_string_result = deserialize_NewMessage_command_10(
            insufficient_string_data,
            sizeof(insufficient_string_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_string_result.is_success());
        ASSERT_EQ(insufficient_string_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient string data test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_command_10_Result original_data;
        original_data.command_1byte_command = 1;
        original_data.bitfield_1_2byte.process = 0;
        original_data.command_2byte_command = 100;
        original_data.bitfield_2_2byte.color = 0;
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_command_10(
            original_data,
            small_buffer,
            0,  // 缓冲区大小为0
            ByteOrder::Little
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 8. 测试序列化时缓冲区为空的情况
    {
        NewMessage_command_10_Result original_data;
        original_data.command_1byte_command = 1;
        
        WriteResult null_buffer_result = serialize_NewMessage_command_10(
            original_data,
            nullptr,
            30,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 9. 测试序列化时缓冲区不足的情况
    {
        NewMessage_command_10_Result original_data;
        original_data.command_1byte_command = 1;
        original_data.bitfield_1_2byte.process = 0;
        original_data.command_2byte_command = 100;
        original_data.bitfield_2_2byte.color = 0;
        
        // 需要缓冲区大小: 1 + 2 + 2 + 2 = 7字节
        // 只分配5字节
        uint8_t tiny_buffer[5];
        WriteResult tiny_buffer_result = serialize_NewMessage_command_10(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 10. 测试序列化时无效的命令字
    {
        NewMessage_command_10_Result original_data;
        original_data.command_1byte_command = 99;  // 无效命令字
        original_data.command_2byte_command = 100;
        original_data.bitfield_2_2byte.color = 0;
        
        uint8_t buffer[10];
        WriteResult invalid_command_result = serialize_NewMessage_command_10(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_command_result.is_success());
        ASSERT_EQ(invalid_command_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid command during serialization test passed" << std::endl;
    }

    // 11. 测试序列化时数组大小不匹配
    {
        NewMessage_command_10_Result original_data;
        original_data.command_1byte_command = 3;
        original_data.array_1_uint = {0x1234, 0x5678};  // 只有2个元素，但应该为3个
        original_data.command_2byte_command = 100;
        original_data.bitfield_2_2byte.color = 0;
        
        uint8_t buffer[20];
        WriteResult array_size_result = serialize_NewMessage_command_10(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(array_size_result.is_success());
        ASSERT_EQ(array_size_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array size mismatch test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_command_10_error_handling");
    return true;
}

/**
 * @brief 测试所有可能的命令组合
 * 
 * 验证所有有效的命令组合都能正常工作
 */
bool test_newmessage_command_10_all_combinations()
{
    test_utils::test_begin("newmessage_command_10_all_combinations (Little Endian)");

    // 定义所有有效的命令字
    uint8_t valid_commands_1[] = {1, 2, 3, 4};
    uint16_t valid_commands_2[] = {100, 200, 300, 400};
    
    // 测试所有组合（4x4=16种组合）
    int total_combinations = 0;
    int successful_combinations = 0;
    
    for (uint8_t cmd1 : valid_commands_1) {
        for (uint16_t cmd2 : valid_commands_2) {
            total_combinations++;
            
            // 准备测试数据
            NewMessage_command_10_Result original_data;
            original_data.command_1byte_command = cmd1;
            original_data.command_2byte_command = cmd2;
            
            // 为每个命令字设置适当的数据
            if (cmd1 == 1) {
                original_data.bitfield_1_2byte.process = 1;
                original_data.bitfield_1_2byte.process_meaning = "end";
            } else if (cmd1 == 2) {
                original_data.encode_1_2byte_value = 1;
                original_data.encode_1_2byte_meaning = "destroy";
            } else if (cmd1 == 3) {
                original_data.array_1_uint = {0x1234, 0x5678, 0x9ABC};
            } else if (cmd1 == 4) {
                original_data.struct_1_1.unsignedInt_1_1_2byte = 0xABCD;
                original_data.struct_1_1.string_1_1_4byte = "Test";
            }
            
            if (cmd2 == 100) {
                original_data.bitfield_2_2byte.color = 1;
                original_data.bitfield_2_2byte.color_meaning = "red";
            } else if (cmd2 == 200) {
                original_data.encode_2_2byte_value = 1;
                original_data.encode_2_2byte_meaning = "phone";
            } else if (cmd2 == 300) {
                original_data.array_2_uint = {0x1111, 0x2222, 0x3333};
            } else if (cmd2 == 400) {
                original_data.struct_2_2.unsignedInt_2_2_2byte = 0x1234;
                original_data.struct_2_2.string_2_2_4byte = "Data";
            }
            
            // 计算所需缓冲区大小
            size_t buffer_size = 0;
            buffer_size += 1;  // command_1byte
            if (cmd1 == 1) buffer_size += 2;
            else if (cmd1 == 2) buffer_size += 2;
            else if (cmd1 == 3) buffer_size += 6;
            else if (cmd1 == 4) buffer_size += 6;
            
            buffer_size += 2;  // command_2byte
            if (cmd2 == 100) buffer_size += 2;
            else if (cmd2 == 200) buffer_size += 2;
            else if (cmd2 == 300) buffer_size += 6;
            else if (cmd2 == 400) buffer_size += 6;
            
            // 序列化
            std::vector<uint8_t> buffer(buffer_size, 0);
            WriteResult serialize_result = serialize_NewMessage_command_10(
                original_data,
                buffer.data(),
                buffer.size(),
                ByteOrder::Little
            );
            
            if (!serialize_result.is_success()) {
                std::cerr << "  [FAIL] Serialization failed for command_1=" 
                         << (int)cmd1 << ", command_2=" << cmd2 
                         << ": " << serialize_result.message << std::endl;
                continue;
            }
            
            // 反序列化
            NewMessage_command_10_Result deserialized_data;
            ParseResult deserialize_result = deserialize_NewMessage_command_10(
                buffer.data(),
                buffer.size(),
                deserialized_data,
                ByteOrder::Little
            );
            
            if (!deserialize_result.is_success()) {
                std::cerr << "  [FAIL] Deserialization failed for command_1=" 
                         << (int)cmd1 << ", command_2=" << cmd2 
                         << ": " << deserialize_result.message << std::endl;
                continue;
            }
            
            // 验证命令字
            if (deserialized_data.command_1byte_command != cmd1 ||
                deserialized_data.command_2byte_command != cmd2) {
                std::cerr << "  [FAIL] Command mismatch for command_1=" 
                         << (int)cmd1 << ", command_2=" << cmd2 << std::endl;
                continue;
            }
            
            // 验证数据字段
            bool data_matches = true;
            
            if (cmd1 == 1) {
                if (deserialized_data.bitfield_1_2byte.process != original_data.bitfield_1_2byte.process) {
                    data_matches = false;
                }
            } else if (cmd1 == 2) {
                if (deserialized_data.encode_1_2byte_value != original_data.encode_1_2byte_value) {
                    data_matches = false;
                }
            } else if (cmd1 == 3) {
                if (deserialized_data.array_1_uint.size() != original_data.array_1_uint.size()) {
                    data_matches = false;
                } else {
                    for (size_t i = 0; i < original_data.array_1_uint.size(); ++i) {
                        if (deserialized_data.array_1_uint[i] != original_data.array_1_uint[i]) {
                            data_matches = false;
                            break;
                        }
                    }
                }
            } else if (cmd1 == 4) {
                if (deserialized_data.struct_1_1.unsignedInt_1_1_2byte != original_data.struct_1_1.unsignedInt_1_1_2byte) {
                    data_matches = false;
                }
                if (deserialized_data.struct_1_1.string_1_1_4byte != original_data.struct_1_1.string_1_1_4byte) {
                    data_matches = false;
                }
            }
            
            if (cmd2 == 100) {
                if (deserialized_data.bitfield_2_2byte.color != original_data.bitfield_2_2byte.color) {
                    data_matches = false;
                }
            } else if (cmd2 == 200) {
                if (deserialized_data.encode_2_2byte_value != original_data.encode_2_2byte_value) {
                    data_matches = false;
                }
            } else if (cmd2 == 300) {
                if (deserialized_data.array_2_uint.size() != original_data.array_2_uint.size()) {
                    data_matches = false;
                } else {
                    for (size_t i = 0; i < original_data.array_2_uint.size(); ++i) {
                        if (deserialized_data.array_2_uint[i] != original_data.array_2_uint[i]) {
                            data_matches = false;
                            break;
                        }
                    }
                }
            } else if (cmd2 == 400) {
                if (deserialized_data.struct_2_2.unsignedInt_2_2_2byte != original_data.struct_2_2.unsignedInt_2_2_2byte) {
                    data_matches = false;
                }
                if (deserialized_data.struct_2_2.string_2_2_4byte != original_data.struct_2_2.string_2_2_4byte) {
                    data_matches = false;
                }
            }
            
            if (!data_matches) {
                std::cerr << "  [FAIL] Data mismatch for command_1=" 
                         << (int)cmd1 << ", command_2=" << cmd2 << std::endl;
                continue;
            }
            
            successful_combinations++;
        }
    }
    
    // 验证所有组合都成功
    ASSERT_EQ(successful_combinations, total_combinations);
    std::cout << "  [OK] All " << total_combinations << " command combinations passed" << std::endl;
    
    test_utils::test_pass("newmessage_command_10_all_combinations");
    return true;
}
// int main()
// {
//     std::cout << "Running NewMessage_command_10 parser tests (Little Endian)...\n";
//     std::cout << "=================================================\n";
    
//     // 运行所有测试
//     bool all_tests_passed = true;

//     all_tests_passed &= test_newmessage_command_10_normal_values();
//     all_tests_passed &= test_newmessage_command_10_boundary_values();
//     all_tests_passed &= test_newmessage_command_10_error_handling();
//     all_tests_passed &= test_newmessage_command_10_all_combinations();
    
//     std::cout << "=================================================\n";
//     if (all_tests_passed) {
//         std::cout << "\n[ALL TESTS PASSED] All NewMessage_command_10 tests completed successfully!\n";
//         return 0;
//     } else {
//         std::cout << "\n[SOME TESTS FAILED] Some tests failed.\n";
//         return 1;
//     }
// }
