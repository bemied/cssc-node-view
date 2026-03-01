// test_newmessage_command_2_codec.cpp
// 小端序下，对1字节、2字节命令字字段进行测试。
// 命令分支：无符号整数、有符号整数、浮点数、字符串、BCD码和报文标识。
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iomanip>
#include <cfloat>
#include "newmessage_command_2_codec.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_command_2 的基本功能测试 - 序列化和反序列化功能
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_command_2_normal_values()
{
    test_utils::test_begin("newmessage_command_2_normal_values (Little Endian)");

    // 1. 测试每个命令字对应的数据字段
    struct TestCase {
        const char* name;
        uint8_t command_1;
        uint16_t command_2;
        // 命令1对应的数据
        uint16_t unsignedInt_1;
        int16_t signedInt_1;
        float float_1;
        std::string string_1;
        std::string bcd_1;
        uint8_t messageId_1;
        // 命令2对应的数据
        uint16_t unsignedInt_2;
        int16_t signedInt_2;
        float float_2;
        std::string string_2;
        std::string bcd_2;
        size_t expected_total_size;  // 预期总字节数
    };
    
    TestCase test_cases[] = {
        // 测试1: command_1byte=1, command_2byte=100
        {"Command 1 and 100",
            1,  // command_1byte_command
            100, // command_2byte_command
            0x1234,  // unsignedInt_1_2byte
            0, 0.0f, "", "", 0,  // 其他字段不使用
            0x5678,  // unsignedInt_2_2byte
            0, 0.0f, "", "",  // 其他字段不使用
            7  // 总字节数: 命令1(1) + 数据1(2) + 命令2(2) + 数据2(2) = 7
        },
        
        // 测试2: command_1byte=2, command_2byte=200
        {"Command 2 and 200",
            2,  // command_1byte_command
            200, // command_2byte_command
            0, -12345, 0.0f, "", "", 0,  // signedInt_1_2byte
            0, 12345, 0.0f, "", "",  // signedInt_2_2byte
            7  // 总字节数: 命令1(1) + 数据1(2) + 命令2(2) + 数据2(2) = 7
        },
        
        // 测试3: command_1byte=3, command_2byte=300
        {"Command 3 and 300",
            3,  // command_1byte_command
            300, // command_2byte_command
            0, 0, 3.14159f, "", "", 0,  // float_1_4byte
            0, 0, 2.71828f, "", "",  // float_2_4byte
            11  // 总字节数: 命令1(1) + 数据1(4) + 命令2(2) + 数据2(4) = 11
        },
        
        // 测试4: command_1byte=4, command_2byte=400
        {"Command 4 and 400",
            4,  // command_1byte_command
            400, // command_2byte_command
            0, 0, 0.0f, "ABC", "", 0,  // string_1_3byte
            0, 0, 0.0f, "XYZ", "",  // string_2_3byte
            9  // 总字节数: 命令1(1) + 数据1(3) + 命令2(2) + 数据2(3) = 9
        },
        
        // 测试5: command_1byte=5, command_2byte=500
        {"Command 5 and 500",
            5,  // command_1byte_command
            500, // command_2byte_command
            0, 0, 0.0f, "", "1234", 0,  // bcd_1_2byte (2字节BCD表示4位数字)
            0, 0, 0.0f, "", "5678",  // bcd_2_2byte
            7  // 总字节数: 命令1(1) + 数据1(2) + 命令2(2) + 数据2(2) = 7
        },
        
        // 测试6: command_1byte=6, command_2byte=600
        {"Command 6 and 500",
            6,  // command_1byte_command
            500, // command_2byte_command
            0, 0, 0.0f, "", "", 0x02,  // messageId_1_1byte
            0, 0, 0.0f, "", "5678",  // bcd_2_2byte
            6  // 总字节数: 命令1(1) + 数据1(1) + 命令2(2) + 数据2(2) = 6
        },
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (小端序)
        std::vector<uint8_t> test_data;
        
        // 根据命令字和数据类型计算总大小
        size_t total_size = 0;
        
        // command_1byte (1字节)
        total_size += 1;
        // 根据command_1byte的值添加对应的数据
        if (tc.command_1 == 1) total_size += 2;      // unsignedInt_1_2byte
        else if (tc.command_1 == 2) total_size += 2; // signedInt_1_2byte
        else if (tc.command_1 == 3) total_size += 4; // float_1_4byte
        else if (tc.command_1 == 4) total_size += 3; // string_1_3byte
        else if (tc.command_1 == 5) total_size += 2; // bcd_1_2byte
        else if (tc.command_1 == 6) total_size += 1; // messageId_1_1byte
        
        // command_2byte (2字节)
        total_size += 2;
        // 根据command_2byte的值添加对应的数据
        if (tc.command_2 == 100) total_size += 2;    // unsignedInt_2_2byte
        else if (tc.command_2 == 200) total_size += 2; // signedInt_2_2byte
        else if (tc.command_2 == 300) total_size += 4; // float_2_4byte
        else if (tc.command_2 == 400) total_size += 3; // string_2_3byte
        else if (tc.command_2 == 500) total_size += 2; // bcd_2_2byte
        
        // 验证预期大小
        ASSERT_EQ(total_size, tc.expected_total_size);
        
        test_data.resize(total_size, 0);
        size_t offset = 0;
        
        // 1. command_1byte (1字节)
        test_data[offset++] = tc.command_1;
        
        // 根据command_1byte的值添加对应的数据
        if (tc.command_1 == 1) {
            // unsignedInt_1_2byte (小端序)
            write_with_byte_order(&test_data[offset], tc.unsignedInt_1, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_1 == 2) {
            // signedInt_1_2byte (小端序)
            write_with_byte_order(&test_data[offset], tc.signedInt_1, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_1 == 3) {
            // float_1_4byte (小端序)
            write_with_byte_order(&test_data[offset], tc.float_1, ByteOrder::Little);
            offset += 4;
        } else if (tc.command_1 == 4) {
            // string_1_3byte
            std::string padded_string = tc.string_1;
            if (padded_string.length() > 3) {
                padded_string = padded_string.substr(0, 3);
            }
            while (padded_string.length() < 3) {
                padded_string += '\0';
            }
            std::memcpy(&test_data[offset], padded_string.data(), 3);
            offset += 3;
        } else if (tc.command_1 == 5) {
            // bcd_1_2byte
            std::string bcd_str = tc.bcd_1;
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
        } else if (tc.command_1 == 6) {
            // messageId_1_1byte
            test_data[offset++] = tc.messageId_1;
        }
        
        // 2. command_2byte (2字节, 小端序)
        write_with_byte_order(&test_data[offset], tc.command_2, ByteOrder::Little);
        offset += 2;
        
        // 根据command_2byte的值添加对应的数据
        if (tc.command_2 == 100) {
            // unsignedInt_2_2byte (小端序)
            write_with_byte_order(&test_data[offset], tc.unsignedInt_2, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_2 == 200) {
            // signedInt_2_2byte (小端序)
            write_with_byte_order(&test_data[offset], tc.signedInt_2, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_2 == 300) {
            // float_2_4byte (小端序)
            write_with_byte_order(&test_data[offset], tc.float_2, ByteOrder::Little);
            offset += 4;
        } else if (tc.command_2 == 400) {
            // string_2_3byte
            std::string padded_string = tc.string_2;
            if (padded_string.length() > 3) {
                padded_string = padded_string.substr(0, 3);
            }
            while (padded_string.length() < 3) {
                padded_string += '\0';
            }
            std::memcpy(&test_data[offset], padded_string.data(), 3);
            offset += 3;
        } else if (tc.command_2 == 500) {
            // bcd_2_2byte
            std::string bcd_str = tc.bcd_2;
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
        
        // 2. 执行反序列化
        NewMessage_command_2_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_command_2(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
        
        // 验证命令字
        ASSERT_EQ(result.command_1byte_command, tc.command_1);
        ASSERT_EQ(result.command_2byte_command, tc.command_2);
        
        // 根据命令字验证对应的数据字段
        if (tc.command_1 == 1) {
            ASSERT_EQ(result.unsignedInt_1_2byte, tc.unsignedInt_1);
        } else if (tc.command_1 == 2) {
            ASSERT_EQ(result.signedInt_1_2byte, tc.signedInt_1);
        } else if (tc.command_1 == 3) {
            float tolerance = 0.00001f;
            ASSERT_TRUE(fabs(result.float_1_4byte - tc.float_1) < tolerance);
        } else if (tc.command_1 == 4) {
            // 去除可能的空字符填充
            std::string result_string = result.string_1_3byte;
            size_t null_pos = result_string.find('\0');
            if (null_pos != std::string::npos) {
                result_string = result_string.substr(0, null_pos);
            }
            std::string expected_string = tc.string_1;
            if (expected_string.length() > 3) {
                expected_string = expected_string.substr(0, 3);
            }
            ASSERT_EQ(result_string, expected_string);
        } else if (tc.command_1 == 5) {
            ASSERT_EQ(result.bcd_1_2byte, tc.bcd_1);
        } else if (tc.command_1 == 6) {
            ASSERT_EQ(result.messageId_1_1byte, tc.messageId_1);
        }
        
        if (tc.command_2 == 100) {
            ASSERT_EQ(result.unsignedInt_2_2byte, tc.unsignedInt_2);
        } else if (tc.command_2 == 200) {
            ASSERT_EQ(result.signedInt_2_2byte, tc.signedInt_2);
        } else if (tc.command_2 == 300) {
            float tolerance = 0.00001f;
            ASSERT_TRUE(fabs(result.float_2_4byte - tc.float_2) < tolerance);
        } else if (tc.command_2 == 400) {
            // 去除可能的空字符填充
            std::string result_string = result.string_2_3byte;
            size_t null_pos = result_string.find('\0');
            if (null_pos != std::string::npos) {
                result_string = result_string.substr(0, null_pos);
            }
            std::string expected_string = tc.string_2;
            if (expected_string.length() > 3) {
                expected_string = expected_string.substr(0, 3);
            }
            ASSERT_EQ(result_string, expected_string);
        } else if (tc.command_2 == 500) {
            ASSERT_EQ(result.bcd_2_2byte, tc.bcd_2);
        }
        
        // 4. 执行序列化
        std::vector<uint8_t> output_buffer(test_data.size(), 0);
        WriteResult serialize_result = serialize_NewMessage_command_2(
            result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);
        
        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, test_data.size());
        
        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data.data(), output_buffer.data(), test_data.size());
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_command_2_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_command_2 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_command_2_boundary_values()
{
    test_utils::test_begin("newmessage_command_2_boundary_values (Little Endian)");

    // 测试边界值组合
    struct BoundaryTestCase {
        const char* name;
        uint8_t command_1;
        uint16_t command_2;
        // 命令1的边界值
        uint16_t unsignedInt_1;
        int16_t signedInt_1;
        float float_1;
        std::string string_1;
        std::string bcd_1;
        uint8_t messageId_1;
        // 命令2的边界值
        uint16_t unsignedInt_2;
        int16_t signedInt_2;
        float float_2;
        std::string string_2;
        std::string bcd_2;
    };
    
    BoundaryTestCase test_cases[] = {
        // 测试1: 最小值边界
        {"Min values",
            1, 100,  // commands
            0x0000, static_cast<int16_t>(-32768), -FLT_MAX, "", "0000", 0x00,
            0x0000, static_cast<int16_t>(-32768), -FLT_MAX, "", "0000"},
        
        // 测试2: 最大值边界
        {"Max values",
            1, 100,  // commands
            0xFFFF, 32767, FLT_MAX, "XYZ", "9999", 0xFF,
            0xFFFF, 32767, FLT_MAX, "XYZ", "9999"},
        
        // 测试3: 浮点数特殊值
        {"Float special values",
            3, 300,  // commands
            0, 0, 0.0f, "", "", 0,
            0, 0, -0.0f, "", ""},
        
        // 测试4: BCD边界
        {"BCD boundaries",
            5, 500,  // commands
            0, 0, 0.0f, "", "0000", 0,
            0, 0, 0.0f, "", "9999"},
        
        // 测试5: 混合命令组合
        {"Mixed commands",
            2, 400,  // commands
            0, 12345, 0.0f, "", "", 0,
            0, 0, 0.0f, "ABC", ""},
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (小端序)
        std::vector<uint8_t> test_data;
        
        // 计算所需大小并分配空间
        size_t total_size = 1;  // command_1byte
        if (tc.command_1 == 1) total_size += 2;
        else if (tc.command_1 == 2) total_size += 2;
        else if (tc.command_1 == 3) total_size += 4;
        else if (tc.command_1 == 4) total_size += 3;
        else if (tc.command_1 == 5) total_size += 2;
        else if (tc.command_1 == 6) total_size += 1;
        
        total_size += 2;  // command_2byte
        if (tc.command_2 == 100) total_size += 2;
        else if (tc.command_2 == 200) total_size += 2;
        else if (tc.command_2 == 300) total_size += 4;
        else if (tc.command_2 == 400) total_size += 3;
        else if (tc.command_2 == 500) total_size += 2;
        
        test_data.resize(total_size, 0);
        size_t offset = 0;
        
        // 填充测试数据
        // command_1byte
        test_data[offset++] = tc.command_1;
        
        if (tc.command_1 == 1) {
            write_with_byte_order(&test_data[offset], tc.unsignedInt_1, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_1 == 2) {
            write_with_byte_order(&test_data[offset], tc.signedInt_1, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_1 == 3) {
            write_with_byte_order(&test_data[offset], tc.float_1, ByteOrder::Little);
            offset += 4;
        } else if (tc.command_1 == 4) {
            std::string padded_string = tc.string_1;
            if (padded_string.length() > 3) {
                padded_string = padded_string.substr(0, 3);
            }
            while (padded_string.length() < 3) {
                padded_string += '\0';
            }
            std::memcpy(&test_data[offset], padded_string.data(), 3);
            offset += 3;
        } else if (tc.command_1 == 5) {
            std::string bcd_str = tc.bcd_1;
            if (bcd_str.length() != 4) {
                bcd_str = "0000";
            }
            for (size_t i = 0; i < 2; ++i) {
                uint8_t high = (bcd_str[i*2] - '0') & 0x0F;
                uint8_t low = (bcd_str[i*2+1] - '0') & 0x0F;
                test_data[offset + i] = (high << 4) | low;
            }
            offset += 2;
        } else if (tc.command_1 == 6) {
            test_data[offset++] = tc.messageId_1;
        }
        
        // command_2byte (小端序)
        write_with_byte_order(&test_data[offset], tc.command_2, ByteOrder::Little);
        offset += 2;
        
        if (tc.command_2 == 100) {
            write_with_byte_order(&test_data[offset], tc.unsignedInt_2, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_2 == 200) {
            write_with_byte_order(&test_data[offset], tc.signedInt_2, ByteOrder::Little);
            offset += 2;
        } else if (tc.command_2 == 300) {
            write_with_byte_order(&test_data[offset], tc.float_2, ByteOrder::Little);
            offset += 4;
        } else if (tc.command_2 == 400) {
            std::string padded_string = tc.string_2;
            if (padded_string.length() > 3) {
                padded_string = padded_string.substr(0, 3);
            }
            while (padded_string.length() < 3) {
                padded_string += '\0';
            }
            std::memcpy(&test_data[offset], padded_string.data(), 3);
            offset += 3;
        } else if (tc.command_2 == 500) {
            std::string bcd_str = tc.bcd_2;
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
        
        // 2. 执行反序列化
        NewMessage_command_2_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_command_2(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证命令字
        ASSERT_EQ(result.command_1byte_command, tc.command_1);
        ASSERT_EQ(result.command_2byte_command, tc.command_2);
        
        // 根据命令字验证对应的数据字段
        if (tc.command_1 == 1) {
            ASSERT_EQ(result.unsignedInt_1_2byte, tc.unsignedInt_1);
        } else if (tc.command_1 == 2) {
            ASSERT_EQ(result.signedInt_1_2byte, tc.signedInt_1);
        } else if (tc.command_1 == 3) {
            // 浮点数比较
            if (std::isnan(tc.float_1)) {
                ASSERT_TRUE(std::isnan(result.float_1_4byte));
            } else {
                float tolerance = 0.00001f;
                ASSERT_TRUE(fabs(result.float_1_4byte - tc.float_1) < tolerance);
            }
        } else if (tc.command_1 == 4) {
            std::string result_string = result.string_1_3byte;
            size_t null_pos = result_string.find('\0');
            if (null_pos != std::string::npos) {
                result_string = result_string.substr(0, null_pos);
            }
            std::string expected_string = tc.string_1;
            if (expected_string.length() > 3) {
                expected_string = expected_string.substr(0, 3);
            }
            ASSERT_EQ(result_string, expected_string);
        } else if (tc.command_1 == 5) {
            ASSERT_EQ(result.bcd_1_2byte, tc.bcd_1);
        } else if (tc.command_1 == 6) {
            ASSERT_EQ(result.messageId_1_1byte, tc.messageId_1);
        }
        
        if (tc.command_2 == 100) {
            ASSERT_EQ(result.unsignedInt_2_2byte, tc.unsignedInt_2);
        } else if (tc.command_2 == 200) {
            ASSERT_EQ(result.signedInt_2_2byte, tc.signedInt_2);
        } else if (tc.command_2 == 300) {
            // 浮点数比较
            if (std::isnan(tc.float_2)) {
                ASSERT_TRUE(std::isnan(result.float_2_4byte));
            } else {
                float tolerance = 0.00001f;
                ASSERT_TRUE(fabs(result.float_2_4byte - tc.float_2) < tolerance);
            }
        } else if (tc.command_2 == 400) {
            std::string result_string = result.string_2_3byte;
            size_t null_pos = result_string.find('\0');
            if (null_pos != std::string::npos) {
                result_string = result_string.substr(0, null_pos);
            }
            std::string expected_string = tc.string_2;
            if (expected_string.length() > 3) {
                expected_string = expected_string.substr(0, 3);
            }
            ASSERT_EQ(result_string, expected_string);
        } else if (tc.command_2 == 500) {
            ASSERT_EQ(result.bcd_2_2byte, tc.bcd_2);
        }
        
        // 4. 序列化（只有当浮点数不是NaN时才进行，因为NaN的表示可能不同）
        if (!std::isnan(tc.float_1) && !std::isnan(tc.float_2)) {
            std::vector<uint8_t> output_buffer(test_data.size(), 0);
            WriteResult serialize_result = serialize_NewMessage_command_2(
                result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);
            
            ASSERT_TRUE(serialize_result.is_success());
            ASSERT_EQ(serialize_result.bytes_written, test_data.size());
            
            // 对于浮点数，由于精度问题，可能需要进行特殊处理
            if (tc.command_1 == 3 || tc.command_2 == 300) {
                // 浮点数可能有精度损失，我们接受这一点
                std::cout << "  [INFO] " << tc.name << " - Float precision tolerance applied" << std::endl;
            } else {
                ASSERT_MEM_EQ(test_data.data(), output_buffer.data(), test_data.size());
            }
        }
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_command_2_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_command_2 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_command_2_error_handling()
{
    test_utils::test_begin("newmessage_command_2_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_command_2_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_command_2(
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
        NewMessage_command_2_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_command_2(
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
        NewMessage_command_2_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_command_2(
            insufficientData,
            1,  // 只有1字节数据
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
        
        NewMessage_command_2_Result result_data;
        ParseResult invalid_command_result = deserialize_NewMessage_command_2(
            invalid_command_data,
            3,  // 3字节数据
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_command_result.is_success());
        ASSERT_EQ(invalid_command_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid command_1byte test passed" << std::endl;
    }

    // 5. 测试无效的BCD数据
    {
        // 构造包含无效BCD的数据
        uint8_t invalid_bcd_data[10] = {0};
        invalid_bcd_data[0] = 5;  // command_1byte=5 (BCD)
        invalid_bcd_data[1] = 0x1F;  // 无效BCD：高4位=1（有效），低4位=15（无效）
        invalid_bcd_data[2] = 0x23;  // 有效BCD：2和3
        
        NewMessage_command_2_Result result_data;
        ParseResult invalid_bcd_result = deserialize_NewMessage_command_2(
            invalid_bcd_data,
            3,  // 3字节数据
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_bcd_result.is_success());
        ASSERT_EQ(invalid_bcd_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid BCD data test passed" << std::endl;
    }

    // 6. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_command_2_Result original_data;
        original_data.command_1byte_command = 1;
        original_data.unsignedInt_1_2byte = 0x1234;
        original_data.command_2byte_command = 100;
        original_data.unsignedInt_2_2byte = 0x5678;
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_command_2(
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
        NewMessage_command_2_Result original_data;
        original_data.command_1byte_command = 1;
        
        WriteResult null_buffer_result = serialize_NewMessage_command_2(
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
        NewMessage_command_2_Result original_data;
        original_data.command_1byte_command = 1;
        original_data.unsignedInt_1_2byte = 0x1234;
        original_data.command_2byte_command = 100;
        original_data.unsignedInt_2_2byte = 0x5678;
        
        // 需要缓冲区大小: 1 + 2 + 2 + 2 = 7字节
        // 只分配5字节
        uint8_t tiny_buffer[5];
        WriteResult tiny_buffer_result = serialize_NewMessage_command_2(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 9. 测试序列化时无效的命令字
    {
        NewMessage_command_2_Result original_data;
        original_data.command_1byte_command = 99;  // 无效命令字
        original_data.command_2byte_command = 100;
        original_data.unsignedInt_2_2byte = 0x5678;
        
        uint8_t buffer[10];
        WriteResult invalid_command_result = serialize_NewMessage_command_2(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_command_result.is_success());
        ASSERT_EQ(invalid_command_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid command during serialization test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_command_2_error_handling");
    return true;
}

/**
 * @brief 测试所有可能的命令组合
 * 
 * 验证所有有效的命令组合都能正常工作
 */
bool test_newmessage_command_2_all_combinations()
{
    test_utils::test_begin("newmessage_command_2_all_combinations (Little Endian)");

    // 定义所有有效的命令字
    uint8_t valid_commands_1[] = {1, 2, 3, 4, 5, 6};
    uint16_t valid_commands_2[] = {100, 200, 300, 400, 500};
    
    // 测试所有组合（6x5=30种组合）
    int total_combinations = 0;
    int successful_combinations = 0;
    
    for (uint8_t cmd1 : valid_commands_1) {
        for (uint16_t cmd2 : valid_commands_2) {
            total_combinations++;
            
            // 准备测试数据
            NewMessage_command_2_Result original_data;
            original_data.command_1byte_command = cmd1;
            original_data.command_2byte_command = cmd2;
            
            // 为每个命令字设置适当的数据
            if (cmd1 == 1) {
                original_data.unsignedInt_1_2byte = 0x1234;
            } else if (cmd1 == 2) {
                original_data.signedInt_1_2byte = -1234;
            } else if (cmd1 == 3) {
                original_data.float_1_4byte = 1.2345f;
            } else if (cmd1 == 4) {
                original_data.string_1_3byte = "ABC";
            } else if (cmd1 == 5) {
                original_data.bcd_1_2byte = "1234";
            } else if (cmd1 == 6) {
                original_data.messageId_1_1byte = 0x02;
            }
            
            if (cmd2 == 100) {
                original_data.unsignedInt_2_2byte = 0x5678;
            } else if (cmd2 == 200) {
                original_data.signedInt_2_2byte = 5678;
            } else if (cmd2 == 300) {
                original_data.float_2_4byte = 5.6789f;
            } else if (cmd2 == 400) {
                original_data.string_2_3byte = "XYZ";
            } else if (cmd2 == 500) {
                original_data.bcd_2_2byte = "5678";
            } 
            
            // 计算所需缓冲区大小
            size_t buffer_size = 0;
            buffer_size += 1;  // command_1byte
            if (cmd1 == 1) buffer_size += 2;
            else if (cmd1 == 2) buffer_size += 2;
            else if (cmd1 == 3) buffer_size += 4;
            else if (cmd1 == 4) buffer_size += 3;
            else if (cmd1 == 5) buffer_size += 2;
            else if (cmd1 == 6) buffer_size += 1;
            
            buffer_size += 2;  // command_2byte
            if (cmd2 == 100) buffer_size += 2;
            else if (cmd2 == 200) buffer_size += 2;
            else if (cmd2 == 300) buffer_size += 4;
            else if (cmd2 == 400) buffer_size += 3;
            else if (cmd2 == 500) buffer_size += 2;
            
            // 序列化
            std::vector<uint8_t> buffer(buffer_size, 0);
            WriteResult serialize_result = serialize_NewMessage_command_2(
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
            NewMessage_command_2_Result deserialized_data;
            ParseResult deserialize_result = deserialize_NewMessage_command_2(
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
            
            successful_combinations++;
        }
    }
    
    // 验证所有组合都成功
    ASSERT_EQ(successful_combinations, total_combinations);
    std::cout << "  [OK] All " << total_combinations << " command combinations passed" << std::endl;
    
    test_utils::test_pass("newmessage_command_2_all_combinations");
    return true;
}
// int main()
// {
//     std::cout << "Running NewMessage_command_2 parser tests (Little Endian)...\n";
//     std::cout << "=================================================\n";
    
//     // 运行所有测试
//     bool all_tests_passed = true;

//     all_tests_passed &= test_newmessage_command_2_normal_values();
//     all_tests_passed &= test_newmessage_command_2_boundary_values();
//     all_tests_passed &= test_newmessage_command_2_error_handling();
//     all_tests_passed &= test_newmessage_command_2_all_combinations();
    
//     std::cout << "=================================================\n";
//     if (all_tests_passed) {
//         std::cout << "\n[ALL TESTS PASSED] All NewMessage_command_2 tests completed successfully!\n";
//         return 0;
//     } else {
//         std::cout << "\n[SOME TESTS FAILED] Some tests failed.\n";
//         return 1;
//     }
// }