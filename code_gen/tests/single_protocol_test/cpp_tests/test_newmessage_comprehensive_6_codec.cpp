// test_newmessage_comprehensive_6_codec.cpp
// 小端序下，针对车辆状态监控协议的测试
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iomanip>
#include <cfloat>
#include "newmessage_comprehensive_6_codec.h"
#include "protocol_timestamp.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_comprehensive_6 的基本功能 - 序列化和反序列化
 * 
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 * 测试两种扩展命令字对应的不同数据结构
 */
bool test_newmessage_comprehensive_6_normal_values()
{
    test_utils::test_begin("newmessage_comprehensive_6_normal_values (Little Endian)");

    // 1. 测试每个扩展命令字对应的数据结构
    struct TestCase {
        const char* name;
        uint8_t extension_command;  // 扩展命令字
        // 通用字段
        std::string date;           // BCD格式: YYYYMMDD
        std::string vehicle_vin;    // 17字节车架号
        float longitude;            // 经度
        float latitude;             // 纬度
        int32_t altitude;           // 海拔
        uint16_t vehicle_speed;     // 车速
        uint16_t engine_speed;      // 发动机转速
        // vehicle_status 字节 (8位)
        // 位布局: bit 0-1: ignition_status, bit 2-3: handbrake_status, bit 4-5: gear_status
        uint8_t vehicle_status_byte; // 整个状态字节
        // 故障编码类型
        uint64_t fault_code_type_value;
        // 传感器数据
        std::vector<int8_t> sensor_data;  // 3个元素
        // 数据采集时间
        uint64_t data_collection_time_seconds;  // 原始秒值
        // 扩展命令字段
        uint64_t identity_value;  // 身份值 (命令1)
        uint64_t location_value;  // 目的地值 (命令2)
        // 填充字段
        size_t expected_total_size;  // 预期总字节数
    };
    
    TestCase test_cases[] = {
        // 测试1: extension=1 - 驾驶员身份
        {"Command 1 - 驾驶员身份",
            1,                      // extension_command = 1 (驾驶员身份)
            "20240123",             // date
            "VIN12345678901234",    // vehicle_vin (17字节)
            116.3975f,              // longitude (北京经度)
            39.9086f,               // latitude (北京纬度)
            50,                     // altitude (海拔50米)
            60,                     // vehicle_speed (60 km/h)
            2500,                   // engine_speed (2500 rpm)
            // vehicle_status 字节
            // 点火(01:bit0-1) + 手刹松开(00:bit2-3) + P档(00:bit4-5) = 00000001 = 0x01
            0x01,                   // vehicle_status_byte
            // 故障编码类型
            0,                      // fault_code_type_value (OBD标准DTC码)
            // 传感器数据
            {85, 90, 100},         // sensor_data: [水温85, 油温90, 油压100]
            // 数据采集时间
            1706000000ULL,          // data_collection_time_seconds (2024-01-23 12:26:40)
            // 扩展命令字段
            0,                      // identity_value (医生)
            0,                      // location_value (不使用)
            // 总字节数
            2 + 4 + 17 + 4 + 4 + 4 + 2 + 2 + 1 + 1 + 3 + 8 + 1 + 1 + 3
        },
        
        // 测试2: extension=2 - 出行目的地
        {"Command 2 - 出行目的地",
            2,                      // extension_command = 2 (出行目的地)
            "20231231",             // date
            "VIN98765432109876",    // vehicle_vin (17字节)
            -122.4194f,             // longitude (旧金山经度)
            37.7749f,               // latitude (旧金山纬度)
            100,                    // altitude (海拔100米)
            80,                     // vehicle_speed (80 km/h)
            3000,                   // engine_speed (3000 rpm)
            // vehicle_status 字节
            // 点火(11:ON档:bit0-1) + 手刹拉起(01:bit2-3) + R档(01:bit4-5) = 00110111 = 0x37
            0x37,                   // vehicle_status_byte
            // 故障编码类型
            1,                      // fault_code_type_value (厂家自定义故障码)
            // 传感器数据
            {75, 80, 90},          // sensor_data: [水温75, 油温80, 油压90]
            // 数据采集时间
            1706001000ULL,          // data_collection_time_seconds (2024-01-23 12:30:00)
            // 扩展命令字段
            0,                      // identity_value (不使用)
            1,                      // location_value (学校)
            // 总字节数
            2 + 4 + 17 + 4 + 4 + 4 + 2 + 2 + 1 + 1 + 3 + 8 + 1 + 1 + 3
        },
        
        // 测试3: 各种状态组合
        {"Various status combinations",
            1,                      // extension_command = 1
            "20240101",             // date
            "VIN00000000000000",    // vehicle_vin
            0.0f,                   // longitude
            0.0f,                   // latitude
            0,                      // altitude
            0,                      // vehicle_speed
            0,                      // engine_speed
            // vehicle_status 字节
            // 熄火(00:bit0-1) + 手刹松开(00:bit2-3) + N档(10:bit4-5) = 00100000 = 0x20
            0x20,                   // vehicle_status_byte
            // 故障编码类型
            2,                      // fault_code_type_value (传感器硬件故障码)
            // 传感器数据
            {-128, -128, -128},    // sensor_data: 最小值
            // 数据采集时间
            0ULL,                   // data_collection_time_seconds (最小值)
            // 扩展命令字段
            2,                      // identity_value (学生)
            0,                      // location_value (不使用)
            // 总字节数相同
            2 + 4 + 17 + 4 + 4 + 4 + 2 + 2 + 1 + 1 + 3 + 8 + 1 + 1 + 3
        },
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (小端序)
        std::vector<uint8_t> test_data;
        
        // 计算所需大小并分配空间
        test_data.resize(tc.expected_total_size, 0);
        size_t offset = 0;
        
        // 1. messageId (2字节，固定为1)
        write_with_byte_order(&test_data[offset], static_cast<uint16_t>(1), ByteOrder::Little);
        offset += 2;
        
        // 2. date (4字节BCD码) - BCD编码与字节序无关
        std::string date_bcd = tc.date;
        for (size_t i = 0; i < 4; ++i) {
            std::string two_digits = date_bcd.substr(i * 2, 2);
            uint8_t high = two_digits[0] - '0';
            uint8_t low = two_digits[1] - '0';
            test_data[offset++] = (high << 4) | low;
        }
        
        // 3. vehicle_vin (17字节定长字符串) - 字符串与字节序无关
        std::string vin_padded = tc.vehicle_vin;
        if (vin_padded.length() > 17) {
            vin_padded = vin_padded.substr(0, 17);
        }
        while (vin_padded.length() < 17) {
            vin_padded += '\0';
        }
        std::memcpy(&test_data[offset], vin_padded.data(), 17);
        offset += 17;
        
        // 4. longitude (4字节浮点数)
        write_with_byte_order(&test_data[offset], tc.longitude, ByteOrder::Little);
        offset += 4;
        
        // 5. latitude (4字节浮点数)
        write_with_byte_order(&test_data[offset], tc.latitude, ByteOrder::Little);
        offset += 4;
        
        // 6. altitude (4字节有符号整数)
        write_with_byte_order(&test_data[offset], tc.altitude, ByteOrder::Little);
        offset += 4;
        
        // 7. vehicle_speed (2字节)
        write_with_byte_order(&test_data[offset], tc.vehicle_speed, ByteOrder::Little);
        offset += 2;
        
        // 8. engine_speed (2字节)
        write_with_byte_order(&test_data[offset], tc.engine_speed, ByteOrder::Little);
        offset += 2;
        
        // 9. vehicle_status (1字节) - 单字节与字节序无关
        test_data[offset++] = tc.vehicle_status_byte;
        
        // 10. fault_code_type (1字节) - 单字节与字节序无关
        test_data[offset++] = static_cast<uint8_t>(tc.fault_code_type_value);
        
        // 11. sensor_data (3字节有符号整数数组) - 单字节与字节序无关
        for (int8_t value : tc.sensor_data) {
            test_data[offset++] = static_cast<uint8_t>(value);
        }
        
        // 12. data_collection_time (8字节)
        write_with_byte_order(&test_data[offset], tc.data_collection_time_seconds, ByteOrder::Little);
        offset += 8;
        
        // 13. extension_command (1字节) - 单字节与字节序无关
        test_data[offset++] = tc.extension_command;
        
        // 14. 根据扩展命令字添加对应的数据
        if (tc.extension_command == 1) {
            // identity_value (1字节)
            test_data[offset++] = static_cast<uint8_t>(tc.identity_value);
        } else if (tc.extension_command == 2) {
            // location_value (1字节)
            test_data[offset++] = static_cast<uint8_t>(tc.location_value);
        }
        
        // 15. reserved (3字节填充)
        for (int i = 0; i < 3; ++i) {
            test_data[offset++] = 0x00;
        }
        
        // 验证偏移量与预期大小一致
        if (offset != tc.expected_total_size) {
            std::cerr << "  [FAIL] " << tc.name << " - Size mismatch: expected " 
                     << tc.expected_total_size << ", got " << offset << std::endl;
            return false;
        }
        
        // 2. 执行反序列化 (小端序)
        NewMessage_comprehensive_6_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_comprehensive_6(
            test_data.data(), test_data.size(), result, ByteOrder::Little);
        
        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
        
        // 验证通用字段
        ASSERT_EQ(result.messageId, 1);  // 固定为1
        ASSERT_EQ(result.date, tc.date);
        
        // 车架号验证
        std::string expected_vin = tc.vehicle_vin;
        if (expected_vin.length() > 17) {
            expected_vin = expected_vin.substr(0, 17);
        }
        ASSERT_EQ(result.vehicle_vin, expected_vin);
        
        // 位置验证
        float tolerance = 0.00001f;
        ASSERT_TRUE(fabs(result.location_data.longitude - tc.longitude) < tolerance);
        ASSERT_TRUE(fabs(result.location_data.latitude - tc.latitude) < tolerance);
        
        // 其他字段验证
        ASSERT_EQ(result.altitude, tc.altitude);
        ASSERT_EQ(result.vehicle_speed, tc.vehicle_speed);
        ASSERT_EQ(result.engine_speed, tc.engine_speed);
        
        // 验证vehicle_status字节被正确解析
        // 从vehicle_status_byte中提取各个位域值
        uint8_t ignition_bits = (tc.vehicle_status_byte >> 0) & 0x03; // bit 0-1
        uint8_t handbrake_bits = (tc.vehicle_status_byte >> 2) & 0x03; // bit 2-3
        uint8_t gear_bits = (tc.vehicle_status_byte >> 4) & 0x03; // bit 4-5
        
        ASSERT_EQ(result.vehicle_status.ignition_status, ignition_bits);
        ASSERT_EQ(result.vehicle_status.handbrake_status, handbrake_bits);
        ASSERT_EQ(result.vehicle_status.gear_status, gear_bits);

        // 验证含义字符串
        // ignition_status含义
        if (ignition_bits == 0) {
            ASSERT_EQ(result.vehicle_status.ignition_status_meaning, "熄火");
        } else if (ignition_bits == 1) {
            ASSERT_EQ(result.vehicle_status.ignition_status_meaning, "点火");
        } else if (ignition_bits == 2) {
            ASSERT_EQ(result.vehicle_status.ignition_status_meaning, "ACC 档");
        } else if (ignition_bits == 3) {
            ASSERT_EQ(result.vehicle_status.ignition_status_meaning, "ON 档");
        }
        
        // handbrake_status含义
        if (handbrake_bits == 0) {
            ASSERT_EQ(result.vehicle_status.handbrake_status_meaning, "松开");
        } else if (handbrake_bits == 1) {
            ASSERT_EQ(result.vehicle_status.handbrake_status_meaning, "拉起");
        }
        
        // gear_status含义
        if (gear_bits == 0) {
            ASSERT_EQ(result.vehicle_status.gear_status_meaning, "P档");
        } else if (gear_bits == 1) {
            ASSERT_EQ(result.vehicle_status.gear_status_meaning, "R档");
        } else if (gear_bits == 2) {
            ASSERT_EQ(result.vehicle_status.gear_status_meaning, "N档");
        }
        
        // 故障编码类型验证
        ASSERT_EQ(result.fault_code_type_value, tc.fault_code_type_value);
        if (tc.fault_code_type_value == 0) {
            ASSERT_EQ(result.fault_code_type_meaning, "OBD标准DTC码");
        } else if (tc.fault_code_type_value == 1) {
            ASSERT_EQ(result.fault_code_type_meaning, "厂家自定义故障码");
        } else if (tc.fault_code_type_value == 2) {
            ASSERT_EQ(result.fault_code_type_meaning, "传感器硬件故障码");
        }
        
        // 传感器数据验证
        ASSERT_EQ(result.sensor_data.size(), tc.sensor_data.size());
        for (size_t i = 0; i < tc.sensor_data.size(); ++i) {
            ASSERT_EQ(result.sensor_data[i], tc.sensor_data[i]);
        }
        
        // 时间戳验证
        uint64_t expected_nanos;
        bool conversion_ok = protocol_timestamp::seconds_to_nanos(tc.data_collection_time_seconds, expected_nanos);
        ASSERT_TRUE(conversion_ok);
        ASSERT_EQ(result.data_collection_time, expected_nanos);
        
        // 扩展命令验证
        ASSERT_EQ(result.extension_command, tc.extension_command);
        
        if (tc.extension_command == 1) {
            ASSERT_EQ(result.identity_value, tc.identity_value);
            // 验证含义字符串
            if (tc.identity_value == 0) {
                ASSERT_EQ(result.identity_meaning, "医生");
            } else if (tc.identity_value == 1) {
                ASSERT_EQ(result.identity_meaning, "教师");
            } else if (tc.identity_value == 2) {
                ASSERT_EQ(result.identity_meaning, "学生");
            }
        } else if (tc.extension_command == 2) {
            ASSERT_EQ(result.location_value, tc.location_value);
            // 验证含义字符串
            if (tc.location_value == 0) {
                ASSERT_EQ(result.location_meaning, "医院");
            } else if (tc.location_value == 1) {
                ASSERT_EQ(result.location_meaning, "学校");
            } else if (tc.location_value == 2) {
                ASSERT_EQ(result.location_meaning, "饭馆");
            }
        }
        
        // 4. 执行序列化 (小端序)
        std::vector<uint8_t> output_buffer(test_data.size(), 0);
        WriteResult serialize_result = serialize_NewMessage_comprehensive_6(
            result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);
        
        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, test_data.size());
        
        // 6. 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data.data(), output_buffer.data(), test_data.size());
        
        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_comprehensive_6_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_comprehensive_6 在边界值情况下的序列化和反序列化
 * 
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_comprehensive_6_boundary_values()
{
    test_utils::test_begin("newmessage_comprehensive_6_boundary_values (Little Endian)");

    // 测试边界值组合
    struct BoundaryTestCase {
        const char* name;
        bool should_succeed;  // 预期反序列化是否成功
        // 通用字段边界值
        std::string date;
        std::string vehicle_vin;
        float longitude;
        float latitude;
        int32_t altitude;
        uint16_t vehicle_speed;
        uint16_t engine_speed;
        // vehicle_status 字节边界值
        uint8_t vehicle_status_byte;
        // 故障编码类型边界值
        uint8_t fault_code_type_value;
        // 传感器数据边界值
        std::vector<int8_t> sensor_data;
        // 数据采集时间边界值
        uint64_t data_collection_time_seconds;
        // 扩展命令边界值
        uint8_t extension_command;
        uint8_t identity_value;
        uint8_t location_value;
    };
    
    BoundaryTestCase test_cases[] = {
        // 测试1: 最小值 (合法)
        {"Minimum values (valid)",
            true,
            "00000000",             // 最小日期
            "",                     // 空车架号
            -180.0f,                // 经度最小值
            -90.0f,                 // 纬度最小值
            -2147483648,            // 海拔最小值 (int32_t)
            0,                      // 车速最小值
            0,                      // 转速最小值
            0x00,                   // vehicle_status 字节最小值
            0,                      // 故障编码类型最小值
            {-128, -128, -128},    // 传感器数据最小值
            0ULL,                   // 时间戳最小值
            1,                      // 扩展命令
            0,                      // 身份最小值
            0                       // 目的地最小值 (不使用)
        },
        
        // 测试2: 最大值 (合法)
        {"Maximum values (valid)",
            true,
            "99999999",             // 最大日期 (BCD允许)
            "VIN999999999999999",   // 17字节最大车架号
            180.0f,                 // 经度最大值
            90.0f,                  // 纬度最大值
            2147483647,             // 海拔最大值
            65535,                  // 车速最大值
            65535,                  // 转速最大值
            0x3F,                   // vehicle_status 字节最大值 (所有6位为1)
            2,                      // 故障编码类型最大值
            {127, 127, 127},       // 传感器数据最大值
            18446744073ULL, // 时间戳最大值 (uint64_t)
            2,                      // 扩展命令
            2,                      // 身份最大值
            2                       // 目的地最大值
        },
        
        // 测试3: 特殊浮点数值 (合法)
        {"Special float values (valid)",
            true,
            "20240123",
            "VIN12345678901234",
            0.0f,                   // 零
            -0.0f,                  // 负零
            0,
            60,
            2500,
            0x15,                   // 点火(01) + 手刹松开(00) + P档(00) = 0x15
            0,
            {85, 90, 100},
            1706000000ULL,
            1,
            0,
            0
        },
        
        // 测试4: 非法浮点数 (超出范围)
        {"Invalid float values (out of range)",
            false,
            "20240123",
            "VIN12345678901234",
            -181.0f,                // 经度超出范围
            91.0f,                  // 纬度超出范围
            0,
            60,
            2500,
            0x15,
            0,
            {85, 90, 100},
            1706000000ULL,
            1,
            0,
            0
        },
        
        // 测试5: 传感器数据边界值 (合法)
        {"Sensor data edge cases (valid)",
            true,
            "20240123",
            "VIN12345678901234",
            116.3975f,
            39.9086f,
            50,
            60,
            2500,
            0x15,
            0,
            {0, -1, 1},            // 零、负一、正一
            1706000000ULL,
            1,
            0,
            0
        },
        
        // 测试6: 中间值 (合法)
        {"Mid-range values (valid)",
            true,
            "20241231",
            "ABCDEFGHIJKLMNOPQ",
            120.5f,
            45.5f,
            1000,
            120,
            2000,
            0x2A,                   // 点火(10) + 手刹拉起(01) + N档(10) = 0x2A
            1,                      // 厂家自定义故障码
            {50, 60, 70},
            1000000000ULL,
            2,
            1,
            1
        },
    };
    
    for (const auto& tc : test_cases) {
        // 1. 准备测试数据 (小端序)
        std::vector<uint8_t> test_data;
        
        // 计算所需大小
        size_t total_size = 2 + 4 + 17 + 4 + 4 + 4 + 2 + 2 + 1 + 1 + 3 + 8 + 1 + 1 + 3;
        test_data.resize(total_size, 0);
        size_t offset = 0;
        
        try {
            // 填充数据
            // 1. messageId (固定为1)
            write_with_byte_order(&test_data[offset], static_cast<uint16_t>(1), ByteOrder::Little);
            offset += 2;
            
            // 2. date (BCD)
            std::string date_bcd = tc.date;
            if (date_bcd.length() != 8) {
                // 补全或截断到8位
                date_bcd.resize(8, '0');
            }
            for (size_t i = 0; i < 4; ++i) {
                std::string two_digits = date_bcd.substr(i * 2, 2);
                uint8_t high = (two_digits[0] >= '0' && two_digits[0] <= '9') ? two_digits[0] - '0' : 0;
                uint8_t low = (two_digits[1] >= '0' && two_digits[1] <= '9') ? two_digits[1] - '0' : 0;
                test_data[offset++] = (high << 4) | low;
            }
            
            // 3. vehicle_vin
            std::string vin_padded = tc.vehicle_vin;
            if (vin_padded.length() > 17) {
                vin_padded = vin_padded.substr(0, 17);
            }
            while (vin_padded.length() < 17) {
                vin_padded += '\0';
            }
            std::memcpy(&test_data[offset], vin_padded.data(), 17);
            offset += 17;
            
            // 4. longitude
            write_with_byte_order(&test_data[offset], tc.longitude, ByteOrder::Little);
            offset += 4;
            
            // 5. latitude
            write_with_byte_order(&test_data[offset], tc.latitude, ByteOrder::Little);
            offset += 4;
            
            // 6. altitude
            write_with_byte_order(&test_data[offset], tc.altitude, ByteOrder::Little);
            offset += 4;
            
            // 7. vehicle_speed
            write_with_byte_order(&test_data[offset], tc.vehicle_speed, ByteOrder::Little);
            offset += 2;
            
            // 8. engine_speed
            write_with_byte_order(&test_data[offset], tc.engine_speed, ByteOrder::Little);
            offset += 2;
            
            // 9. vehicle_status
            test_data[offset++] = tc.vehicle_status_byte;
            
            // 10. fault_code_type
            test_data[offset++] = tc.fault_code_type_value;
            
            // 11. sensor_data
            for (int8_t value : tc.sensor_data) {
                test_data[offset++] = static_cast<uint8_t>(value);
            }
            
            // 12. data_collection_time
            write_with_byte_order(&test_data[offset], tc.data_collection_time_seconds, ByteOrder::Little);
            offset += 8;
            
            // 13. extension_command
            test_data[offset++] = tc.extension_command;
            
            // 14. 根据扩展命令字添加对应的数据
            if (tc.extension_command == 1) {
                test_data[offset++] = tc.identity_value;
            } else if (tc.extension_command == 2) {
                test_data[offset++] = tc.location_value;
            }
            
            // 15. reserved (3字节填充)
            for (int i = 0; i < 3; ++i) {
                test_data[offset++] = 0x00;
            }
            
            // 验证偏移量与预期大小一致
            if (offset != total_size) {
                std::cerr << "    [FAIL] Size mismatch: expected " 
                         << total_size << ", got " << offset << std::endl;
                return false;
            }
            
            // 2. 执行反序列化
            NewMessage_comprehensive_6_Result result;
            ParseResult deserialize_result = deserialize_NewMessage_comprehensive_6(
                test_data.data(), test_data.size(), result, ByteOrder::Little);
            
            // 3. 验证反序列化结果
            if (tc.should_succeed) {
                // 预期成功的情况
                if (!deserialize_result.is_success()) {
                    std::cerr << "    [FAIL] Expected success but deserialize failed: " 
                             << deserialize_result.message 
                             << " (error code: " << deserialize_result.code << ")" << std::endl;
                    return false;
                }
                
                ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
                
                // 验证 messageId
                ASSERT_EQ(result.messageId, 1);
                
                // 验证 date (去掉前导零)
                std::string expected_date = tc.date;
                // 去掉前导零，但保持至少8位
                while (expected_date.length() > 1 && expected_date[0] == '0') {
                    expected_date = expected_date.substr(1);
                }
                if (expected_date.empty()) expected_date = "0";
                ASSERT_EQ(result.date, tc.date); // BCD应该保留所有数字
                
                // 验证 vehicle_vin (去掉尾随的null字符)
                std::string expected_vin = tc.vehicle_vin;
                if (expected_vin.length() > 17) {
                    expected_vin = expected_vin.substr(0, 17);
                }
                // 去掉尾随的null字符
                size_t null_pos = result.vehicle_vin.find('\0');
                if (null_pos != std::string::npos) {
                    ASSERT_EQ(result.vehicle_vin.substr(0, null_pos), expected_vin.substr(0, null_pos));
                } else {
                    ASSERT_EQ(result.vehicle_vin, expected_vin);
                }
                
                // 验证 location_data
                float tolerance = 0.00001f;
                ASSERT_TRUE(fabs(result.location_data.longitude - tc.longitude) < tolerance);
                ASSERT_TRUE(fabs(result.location_data.latitude - tc.latitude) < tolerance);
                
                // 验证 altitude
                ASSERT_EQ(result.altitude, tc.altitude);
                
                // 验证 vehicle_speed
                ASSERT_EQ(result.vehicle_speed, tc.vehicle_speed);
                
                // 验证 engine_speed
                ASSERT_EQ(result.engine_speed, tc.engine_speed);
                
                // 验证 vehicle_status 位域
                uint8_t ignition_bits = (tc.vehicle_status_byte >> 0) & 0x03;
                uint8_t handbrake_bits = (tc.vehicle_status_byte >> 2) & 0x03;
                uint8_t gear_bits = (tc.vehicle_status_byte >> 4) & 0x03;
                
                ASSERT_EQ(result.vehicle_status.ignition_status, ignition_bits);
                ASSERT_EQ(result.vehicle_status.handbrake_status, handbrake_bits);
                ASSERT_EQ(result.vehicle_status.gear_status, gear_bits);
                
                // 验证含义字符串
                // ignition_status含义
                std::string expected_ignition_meaning = "";
                if (ignition_bits == 0) expected_ignition_meaning = "熄火";
                else if (ignition_bits == 1) expected_ignition_meaning = "点火";
                else if (ignition_bits == 2) expected_ignition_meaning = "ACC 档";
                else if (ignition_bits == 3) expected_ignition_meaning = "ON 档";
                ASSERT_EQ(result.vehicle_status.ignition_status_meaning, expected_ignition_meaning);
                
                // handbrake_status含义
                std::string expected_handbrake_meaning = "";
                if (handbrake_bits == 0) expected_handbrake_meaning = "松开";
                else if (handbrake_bits == 1) expected_handbrake_meaning = "拉起";
                ASSERT_EQ(result.vehicle_status.handbrake_status_meaning, expected_handbrake_meaning);
                
                // gear_status含义
                std::string expected_gear_meaning = "";
                if (gear_bits == 0) expected_gear_meaning = "P档";
                else if (gear_bits == 1) expected_gear_meaning = "R档";
                else if (gear_bits == 2) expected_gear_meaning = "N档";
                ASSERT_EQ(result.vehicle_status.gear_status_meaning, expected_gear_meaning);
                
                // 验证 fault_code_type
                ASSERT_EQ(result.fault_code_type_value, tc.fault_code_type_value);
                
                std::string expected_fault_meaning = "Unknown";
                if (tc.fault_code_type_value == 0) expected_fault_meaning = "OBD标准DTC码";
                else if (tc.fault_code_type_value == 1) expected_fault_meaning = "厂家自定义故障码";
                else if (tc.fault_code_type_value == 2) expected_fault_meaning = "传感器硬件故障码";
                ASSERT_EQ(result.fault_code_type_meaning, expected_fault_meaning);
                
                // 验证 sensor_data
                ASSERT_EQ(result.sensor_data.size(), tc.sensor_data.size());
                for (size_t i = 0; i < tc.sensor_data.size(); ++i) {
                    ASSERT_EQ(result.sensor_data[i], tc.sensor_data[i]);
                }
                
                // 验证 data_collection_time (时间戳单位转换)
                uint64_t expected_nanos;
                bool conversion_ok = protocol_timestamp::seconds_to_nanos(tc.data_collection_time_seconds, expected_nanos);
                ASSERT_TRUE(conversion_ok);
                ASSERT_EQ(result.data_collection_time, expected_nanos);
                
                // 验证 extension_command
                ASSERT_EQ(result.extension_command, tc.extension_command);
                
                // 验证扩展命令对应的字段
                if (tc.extension_command == 1) {
                    ASSERT_EQ(result.identity_value, tc.identity_value);
                    
                    std::string expected_identity_meaning = "Unknown";
                    if (tc.identity_value == 0) expected_identity_meaning = "医生";
                    else if (tc.identity_value == 1) expected_identity_meaning = "教师";
                    else if (tc.identity_value == 2) expected_identity_meaning = "学生";
                    ASSERT_EQ(result.identity_meaning, expected_identity_meaning);
                } else if (tc.extension_command == 2) {
                    ASSERT_EQ(result.location_value, tc.location_value);
                    
                    std::string expected_location_meaning = "Unknown";
                    if (tc.location_value == 0) expected_location_meaning = "医院";
                    else if (tc.location_value == 1) expected_location_meaning = "学校";
                    else if (tc.location_value == 2) expected_location_meaning = "饭馆";
                    ASSERT_EQ(result.location_meaning, expected_location_meaning);
                }
                
                // 4. 执行序列化 (小端序)
                std::vector<uint8_t> output_buffer(test_data.size(), 0);
                WriteResult serialize_result = serialize_NewMessage_comprehensive_6(
                    result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);
                
                // 5. 验证序列化结果
                if (!serialize_result.is_success()) {
                    std::cerr << "    [FAIL] Serialization failed: " 
                             << serialize_result.message 
                             << " (error code: " << serialize_result.code << ")" << std::endl;
                    return false;
                }
                
                ASSERT_EQ(serialize_result.bytes_written, test_data.size());
                // 6. 验证序列化后的数据与原始数据一致
                ASSERT_MEM_EQ(output_buffer.data(), test_data.data(), test_data.size());   
            } else {
                // 预期失败的情况
                if (deserialize_result.is_success()) {
                    std::cerr << "    [FAIL] Expected failure but deserialize succeeded" << std::endl;
                    return false;
                }
                
                // 验证错误类型是RangeViolation（对于超出范围的值）
                ASSERT_EQ(deserialize_result.code, ErrorCode::RangeViolation);
                std::cout << "    [OK] Expected validation error: " 
                         << deserialize_result.message << std::endl;
            }
            
        } catch (const std::exception& e) {
            std::cerr << "    [ERROR] " << tc.name << " - Exception: " << e.what() << std::endl;
            return false;
        }
        
        std::cout << "    [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_comprehensive_6_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_comprehensive_6 的错误处理
 * 
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_comprehensive_6_error_handling()
{
    test_utils::test_begin("newmessage_comprehensive_6_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_comprehensive_6_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_comprehensive_6(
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
        NewMessage_comprehensive_6_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_comprehensive_6(
            nullptr,
            10,  // 需要数据
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试无效的messageId
    {
        // 构造包含无效messageId的数据
        uint8_t invalid_messageid_data[10] = {0};
        // messageId 应该为1，这里设为2
        write_with_byte_order(invalid_messageid_data, static_cast<uint16_t>(2), ByteOrder::Little);
        
        NewMessage_comprehensive_6_Result result_data;
        ParseResult invalid_messageid_result = deserialize_NewMessage_comprehensive_6(
            invalid_messageid_data,
            2,  // 只有messageId
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_messageid_result.is_success());
        ASSERT_EQ(invalid_messageid_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid messageId test passed" << std::endl;
    }

    // 4. 测试反序列化时数据不足的情况
    {
        // 只有部分字段，没有完整数据
        uint8_t insufficientData[20] = {0};
        size_t offset = 0;
        
        // 填充部分有效数据
        write_with_byte_order(&insufficientData[offset], static_cast<uint16_t>(1), ByteOrder::Little);
        offset += 2;
        
        // date (4字节BCD)
        std::string date_bcd = "20240123";
        for (size_t i = 0; i < 4; ++i) {
            std::string two_digits = date_bcd.substr(i * 2, 2);
            uint8_t high = two_digits[0] - '0';
            uint8_t low = two_digits[1] - '0';
            insufficientData[offset++] = (high << 4) | low;
        }
        
        // 只有部分数据，缺少后续字段
        NewMessage_comprehensive_6_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_comprehensive_6(
            insufficientData,
            offset,  // 只有部分数据
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data test passed" << std::endl;
    }

    // 5. 测试无效的扩展命令字
    {
        // 构造包含无效命令字的数据
        uint8_t invalid_command_data[100] = {0};
        size_t offset = 0;
        
        // 填充有效的前置字段
        write_with_byte_order(&invalid_command_data[offset], static_cast<uint16_t>(1), ByteOrder::Little);
        offset += 2;
        
        // date
        std::string date_bcd = "20240123";
        for (size_t i = 0; i < 4; ++i) {
            std::string two_digits = date_bcd.substr(i * 2, 2);
            uint8_t high = two_digits[0] - '0';
            uint8_t low = two_digits[1] - '0';
            invalid_command_data[offset++] = (high << 4) | low;
        }
        
        // vehicle_vin
        std::string vin = "VIN12345678901234";
        std::memcpy(&invalid_command_data[offset], vin.data(), 17);
        offset += 17;
        
        // longitude
        write_with_byte_order(&invalid_command_data[offset], 116.3975f, ByteOrder::Little);
        offset += 4;
        
        // latitude
        write_with_byte_order(&invalid_command_data[offset], 39.9086f, ByteOrder::Little);
        offset += 4;
        
        // altitude
        write_with_byte_order(&invalid_command_data[offset], 50, ByteOrder::Little);
        offset += 4;
        
        // vehicle_speed
        write_with_byte_order(&invalid_command_data[offset], static_cast<uint16_t>(60), ByteOrder::Little);
        offset += 2;
        
        // engine_speed
        write_with_byte_order(&invalid_command_data[offset], static_cast<uint16_t>(2500), ByteOrder::Little);
        offset += 2;
        
        // vehicle_status
        uint8_t vehicle_status_raw = 0x15;
        invalid_command_data[offset++] = vehicle_status_raw;
        
        // fault_code_type
        invalid_command_data[offset++] = 0;
        
        // sensor_data
        invalid_command_data[offset++] = 85;
        invalid_command_data[offset++] = 90;
        invalid_command_data[offset++] = 100;
        
        // data_collection_time
        write_with_byte_order(&invalid_command_data[offset], 1706000000ULL, ByteOrder::Little);
        offset += 8;
        
        // 无效命令字
        invalid_command_data[offset++] = 99;  // 无效的extension_command
        
        NewMessage_comprehensive_6_Result result_data;
        ParseResult invalid_command_result = deserialize_NewMessage_comprehensive_6(
            invalid_command_data,
            offset,
            result_data,
            ByteOrder::Little
        );
        ASSERT_FALSE(invalid_command_result.is_success());
        ASSERT_EQ(invalid_command_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid extension_command test passed" << std::endl;
    }

    // 6. 测试无效的BCD日期
    {
        // 构造包含无效BCD日期的数据
        uint8_t invalid_bcd_data[100] = {0};
        size_t offset = 0;
        
        // messageId
        write_with_byte_order(&invalid_bcd_data[offset], static_cast<uint16_t>(1), ByteOrder::Little);
        offset += 2;
        
        // 无效BCD日期：包含非数字字符
        invalid_bcd_data[offset++] = 0xFF;  // 无效BCD
        invalid_bcd_data[offset++] = 0x12;
        invalid_bcd_data[offset++] = 0x34;
        invalid_bcd_data[offset++] = 0x56;
        
        // 其他字段填充有效数据...
        
        NewMessage_comprehensive_6_Result result_data;
        ParseResult invalid_bcd_result = deserialize_NewMessage_comprehensive_6(
            invalid_bcd_data,
            offset,
            result_data,
            ByteOrder::Little
        );
        // BCD解析函数应验证有效性
        ASSERT_FALSE(invalid_bcd_result.is_success());
        std::cout << "  [OK] Invalid BCD date test executed" << std::endl;
    }

    // 7. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_comprehensive_6_Result original_data;
        original_data.messageId = 1;
        original_data.date = "20240123";
        original_data.vehicle_vin = "VIN12345678901234";
        original_data.location_data.longitude = 116.3975f;
        original_data.location_data.latitude = 39.9086f;
        original_data.altitude = 50;
        original_data.vehicle_speed = 60;
        original_data.engine_speed = 2500;
        original_data.vehicle_status.ignition_status = 1;
        original_data.vehicle_status.handbrake_status = 0;
        original_data.vehicle_status.gear_status = 0;
        original_data.fault_code_type_value = 0;
        original_data.sensor_data = {85, 90, 100};
        original_data.data_collection_time = 1706000000ULL * 1000000000ULL; // 转换为纳秒
        original_data.extension_command = 1;
        original_data.identity_value = 0;
        
        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_comprehensive_6(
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
        NewMessage_comprehensive_6_Result original_data;
        original_data.messageId = 1;
        
        WriteResult null_buffer_result = serialize_NewMessage_comprehensive_6(
            original_data,
            nullptr,
            100,
            ByteOrder::Little
        );
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 9. 测试序列化时缓冲区不足的情况
    {
        NewMessage_comprehensive_6_Result original_data;
        original_data.messageId = 1;
        original_data.date = "20240123";
        original_data.vehicle_vin = "VIN12345678901234";
        original_data.location_data.longitude = 116.3975f;
        original_data.location_data.latitude = 39.9086f;
        original_data.altitude = 50;
        original_data.vehicle_speed = 60;
        original_data.engine_speed = 2500;
        original_data.vehicle_status.ignition_status = 1;
        original_data.vehicle_status.handbrake_status = 0;
        original_data.vehicle_status.gear_status = 0;
        original_data.fault_code_type_value = 0;
        original_data.sensor_data = {85, 90, 100};
        original_data.data_collection_time = 1706000000ULL * 1000000000ULL;
        original_data.extension_command = 1;
        original_data.identity_value = 0;
        
        // 需要缓冲区大小
        size_t needed_size = 2 + 4 + 17 + 4 + 4 + 4 + 2 + 2 + 1 + 1 + 3 + 8 + 1 + 1 + 3;
        // 只分配10字节
        uint8_t tiny_buffer[10];
        WriteResult tiny_buffer_result = serialize_NewMessage_comprehensive_6(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 10. 测试序列化时传感器数据大小不匹配
    {
        NewMessage_comprehensive_6_Result original_data;
        original_data.messageId = 1;
        original_data.date = "20240123";
        original_data.vehicle_vin = "VIN12345678901234";
        original_data.location_data.longitude = 116.3975f;
        original_data.location_data.latitude = 39.9086f;
        original_data.altitude = 50;
        original_data.vehicle_speed = 60;
        original_data.engine_speed = 2500;
        original_data.vehicle_status.ignition_status = 1;
        original_data.vehicle_status.handbrake_status = 0;
        original_data.vehicle_status.gear_status = 0;
        original_data.fault_code_type_value = 0;
        original_data.sensor_data = {85, 90};  // 只有2个元素，应该是3个
        original_data.data_collection_time = 1706000000ULL * 1000000000ULL;
        original_data.extension_command = 1;
        original_data.identity_value = 0;
        
        uint8_t buffer[100];
        WriteResult sensor_size_mismatch_result = serialize_NewMessage_comprehensive_6(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little
        );
        ASSERT_FALSE(sensor_size_mismatch_result.is_success());
        ASSERT_EQ(sensor_size_mismatch_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Sensor data size mismatch during serialization test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_comprehensive_6_error_handling");
    return true;
}

/**
 * @brief 主测试函数
 */
// int main() {
//     std::cout << "Starting NewMessage_comprehensive_6 parser tests (Little Endian)...\n" << std::endl;
    
//     bool all_passed = true;
    
//     // 运行所有测试
//     all_passed &= test_newmessage_comprehensive_6_normal_values();
//     std::cout << std::endl;
    
//     all_passed &= test_newmessage_comprehensive_6_boundary_values();
//     std::cout << std::endl;
    
//     all_passed &= test_newmessage_comprehensive_6_error_handling();
//     std::cout << std::endl;
    
//     if (all_passed) {
//         std::cout << "\n========================================\n";
//         std::cout << "ALL TESTS PASSED!\n";
//         std::cout << "========================================\n";
//         return 0;
//     } else {
//         std::cout << "\n========================================\n";
//         std::cout << "SOME TESTS FAILED!\n";
//         std::cout << "========================================\n";
//         return 1;
//     }
// }