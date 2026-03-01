// test_newmessage_array_16_codec.cpp
// 小端序下，对数组字段进行测试。此次测试的数据类型：时间戳、结构体、位域、编码。
// 数组属性为固定元素个数。结构体中包含无符号整数、位域、编码字段。
#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "newmessage_array_16_codec.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * 测试用例：正常解析和序列化 array_timestamp 和 array_struct 数组
 */
bool test_newmessage_array_16_basic() {
    test_utils::test_begin("newmessage_array_16_basic (Little Endian)");
    
    // 准备测试数据（小端序）
    // array_timestamp: 3个8字节时间戳（毫秒） -> 转换为纳秒
    // array_struct: 5个结构体，每个包含：1字节无符号整数，1字节位域，1字节枚举值
    uint8_t test_data[] = {
        // array_timestamp (3个8字节时间戳，小端序)
        // 时间戳1: 0x00000000000003E8 = 1000毫秒 = 1000000000纳秒
        0xE8, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        // 时间戳2: 0x000000000007A120 = 500000毫秒 = 500000000000纳秒
        0x20, 0xA1, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00,
        // 时间戳3: 0x0000000FFFFFFFFF = 最大有效值
        0xFF, 0xFF, 0xFF, 0xFF, 0x0F, 0x00, 0x00, 0x00,
        
        // array_struct (5个结构体)
        // 结构体1: unsignedInt_1byte=0x01, bitfield1(process=1=pause), encode1=2=use
        0x01,                    // unsignedInt_1byte = 1
        0x01,                    // bitfield1: process=1 (01b)
        0x02,                    // encode1 = 2 (use)
        
        // 结构体2: unsignedInt_1byte=0xFF, bitfield1(process=0=start), encode1=0=create
        0xFF,                    // unsignedInt_1byte = 255
        0x00,                    // bitfield1: process=0 (00b)
        0x00,                    // encode1 = 0 (create)
        
        // 结构体3: unsignedInt_1byte=0x7F, bitfield1(process=2=end), encode1=1=destroy
        0x7F,                    // unsignedInt_1byte = 127
        0x02,                    // bitfield1: process=2 (10b)
        0x01,                    // encode1 = 1 (destroy)
        
        // 结构体4: unsignedInt_1byte=0x00, bitfield1(process=0=start), encode1=2=use
        0x00,                    // unsignedInt_1byte = 0
        0x00,                    // bitfield1: process=0 (00b)
        0x02,                    // encode1 = 2 (use)
        
        // 结构体5: unsignedInt_1byte=0x55, bitfield1(process=1=pause), encode1=0=create
        0x55,                    // unsignedInt_1byte = 85
        0x01,                    // bitfield1: process=1 (01b)
        0x00                     // encode1 = 0 (create)
    };
    
    NewMessage_array_16_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_16(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    ASSERT_EQ(deserialize_result.bytes_consumed, sizeof(test_data));
    
    // 验证 array_timestamp 数组（3个元素）
    ASSERT_EQ(result.array_timestamp.size(), 3);
    
    // 验证时间戳1: 1000毫秒 -> 1000000000纳秒
    ASSERT_EQ(result.array_timestamp[0], 1000000000ULL);
    
    // 验证时间戳2: 500000毫秒 -> 500000000000纳秒
    ASSERT_EQ(result.array_timestamp[1], 500000000000ULL);
    
    // 验证时间戳3: 0x0000000FFFFFFFFF毫秒 -> 纳秒
    uint64_t expected_timestamp3 = 0x0000000FFFFFFFFFULL * 1000000ULL;
    ASSERT_EQ(result.array_timestamp[2], expected_timestamp3);
    
    // 验证 array_struct 数组（5个元素）
    ASSERT_EQ(result.array_struct.size(), 5);
    
    // 验证结构体1
    ASSERT_EQ(result.array_struct[0].unsignedInt_1byte, 0x01);
    ASSERT_EQ(result.array_struct[0].bitfield1.process, 1ULL); // process=1
    ASSERT_EQ(result.array_struct[0].bitfield1.process_meaning, "pause");
    ASSERT_EQ(result.array_struct[0].encode1_value, 2ULL); // encode1=2
    ASSERT_EQ(result.array_struct[0].encode1_meaning, "use");
    
    // 验证结构体2
    ASSERT_EQ(result.array_struct[1].unsignedInt_1byte, 0xFF);
    ASSERT_EQ(result.array_struct[1].bitfield1.process, 0ULL); // process=0
    ASSERT_EQ(result.array_struct[1].bitfield1.process_meaning, "start");
    ASSERT_EQ(result.array_struct[1].encode1_value, 0ULL); // encode1=0
    ASSERT_EQ(result.array_struct[1].encode1_meaning, "create");
    
    // 验证结构体3
    ASSERT_EQ(result.array_struct[2].unsignedInt_1byte, 0x7F);
    ASSERT_EQ(result.array_struct[2].bitfield1.process, 2ULL); // process=2
    ASSERT_EQ(result.array_struct[2].bitfield1.process_meaning, "end");
    ASSERT_EQ(result.array_struct[2].encode1_value, 1ULL); // encode1=1
    ASSERT_EQ(result.array_struct[2].encode1_meaning, "destroy");
    
    // 验证结构体4
    ASSERT_EQ(result.array_struct[3].unsignedInt_1byte, 0x00);
    ASSERT_EQ(result.array_struct[3].bitfield1.process, 0ULL); // process=0
    ASSERT_EQ(result.array_struct[3].bitfield1.process_meaning, "start");
    ASSERT_EQ(result.array_struct[3].encode1_value, 2ULL); // encode1=2
    ASSERT_EQ(result.array_struct[3].encode1_meaning, "use");
    
    // 验证结构体5
    ASSERT_EQ(result.array_struct[4].unsignedInt_1byte, 0x55);
    ASSERT_EQ(result.array_struct[4].bitfield1.process, 1ULL); // process=1
    ASSERT_EQ(result.array_struct[4].bitfield1.process_meaning, "pause");
    ASSERT_EQ(result.array_struct[4].encode1_value, 0ULL); // encode1=0
    ASSERT_EQ(result.array_struct[4].encode1_meaning, "create");
    
    // 验证序列化
    uint8_t buffer[3*8 + 5*3] = {0};  // 24 + 15 = 39字节
    WriteResult serialize_result = serialize_NewMessage_array_16(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 39);
    
    // 验证序列化后的数据与原始数据一致（小端序）
    ASSERT_MEM_EQ(test_data, buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_array_16_basic");
    return true;
}

/**
 * 测试用例：边界值测试 - 时间戳转换的边界情况
 */
bool test_newmessage_array_16_timestamp_boundary() {
    test_utils::test_begin("newmessage_array_16_timestamp_boundary (Little Endian)");
    
    // 测试边界值：0毫秒，1毫秒，最大安全转换值（小端序）
    uint8_t test_data[] = {
        // 时间戳1: 0毫秒
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        // 时间戳2: 1毫秒
        0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        // 时间戳3: 最大安全转换值（避免溢出）
        // 0xFFFFFFFFFFFFFFFF / 1000000 = 0x0000038D7EA4C67F
        // 小端序存储：0x7F, 0xC6, 0xA4, 0x7E, 0x8D, 0x03, 0x00, 0x00
        0x7F, 0xC6, 0xA4, 0x7E, 0x8D, 0x03, 0x00, 0x00,
        
        // array_struct: 5个简单结构体
        0x00, 0x00, 0x00,  // 结构体1
        0x00, 0x00, 0x00,  // 结构体2
        0x00, 0x00, 0x00,  // 结构体3
        0x00, 0x00, 0x00,  // 结构体4
        0x00, 0x00, 0x00   // 结构体5
    };
    
    NewMessage_array_16_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_16(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    
    // 验证 array_timestamp 数组
    ASSERT_EQ(result.array_timestamp.size(), 3);
    
    // 验证时间戳1: 0毫秒 -> 0纳秒
    ASSERT_EQ(result.array_timestamp[0], 0ULL);
    
    // 验证时间戳2: 1毫秒 -> 1000000纳秒
    ASSERT_EQ(result.array_timestamp[1], 1000000ULL);
    
    // 验证时间戳3: 最大安全转换值
    uint64_t expected_timestamp3 = 0x0000038D7EA4C67FULL * 1000000ULL;
    ASSERT_EQ(result.array_timestamp[2], expected_timestamp3);
    
    // 验证序列化
    uint8_t buffer[39] = {0};
    WriteResult serialize_result = serialize_NewMessage_array_16(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 39);
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_array_16_timestamp_boundary");
    return true;
}

/**
 * 测试用例：位域和枚举值的各种组合
 */
bool test_newmessage_array_16_bitfield_enum_combinations() {
    test_utils::test_begin("newmessage_array_16_bitfield_enum_combinations (Little Endian)");
    
    // 准备测试数据：测试位域和枚举值的各种组合（小端序）
    uint8_t test_data[] = {
        // array_timestamp: 3个简单时间戳
        0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 1毫秒
        0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 2毫秒
        0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 3毫秒
        
        // array_struct: 5个结构体，测试各种位域和枚举值组合
        // 结构体1: process=0(start), encode1=0(create)
        0x10,                    // unsignedInt_1byte = 0x10
        0x00,                    // bitfield1: process=0 (00b)
        0x00,                    // encode1 = 0 (create)
        
        // 结构体2: process=1(pause), encode1=1(destroy)
        0x20,                    // unsignedInt_1byte = 0x20
        0x01,                    // bitfield1: process=1 (01b)
        0x01,                    // encode1 = 1 (destroy)
        
        // 结构体3: process=2(end), encode1=2(use)
        0x30,                    // unsignedInt_1byte = 0x30
        0x02,                    // bitfield1: process=2 (10b)
        0x02,                    // encode1 = 2 (use)
        
        // 结构体4: process=3(无效值，应该映射为Unknown或空字符串)
        0x40,                    // unsignedInt_1byte = 0x40
        0x03,                    // bitfield1: process=3 (11b) - 注意：根据代码，只有0,1,2有映射
        0x00,                    // encode1 = 0 (create)
        
        // 结构体5: encode1=3(无效值，应该映射为Unknown)
        0x50,                    // unsignedInt_1byte = 0x50
        0x00,                    // bitfield1: process=0 (00b)
        0x03                     // encode1 = 3 (无效，应该映射为"Unknown")
    };
    
    NewMessage_array_16_Result result;
    ParseResult deserialize_result = deserialize_NewMessage_array_16(
        test_data, sizeof(test_data), result, ByteOrder::Little);
    
    // 验证反序列化结果
    ASSERT_TRUE(deserialize_result.is_success());
    
    // 验证 array_struct 数组
    ASSERT_EQ(result.array_struct.size(), 5);
    
    // 验证结构体1
    ASSERT_EQ(result.array_struct[0].unsignedInt_1byte, 0x10);
    ASSERT_EQ(result.array_struct[0].bitfield1.process, 0ULL);
    ASSERT_EQ(result.array_struct[0].bitfield1.process_meaning, "start");
    ASSERT_EQ(result.array_struct[0].encode1_value, 0ULL);
    ASSERT_EQ(result.array_struct[0].encode1_meaning, "create");
    
    // 验证结构体2
    ASSERT_EQ(result.array_struct[1].unsignedInt_1byte, 0x20);
    ASSERT_EQ(result.array_struct[1].bitfield1.process, 1ULL);
    ASSERT_EQ(result.array_struct[1].bitfield1.process_meaning, "pause");
    ASSERT_EQ(result.array_struct[1].encode1_value, 1ULL);
    ASSERT_EQ(result.array_struct[1].encode1_meaning, "destroy");
    
    // 验证结构体3
    ASSERT_EQ(result.array_struct[2].unsignedInt_1byte, 0x30);
    ASSERT_EQ(result.array_struct[2].bitfield1.process, 2ULL);
    ASSERT_EQ(result.array_struct[2].bitfield1.process_meaning, "end");
    ASSERT_EQ(result.array_struct[2].encode1_value, 2ULL);
    ASSERT_EQ(result.array_struct[2].encode1_meaning, "use");
    
    // 验证结构体4：process=3，根据代码应该没有映射，process_meaning应为空字符串
    ASSERT_EQ(result.array_struct[3].unsignedInt_1byte, 0x40);
    ASSERT_EQ(result.array_struct[3].bitfield1.process, 3ULL);
    ASSERT_EQ(result.array_struct[3].bitfield1.process_meaning, ""); // 空字符串，因为没有映射
    ASSERT_EQ(result.array_struct[3].encode1_value, 0ULL);
    ASSERT_EQ(result.array_struct[3].encode1_meaning, "create");
    
    // 验证结构体5：encode1=3，应该映射为"Unknown"
    ASSERT_EQ(result.array_struct[4].unsignedInt_1byte, 0x50);
    ASSERT_EQ(result.array_struct[4].bitfield1.process, 0ULL);
    ASSERT_EQ(result.array_struct[4].bitfield1.process_meaning, "start");
    ASSERT_EQ(result.array_struct[4].encode1_value, 3ULL);
    ASSERT_EQ(result.array_struct[4].encode1_meaning, "Unknown");
    
    // 验证序列化
    uint8_t buffer[39] = {0};
    WriteResult serialize_result = serialize_NewMessage_array_16(
        result, buffer, sizeof(buffer), ByteOrder::Little);
    
    ASSERT_TRUE(serialize_result.is_success());
    ASSERT_EQ(serialize_result.bytes_written, 39);
    
    // 验证序列化后的数据与原始数据一致
    ASSERT_MEM_EQ(test_data, buffer, sizeof(test_data));
    
    test_utils::test_pass("newmessage_array_16_bitfield_enum_combinations");
    return true;
}

/**
 * @brief 测试 NewMessage_array_16 的边界值情况
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_array_16_boundary_values()
{
    test_utils::test_begin("newmessage_array_16_boundary_values (Little Endian)");
    
    // 测试不同的结构体值组合
    struct TestCase {
        uint8_t unsignedInt_1byte;
        uint8_t bitfield;
        uint8_t encode1;
        const char* name;
    };

    TestCase test_cases[] = {
        {0x00, 0x00, 0x00, "All zeros"},
        {0xFF, 0x03, 0x03, "Max values"},
        {0x7F, 0x01, 0x01, "Mid values"},
    };
    
    for (const auto& tc : test_cases) {
        // 准备测试数据（小端序）
        std::vector<uint8_t> test_data;
        
        // 添加3个简单时间戳（小端序）
        for (int i = 0; i < 3; ++i) {
            uint64_t timestamp = 1000ULL + i;
            // 小端序存储
            for (int j = 0; j < 8; ++j) {
                test_data.push_back((timestamp >> (j * 8)) & 0xFF);
            }
        }
        
        // 添加5个结构体，所有结构体使用相同的值
        for (int i = 0; i < 5; ++i) {
            test_data.push_back(tc.unsignedInt_1byte);
            test_data.push_back(tc.bitfield);
            test_data.push_back(tc.encode1);
        }
        
        // 反序列化
        NewMessage_array_16_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_array_16(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        ASSERT_TRUE(deserialize_result.is_success());
        
        // 验证结构体值
        for (int i = 0; i < 5; ++i) {
            ASSERT_EQ(result.array_struct[i].unsignedInt_1byte, tc.unsignedInt_1byte);
            ASSERT_EQ(result.array_struct[i].bitfield1.process, (tc.bitfield & 0x03));
            ASSERT_EQ(result.array_struct[i].encode1_value, tc.encode1);
        }
        
        // 序列化
        uint8_t buffer[39] = {0};
        WriteResult serialize_result = serialize_NewMessage_array_16(
            result, buffer, sizeof(buffer), ByteOrder::Little);
        
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, 39);
        
        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data.data(), buffer, test_data.size());
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }
    
    test_utils::test_pass("newmessage_array_16_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_array_16 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_array_16_error_handling()
{
    test_utils::test_begin("newmessage_array_16_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_array_16_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_array_16(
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
        NewMessage_array_16_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_array_16(
            nullptr,
            30,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试反序列化时数据不足的情况
    {
        // 只有部分时间戳数据，缺少结构体数据
        uint8_t incomplete_data[] = {
            0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 时间戳1
            0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // 时间戳2
            // 缺少时间戳3和所有结构体数据
        };
        NewMessage_array_16_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_array_16(
            incomplete_data,
            sizeof(incomplete_data),
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data test passed" << std::endl;
    }

    // 4. 测试时间戳转换溢出的情况
    {
        // 时间戳值太大，乘以1000000后会溢出uint64_t（小端序）
        uint8_t overflow_timestamp_data[] = {
            // 时间戳1: 0xFFFFFFFFFFFFFFFF (最大uint64_t值) - 小端序
            0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
            // 时间戳2: 0x0000000000000001
            0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            // 时间戳3: 0x0000000000000002
            0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            
            // 5个简单结构体
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
        };
        
        // 调整数组大小
        uint8_t full_data[39] = {0};
        memcpy(full_data, overflow_timestamp_data, sizeof(full_data));
        
        NewMessage_array_16_Result result_data;
        ParseResult overflow_result = deserialize_NewMessage_array_16(
            full_data,
            sizeof(full_data),
            result_data,
            ByteOrder::Little
        );
        // 注意：根据代码，millis_to_nanos 应该会检测溢出并返回 false
        ASSERT_FALSE(overflow_result.is_success());
        ASSERT_EQ(overflow_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Timestamp overflow test passed" << std::endl;
    }

    // 5. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_array_16_Result original_data;
        original_data.array_timestamp = {1000, 2000, 3000};
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_array_16(
            original_data,
            small_buffer,
            0,  // 缓冲区大小为0
            ByteOrder::Little
        );
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 6. 测试序列化时缓冲区为空的情况
    {
        NewMessage_array_16_Result original_data;
        original_data.array_timestamp = {1000, 2000, 3000};
        
        WriteResult null_buffer_result = serialize_NewMessage_array_16(
            original_data,
            nullptr,
            39,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区不足的情况
    {
        NewMessage_array_16_Result original_data;
        original_data.array_timestamp = {1000, 2000, 3000};
        
        // 需要39字节，只分配20字节
        uint8_t tiny_buffer[20];
        WriteResult tiny_buffer_result = serialize_NewMessage_array_16(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 8. 测试序列化时数组大小不匹配的情况
    {
        NewMessage_array_16_Result original_data;
        
        // array_timestamp 大小不是3，应该失败
        original_data.array_timestamp = {1000, 2000};  // 只有2个元素
        
        uint8_t buffer[39];
        WriteResult size_mismatch_result = serialize_NewMessage_array_16(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(size_mismatch_result.is_success());
        ASSERT_EQ(size_mismatch_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array_timestamp size mismatch test passed" << std::endl;
    }

    // 9. 测试序列化时结构体数组大小不匹配的情况
    {
        NewMessage_array_16_Result original_data;
        original_data.array_timestamp = {1000, 2000, 3000};
        
        // array_struct 大小不是5，应该失败
        original_data.array_struct.resize(3);  // 只有3个元素
        
        uint8_t buffer[39];
        WriteResult size_mismatch_result = serialize_NewMessage_array_16(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(size_mismatch_result.is_success());
        ASSERT_EQ(size_mismatch_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array_struct size mismatch test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_array_16_error_handling");
    return true;
}