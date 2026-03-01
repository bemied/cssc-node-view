// test_newmessage_command_12_codec.cpp
// 小端序下，对4字节、8字节命令字字段进行测试。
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
#include "newmessage_command_12_codec.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_command_12 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常（小端序）
 */
bool test_newmessage_command_12_normal_values()
{
    test_utils::test_begin("newmessage_command_12_normal_values (Little Endian)");

    // 1. 测试每个命令字对应的数据字段
    struct TestCase {
        const char* name;
        uint32_t command_4byte;
        uint64_t command_8byte;
        // command_4byte对应的数据
        uint64_t process_value;
        std::string process_meaning;
        uint64_t encode_4_2byte_value;
        std::string encode_4_2byte_meaning;
        std::vector<uint16_t> array_4_uint_data;
        uint16_t struct_4_1_uint;
        std::string struct_4_1_string;
        // command_8byte对应的数据
        uint64_t color_value;
        std::string color_meaning;
        uint64_t encode_8_2byte_value;
        std::string encode_8_2byte_meaning;
        std::vector<uint16_t> array_8_uint_data;
        uint16_t struct_8_2_uint;
        std::string struct_8_2_string;
        size_t expected_total_size;
    };
    
    // 准备数组数据
    std::vector<uint16_t> array_data_4 = {0x3412, 0x7856, 0xBC9A};  // 注意：小端序下字节顺序反转
    std::vector<uint16_t> array_data_8 = {0x1111, 0x2222, 0x3333};
    
    TestCase test_cases[] = {
        // 测试1: command_4byte=1000, command_8byte=10000
        {"Command 1000 and 10000",
            1000,  // command_4byte_command
            10000, // command_8byte_command
            1, "end",  // process位段
            0, "",  // 不使用
            {}, 0, "",  // 不使用
            1, "red",  // color位段
            0, "",  // 不使用
            {}, 0, "",  // 不使用
            4 + 2 + 8 + 2  // 总字节数: 命令4byte(4) + 数据(2) + 命令8byte(8) + 数据(2) = 16
        },
        
        // 测试2: command_4byte=2000, command_8byte=20000
        {"Command 2000 and 20000",
            2000,  // command_4byte_command
            20000, // command_8byte_command
            0, "",  // 不使用
            0x0000, "create",  // encode_4_2byte
            {}, 0, "",  // 不使用
            0, "",  // 不使用
            0x0001, "phone",  // encode_8_2byte
            {}, 0, "",  // 不使用
            4 + 2 + 8 + 2  // 4+2+8+2=16
        },
        
        // 测试3: command_4byte=3000, command_8byte=30000
        {"Command 3000 and 30000",
            3000,  // command_4byte_command
            30000, // command_8byte_command
            0, "",  // 不使用
            0, "",  // 不使用
            {0x3412, 0x7856, 0xBC9A}, 0, "",  // array_4_uint (小端序)
            0, "",  // 不使用
            0, "",  // 不使用
            array_data_8, 0, "",  // array_8_uint
            4 + (3*2) + 8 + (3*2)  // 4+6+8+6=24
        },
        
        // 测试4: command_4byte=4000, command_8byte=40000
        {"Command 4000 and 40000",
            4000,  // command_4byte_command
            40000, // command_8byte_command
            0, "",  // 不使用
            0, "",  // 不使用
            {}, 0xCDAB, "Test",  // struct_4_1 (注意：小端序下0xABCD会变成0xCDAB)
            0, "",  // 不使用
            0, "",  // 不使用
            {}, 0x3412, "Data",  // struct_8_2 (小端序)
            4 + (2+4) + 8 + (2+4)  // 4+6+8+6=24
        },
    };
    
    // 重新计算每个测试用例的实际大小
    test_cases[0].expected_total_size = 4 + 2 + 8 + 2;  // 16
    test_cases[1].expected_total_size = 4 + 2 + 8 + 2;  // 16
    test_cases[2].expected_total_size = 4 + (3*2) + 8 + (3*2);  // 4+6+8+6=24
    test_cases[3].expected_total_size = 4 + (2+4) + 8 + (2+4);  // 4+6+8+6=24
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (小端序)
        std::vector<uint8_t> test_data;
        
        // 根据命令字和数据类型计算总大小
        size_t total_size = 0;
        
        // command_4byte (4字节)
        total_size += 4;
        // 根据command_4byte的值添加对应的数据
        if (tc.command_4byte == 1000) total_size += 2;      // bitfield_4_2byte
        else if (tc.command_4byte == 2000) total_size += 2; // encode_4_2byte
        else if (tc.command_4byte == 3000) total_size += 6; // array_4_uint (3个uint16_t)
        else if (tc.command_4byte == 4000) total_size += 6; // struct_4_1 (2+4)
        
        // command_8byte (8字节)
        total_size += 8;
        // 根据command_8byte的值添加对应的数据
        if (tc.command_8byte == 10000) total_size += 2;    // bitfield_8_2byte
        else if (tc.command_8byte == 20000) total_size += 2; // encode_8_2byte
        else if (tc.command_8byte == 30000) total_size += 6; // array_8_uint (3个uint16_t)
        else if (tc.command_8byte == 40000) total_size += 6; // struct_8_2 (2+4)
        
        // 验证预期大小
        ASSERT_EQ(total_size, tc.expected_total_size);
        
        test_data.resize(total_size, 0);
        size_t offset = 0;
        
        // 1. command_4byte (4字节) - 小端序
        write_with_byte_order(&test_data[offset], tc.command_4byte, ByteOrder::Little);
        offset += 4;
        
        // 根据command_4byte的值添加对应的数据 - 小端序
        if (tc.command_4byte == 1000) {
            // bitfield_4_2byte - 重建位域原始值
            uint16_t bitfield_raw = static_cast<uint16_t>(tc.process_value & 0x03);
            write_with_byte_order(&test_data[offset], bitfield_raw, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_4byte == 2000) {
            // encode_4_2byte
            write_with_byte_order(&test_data[offset], static_cast<uint16_t>(tc.encode_4_2byte_value), ByteOrder::Little);
            offset += 2;
        } else if (tc.command_4byte == 3000) {
            // array_4_uint (固定长度3) - 小端序
            for (const auto& val : tc.array_4_uint_data) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 2;
            }
        } else if (tc.command_4byte == 4000) {
            // struct_4_1 - 小端序
            write_with_byte_order(&test_data[offset], tc.struct_4_1_uint, ByteOrder::Little);
            offset += 2;
            
            // string_4_1_4byte
            std::string padded_string = tc.struct_4_1_string;
            if (padded_string.length() > 4) {
                padded_string = padded_string.substr(0, 4);
            }
            while (padded_string.length() < 4) {
                padded_string += '\0';
            }
            std::memcpy(&test_data[offset], padded_string.data(), 4);
            offset += 4;
        }
        
        // 2. command_8byte (8字节) - 小端序
        write_with_byte_order(&test_data[offset], tc.command_8byte, ByteOrder::Little);
        offset += 8;
        
        // 根据command_8byte的值添加对应的数据 - 小端序
        if (tc.command_8byte == 10000) {
            // bitfield_8_2byte - 重建位域原始值
            uint16_t bitfield_raw = static_cast<uint16_t>(tc.color_value & 0x03);
            write_with_byte_order(&test_data[offset], bitfield_raw, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_8byte == 20000) {
            // encode_8_2byte
            write_with_byte_order(&test_data[offset], static_cast<uint16_t>(tc.encode_8_2byte_value), ByteOrder::Little);
            offset += 2;
        } else if (tc.command_8byte == 30000) {
            // array_8_uint (固定长度3) - 小端序
            for (const auto& val : tc.array_8_uint_data) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 2;
            }
        } else if (tc.command_8byte == 40000) {
            // struct_8_2 - 小端序
            write_with_byte_order(&test_data[offset], tc.struct_8_2_uint, ByteOrder::Little);
            offset += 2;
            
            // string_8_2_4byte
            std::string padded_string = tc.struct_8_2_string;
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
        NewMessage_command_12_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_command_12(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
        
        // 验证命令字
        ASSERT_EQ(result.command_4byte_command, tc.command_4byte);
        ASSERT_EQ(result.command_8byte_command, tc.command_8byte);
        
        // 根据命令字验证对应的数据字段
        if (tc.command_4byte == 1000) {
            ASSERT_EQ(result.bitfield_4_2byte.process, tc.process_value);
            ASSERT_EQ(result.bitfield_4_2byte.process_meaning, tc.process_meaning);
        } else if (tc.command_4byte == 2000) {
            ASSERT_EQ(result.encode_4_2byte_value, tc.encode_4_2byte_value);
            ASSERT_EQ(result.encode_4_2byte_meaning, tc.encode_4_2byte_meaning);
        } else if (tc.command_4byte == 3000) {
            ASSERT_EQ(result.array_4_uint.size(), tc.array_4_uint_data.size());
            // 注意：由于字节序转换，我们需要验证实际解析的值
            // 测试数据中的值已经是小端序表示，解析后应该与原始值一致
            for (size_t i = 0; i < tc.array_4_uint_data.size(); ++i) {
                ASSERT_EQ(result.array_4_uint[i], tc.array_4_uint_data[i]);
            }
        } else if (tc.command_4byte == 4000) {
            ASSERT_EQ(result.struct_4_1.unsignedInt_4_1_2byte, tc.struct_4_1_uint);
            // 去除可能的空字符填充
            std::string result_string = result.struct_4_1.string_4_1_4byte;
            size_t null_pos = result_string.find('\0');
            if (null_pos != std::string::npos) {
                result_string = result_string.substr(0, null_pos);
            }
            std::string expected_string = tc.struct_4_1_string;
            if (expected_string.length() > 4) {
                expected_string = expected_string.substr(0, 4);
            }
            ASSERT_EQ(result_string, expected_string);
        }
        
        // 验证命令8byte的数据字段
        if (tc.command_8byte == 10000) {
            ASSERT_EQ(result.bitfield_8_2byte.color, tc.color_value);
            ASSERT_EQ(result.bitfield_8_2byte.color_meaning, tc.color_meaning);
        } else if (tc.command_8byte == 20000) {
            ASSERT_EQ(result.encode_8_2byte_value, tc.encode_8_2byte_value);
            ASSERT_EQ(result.encode_8_2byte_meaning, tc.encode_8_2byte_meaning);
        } else if (tc.command_8byte == 30000) {
            ASSERT_EQ(result.array_8_uint.size(), tc.array_8_uint_data.size());
            for (size_t i = 0; i < tc.array_8_uint_data.size(); ++i) {
                ASSERT_EQ(result.array_8_uint[i], tc.array_8_uint_data[i]);
            }
        } else if (tc.command_8byte == 40000) {
            ASSERT_EQ(result.struct_8_2.unsignedInt_8_2_2byte, tc.struct_8_2_uint);
            // 去除可能的空字符填充
            std::string result_string = result.struct_8_2.string_8_2_4byte;
            size_t null_pos = result_string.find('\0');
            if (null_pos != std::string::npos) {
                result_string = result_string.substr(0, null_pos);
            }
            std::string expected_string = tc.struct_8_2_string;
            if (expected_string.length() > 4) {
                expected_string = expected_string.substr(0, 4);
            }
            ASSERT_EQ(result_string, expected_string);
        }
        
        // 4. 执行序列化
        std::vector<uint8_t> output_buffer(test_data.size(), 0);
        WriteResult serialize_result = serialize_NewMessage_command_12(
            result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);
        
        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, test_data.size());
        
        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data.data(), output_buffer.data(), test_data.size());
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_command_12_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_command_12 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常（小端序）
 */
bool test_newmessage_command_12_boundary_values()
{
    test_utils::test_begin("newmessage_command_12_boundary_values (Little Endian)");

    // 测试边界值组合
    struct BoundaryTestCase {
        const char* name;
        uint32_t command_4byte;
        uint64_t command_8byte;
        // 命令4byte的边界值
        uint64_t process_value;
        uint16_t encode_4_value;
        std::vector<uint16_t> array_4_data;
        uint16_t struct_4_uint;
        std::string struct_4_string;
        // 命令8byte的边界值
        uint64_t color_value;
        uint16_t encode_8_value;
        std::vector<uint16_t> array_8_data;
        uint16_t struct_8_uint;
        std::string struct_8_string;
    };
    
    std::vector<uint16_t> max_array = {0xFFFF, 0xFFFF, 0xFFFF};
    std::vector<uint16_t> min_array = {0x0000, 0x0000, 0x0000};
    
    BoundaryTestCase test_cases[] = {
        // 测试1: 最小值边界
        {"Min values",
            1000, 10000,
            0x0000, 0, {}, 0, "",
            0x0000, 0, {}, 0, ""},
        
        // 测试2: 最大值边界
        {"Max values",
            1000, 10000,
            0x0003, 0, {}, 0, "",  // process最大值为3(2位)
            0x0003, 0, {}, 0, ""}, // color最大值为3(2位)
        
        // 测试3: 数组边界
        {"Array boundaries",
            3000, 30000,
            0, 0, max_array, 0, "",
            0, 0, min_array, 0, ""},
        
        // 测试4: 字符串边界
        {"String boundaries",
            4000, 40000,
            0, 0, {}, 0xFFFF, "\x00\x01\x02\x03",
            0, 0, {}, 0x0000, "\xFF\xFE\xFD\xFC"},
        
        // 测试5: 混合命令组合
        {"Mixed commands",
            2000, 40000,
            0, 0x0001, {}, 0, "",  // encode=1 (destroy)
            0, 0, {}, 0x3412, "MIX"},  // 小端序：0x1234 -> 0x3412
        
        // 测试6: 另一种混合
        {"Mixed commands 2",
            1000, 20000,
            0x0000, 0, {}, 0, "",  // process=0 (start)
            0, 0x0000, {}, 0, ""}, // encode=0 (computer)
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (小端序)
        std::vector<uint8_t> test_data;
        
        // 计算所需大小并分配空间
        size_t total_size = 4;  // command_4byte
        if (tc.command_4byte == 1000) total_size += 2;
        else if (tc.command_4byte == 2000) total_size += 2;
        else if (tc.command_4byte == 3000) total_size += 6;  // 3 * 2字节
        else if (tc.command_4byte == 4000) total_size += 6;  // 2 + 4字节
        
        total_size += 8;  // command_8byte
        if (tc.command_8byte == 10000) total_size += 2;
        else if (tc.command_8byte == 20000) total_size += 2;
        else if (tc.command_8byte == 30000) total_size += 6;  // 3 * 2字节
        else if (tc.command_8byte == 40000) total_size += 6;  // 2 + 4字节
        
        test_data.resize(total_size, 0);
        size_t offset = 0;
        
        // 填充测试数据 - 小端序
        // command_4byte
        write_with_byte_order(&test_data[offset], tc.command_4byte, ByteOrder::Little);
        offset += 4;
        
        if (tc.command_4byte == 1000) {
            uint16_t bitfield_raw = static_cast<uint16_t>(tc.process_value & 0x03);
            write_with_byte_order(&test_data[offset], bitfield_raw, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_4byte == 2000) {
            write_with_byte_order(&test_data[offset], tc.encode_4_value, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_4byte == 3000) {
            for (const auto& val : tc.array_4_data) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 2;
            }
        } else if (tc.command_4byte == 4000) {
            write_with_byte_order(&test_data[offset], tc.struct_4_uint, ByteOrder::Little);
            offset += 2;
            
            std::string padded_string = tc.struct_4_string;
            if (padded_string.length() > 4) {
                padded_string = padded_string.substr(0, 4);
            }
            while (padded_string.length() < 4) {
                padded_string += '\0';
            }
            std::memcpy(&test_data[offset], padded_string.data(), 4);
            offset += 4;
        }
        
        // command_8byte
        write_with_byte_order(&test_data[offset], tc.command_8byte, ByteOrder::Little);
        offset += 8;
        
        if (tc.command_8byte == 10000) {
            uint16_t bitfield_raw = static_cast<uint16_t>(tc.color_value & 0x03);
            write_with_byte_order(&test_data[offset], bitfield_raw, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_8byte == 20000) {
            write_with_byte_order(&test_data[offset], tc.encode_8_value, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_8byte == 30000) {
            for (const auto& val : tc.array_8_data) {
                write_with_byte_order(&test_data[offset], val, ByteOrder::Little);
                offset += 2;
            }
        } else if (tc.command_8byte == 40000) {
            write_with_byte_order(&test_data[offset], tc.struct_8_uint, ByteOrder::Little);
            offset += 2;
            
            std::string padded_string = tc.struct_8_string;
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
        NewMessage_command_12_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_command_12(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证命令字
        ASSERT_EQ(result.command_4byte_command, tc.command_4byte);
        ASSERT_EQ(result.command_8byte_command, tc.command_8byte);
        
        // 根据命令字验证对应的数据字段
        if (tc.command_4byte == 1000) {
            // 验证位段解析
            uint64_t expected_process = tc.process_value & 0x03;
            ASSERT_EQ(result.bitfield_4_2byte.process, expected_process);
        } else if (tc.command_4byte == 2000) {
            ASSERT_EQ(result.encode_4_2byte_value, tc.encode_4_value);
        } else if (tc.command_4byte == 3000) {
            ASSERT_EQ(result.array_4_uint.size(), tc.array_4_data.size());
            for (size_t i = 0; i < tc.array_4_data.size(); ++i) {
                ASSERT_EQ(result.array_4_uint[i], tc.array_4_data[i]);
            }
        } else if (tc.command_4byte == 4000) {
            ASSERT_EQ(result.struct_4_1.unsignedInt_4_1_2byte, tc.struct_4_uint);
            // 去除可能的空字符填充
            std::string result_string = result.struct_4_1.string_4_1_4byte;
            size_t null_pos = result_string.find('\0');
            if (null_pos != std::string::npos) {
                result_string = result_string.substr(0, null_pos);
            }
            std::string expected_string = tc.struct_4_string;
            if (expected_string.length() > 4) {
                expected_string = expected_string.substr(0, 4);
            }
            ASSERT_EQ(result_string, expected_string);
        }
        
        if (tc.command_8byte == 10000) {
            // 验证位段解析
            uint64_t expected_color = tc.color_value & 0x03;
            ASSERT_EQ(result.bitfield_8_2byte.color, expected_color);
        } else if (tc.command_8byte == 20000) {
            ASSERT_EQ(result.encode_8_2byte_value, tc.encode_8_value);
        } else if (tc.command_8byte == 30000) {
            ASSERT_EQ(result.array_8_uint.size(), tc.array_8_data.size());
            for (size_t i = 0; i < tc.array_8_data.size(); ++i) {
                ASSERT_EQ(result.array_8_uint[i], tc.array_8_data[i]);
            }
        } else if (tc.command_8byte == 40000) {
            ASSERT_EQ(result.struct_8_2.unsignedInt_8_2_2byte, tc.struct_8_uint);
            // 去除可能的空字符填充
            std::string result_string = result.struct_8_2.string_8_2_4byte;
            size_t null_pos = result_string.find('\0');
            if (null_pos != std::string::npos) {
                result_string = result_string.substr(0, null_pos);
            }
            std::string expected_string = tc.struct_8_string;
            if (expected_string.length() > 4) {
                expected_string = expected_string.substr(0, 4);
            }
            ASSERT_EQ(result_string, expected_string);
        }
        
        // 4. 序列化
        std::vector<uint8_t> output_buffer(test_data.size(), 0);
        WriteResult serialize_result = serialize_NewMessage_command_12(
            result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, test_data.size());
        
        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data.data(), output_buffer.data(), test_data.size());
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_command_12_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_command_12 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误（小端序）
 */
bool test_newmessage_command_12_error_handling()
{
    test_utils::test_begin("newmessage_command_12_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_command_12_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_command_12(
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
        NewMessage_command_12_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_command_12(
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
        // 只有command_4byte，没有后续数据
        uint8_t insufficientData[4] = {0};
        // command_4byte=1000 (小端序)
        insufficientData[0] = 0xE8;
        insufficientData[1] = 0x03;
        insufficientData[2] = 0x00;
        insufficientData[3] = 0x00;  // 1000
        
        NewMessage_command_12_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_command_12(
            insufficientData,
            sizeof(insufficientData),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data for command_4byte test passed" << std::endl;
    }

    // 4. 测试无效的命令字
    {
        // 构造包含无效命令字的数据
        uint8_t invalid_command_data[20] = {0};
        // 无效的command_4byte = 9999 (小端序)
        invalid_command_data[0] = 0x0F;
        invalid_command_data[1] = 0x27;
        invalid_command_data[2] = 0x00;
        invalid_command_data[3] = 0x00;  // 9999
        // 一些数据
        invalid_command_data[4] = 0x12;
        invalid_command_data[5] = 0x34;
        
        NewMessage_command_12_Result result_data;
        ParseResult invalid_command_result = deserialize_NewMessage_command_12(
            invalid_command_data,
            6,  // 6字节数据
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_command_result.is_success());
        ASSERT_EQ(invalid_command_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid command_4byte test passed" << std::endl;
    }

    // 5. 测试数组数据不足的情况
    {
        // command_4byte=3000 (数组) 但数据不足
        uint8_t insufficient_array_data[8] = {0};
        // command_4byte=3000 (小端序)
        insufficient_array_data[0] = 0xB8;
        insufficient_array_data[1] = 0x0B;
        insufficient_array_data[2] = 0x00;
        insufficient_array_data[3] = 0x00;  // 3000
        
        insufficient_array_data[4] = 0x12;  // 第一个元素
        insufficient_array_data[5] = 0x34;
        insufficient_array_data[6] = 0x56;  // 第二个元素
        insufficient_array_data[7] = 0x78;
        // 缺少第三个元素
        
        NewMessage_command_12_Result result_data;
        ParseResult insufficient_array_result = deserialize_NewMessage_command_12(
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
        // command_4byte=4000 (结构体) 但字符串数据不足
        uint8_t insufficient_string_data[6] = {0};
        // command_4byte=4000 (小端序)
        insufficient_string_data[0] = 0xA0;
        insufficient_string_data[1] = 0x0F;
        insufficient_string_data[2] = 0x00;
        insufficient_string_data[3] = 0x00;  // 4000
        
        insufficient_string_data[4] = 0x12;  // uint16_t
        insufficient_string_data[5] = 0x34;
        // 缺少4字节字符串
        
        NewMessage_command_12_Result result_data;
        ParseResult insufficient_string_result = deserialize_NewMessage_command_12(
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
        NewMessage_command_12_Result original_data;
        original_data.command_4byte_command = 1000;
        original_data.bitfield_4_2byte.process = 0;
        original_data.command_8byte_command = 10000;
        original_data.bitfield_8_2byte.color = 0;
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_command_12(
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
        NewMessage_command_12_Result original_data;
        original_data.command_4byte_command = 1000;
        
        WriteResult null_buffer_result = serialize_NewMessage_command_12(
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
        NewMessage_command_12_Result original_data;
        original_data.command_4byte_command = 1000;
        original_data.bitfield_4_2byte.process = 0;
        original_data.command_8byte_command = 10000;
        original_data.bitfield_8_2byte.color = 0;
        
        // 需要缓冲区大小: 4 + 2 + 8 + 2 = 16字节
        // 只分配10字节
        uint8_t tiny_buffer[10];
        WriteResult tiny_buffer_result = serialize_NewMessage_command_12(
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
        NewMessage_command_12_Result original_data;
        original_data.command_4byte_command = 9999;  // 无效命令字
        original_data.command_8byte_command = 10000;
        original_data.bitfield_8_2byte.color = 0;
        
        uint8_t buffer[20];
        WriteResult invalid_command_result = serialize_NewMessage_command_12(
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
        NewMessage_command_12_Result original_data;
        original_data.command_4byte_command = 3000;
        original_data.array_4_uint = {0x1234, 0x5678};  // 只有2个元素，但应该为3个
        original_data.command_8byte_command = 10000;
        original_data.bitfield_8_2byte.color = 0;
        
        uint8_t buffer[30];
        WriteResult array_size_result = serialize_NewMessage_command_12(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(array_size_result.is_success());
        ASSERT_EQ(array_size_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array size mismatch test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_command_12_error_handling");
    return true;
}

/**
 * @brief 测试所有可能的命令组合
 * 
 * 验证所有有效的命令组合都能正常工作（小端序）
 */
bool test_newmessage_command_12_all_combinations()
{
    test_utils::test_begin("newmessage_command_12_all_combinations (Little Endian)");

    // 定义所有有效的命令字
    uint32_t valid_commands_4[] = {1000, 2000, 3000, 4000};
    uint64_t valid_commands_8[] = {10000, 20000, 30000, 40000};
    
    // 测试所有组合（4x4=16种组合）
    int total_combinations = 0;
    int successful_combinations = 0;
    
    for (uint32_t cmd4 : valid_commands_4) {
        for (uint64_t cmd8 : valid_commands_8) {
            total_combinations++;
            
            // 准备测试数据
            NewMessage_command_12_Result original_data;
            original_data.command_4byte_command = cmd4;
            original_data.command_8byte_command = cmd8;
            
            // 为每个命令字设置适当的数据
            if (cmd4 == 1000) {
                original_data.bitfield_4_2byte.process = 1;
                original_data.bitfield_4_2byte.process_meaning = "end";
            } else if (cmd4 == 2000) {
                original_data.encode_4_2byte_value = 1;
                original_data.encode_4_2byte_meaning = "destroy";
            } else if (cmd4 == 3000) {
                original_data.array_4_uint = {0x3412, 0x7856, 0xBC9A};  // 小端序
            } else if (cmd4 == 4000) {
                original_data.struct_4_1.unsignedInt_4_1_2byte = 0xCDAB;  // 小端序：0xABCD -> 0xCDAB
                original_data.struct_4_1.string_4_1_4byte = "Test";
            }
            
            if (cmd8 == 10000) {
                original_data.bitfield_8_2byte.color = 1;
                original_data.bitfield_8_2byte.color_meaning = "red";
            } else if (cmd8 == 20000) {
                original_data.encode_8_2byte_value = 1;
                original_data.encode_8_2byte_meaning = "phone";
            } else if (cmd8 == 30000) {
                original_data.array_8_uint = {0x1111, 0x2222, 0x3333};
            } else if (cmd8 == 40000) {
                original_data.struct_8_2.unsignedInt_8_2_2byte = 0x3412;  // 小端序：0x1234 -> 0x3412
                original_data.struct_8_2.string_8_2_4byte = "Data";
            }
            
            // 计算所需缓冲区大小
            size_t buffer_size = 0;
            buffer_size += 4;  // command_4byte
            if (cmd4 == 1000) buffer_size += 2;
            else if (cmd4 == 2000) buffer_size += 2;
            else if (cmd4 == 3000) buffer_size += 6;
            else if (cmd4 == 4000) buffer_size += 6;
            
            buffer_size += 8;  // command_8byte
            if (cmd8 == 10000) buffer_size += 2;
            else if (cmd8 == 20000) buffer_size += 2;
            else if (cmd8 == 30000) buffer_size += 6;
            else if (cmd8 == 40000) buffer_size += 6;
            
            // 序列化
            std::vector<uint8_t> buffer(buffer_size, 0);
            WriteResult serialize_result = serialize_NewMessage_command_12(
                original_data,
                buffer.data(),
                buffer.size(),
                ByteOrder::Little
            );
            
            if (!serialize_result.is_success()) {
                std::cerr << "  [FAIL] Serialization failed for command_4=" 
                         << (int)cmd4 << ", command_8=" << cmd8 
                         << ": " << serialize_result.message << std::endl;
                continue;
            }
            
            // 反序列化
            NewMessage_command_12_Result deserialized_data;
            ParseResult deserialize_result = deserialize_NewMessage_command_12(
                buffer.data(),
                buffer.size(),
                deserialized_data,
                ByteOrder::Little
            );
            
            if (!deserialize_result.is_success()) {
                std::cerr << "  [FAIL] Deserialization failed for command_4=" 
                         << (int)cmd4 << ", command_8=" << cmd8 
                         << ": " << deserialize_result.message << std::endl;
                continue;
            }
            
            // 验证命令字
            if (deserialized_data.command_4byte_command != cmd4 ||
                deserialized_data.command_8byte_command != cmd8) {
                std::cerr << "  [FAIL] Command mismatch for command_4=" 
                         << (int)cmd4 << ", command_8=" << cmd8 << std::endl;
                continue;
            }
            
            // 验证数据字段
            bool data_matches = true;
            
            if (cmd4 == 1000) {
                if (deserialized_data.bitfield_4_2byte.process != original_data.bitfield_4_2byte.process) {
                    data_matches = false;
                }
            } else if (cmd4 == 2000) {
                if (deserialized_data.encode_4_2byte_value != original_data.encode_4_2byte_value) {
                    data_matches = false;
                }
            } else if (cmd4 == 3000) {
                if (deserialized_data.array_4_uint.size() != original_data.array_4_uint.size()) {
                    data_matches = false;
                } else {
                    for (size_t i = 0; i < original_data.array_4_uint.size(); ++i) {
                        if (deserialized_data.array_4_uint[i] != original_data.array_4_uint[i]) {
                            data_matches = false;
                            break;
                        }
                    }
                }
            } else if (cmd4 == 4000) {
                if (deserialized_data.struct_4_1.unsignedInt_4_1_2byte != original_data.struct_4_1.unsignedInt_4_1_2byte) {
                    data_matches = false;
                }
            }
            
            if (cmd8 == 10000) {
                if (deserialized_data.bitfield_8_2byte.color != original_data.bitfield_8_2byte.color) {
                    data_matches = false;
                }
            } else if (cmd8 == 20000) {
                if (deserialized_data.encode_8_2byte_value != original_data.encode_8_2byte_value) {
                    data_matches = false;
                }
            } else if (cmd8 == 30000) {
                if (deserialized_data.array_8_uint.size() != original_data.array_8_uint.size()) {
                    data_matches = false;
                } else {
                    for (size_t i = 0; i < original_data.array_8_uint.size(); ++i) {
                        if (deserialized_data.array_8_uint[i] != original_data.array_8_uint[i]) {
                            data_matches = false;
                            break;
                        }
                    }
                }
            } else if (cmd8 == 40000) {
                if (deserialized_data.struct_8_2.unsignedInt_8_2_2byte != original_data.struct_8_2.unsignedInt_8_2_2byte) {
                    data_matches = false;
                }
            }
            
            if (!data_matches) {
                std::cerr << "  [FAIL] Data mismatch for command_4=" 
                         << (int)cmd4 << ", command_8=" << cmd8 << std::endl;
                continue;
            }
            
            successful_combinations++;
        }
    }
    
    // 验证所有组合都成功
    ASSERT_EQ(successful_combinations, total_combinations);
    std::cout << "  [OK] All " << total_combinations << " command combinations passed" << std::endl;
    
    test_utils::test_pass("newmessage_command_12_all_combinations");
    return true;
}
// int main()
// {
//     std::cout << "Running NewMessage_command_12 parser tests (Little Endian)...\n";
//     std::cout << "=================================================\n";
    
//     // 运行所有测试
//     bool all_tests_passed = true;

//     all_tests_passed &= test_newmessage_command_12_normal_values();
//     all_tests_passed &= test_newmessage_command_12_boundary_values();
//     all_tests_passed &= test_newmessage_command_12_error_handling();
//     all_tests_passed &= test_newmessage_command_12_all_combinations();
    
//     std::cout << "=================================================\n";
//     if (all_tests_passed) {
//         std::cout << "\n[ALL TESTS PASSED] All NewMessage_command_12 tests completed successfully!\n";
//         return 0;
//     } else {
//         std::cout << "\n[SOME TESTS FAILED] Some tests failed.\n";
//         return 1;
//     }
// }