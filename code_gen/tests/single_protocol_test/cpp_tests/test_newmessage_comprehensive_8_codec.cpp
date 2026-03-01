// test_newmessage_comprehensive_8_codec.cpp
// 小端序下，针对故障上报协议的测试
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iomanip>
#include "newmessage_comprehensive_8_codec.h"
#include "protocol_timestamp.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_comprehensive_8 的基本功能 - 序列化和反序列化
 *
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 * 测试flag字段为0和1时的不同情况
 */
bool test_newmessage_comprehensive_8_normal_values()
{
    test_utils::test_begin("newmessage_comprehensive_8_normal_values (Little Endian)");

    // 1. 测试两种情况：flag=0 和 flag=1
    struct TestCase
    {
        const char *name;
        uint8_t flag; // 是否进行历史记录：0-不需要、1-需要
        // 通用字段
        std::string date;            // BCD格式: YYYYMMDD
        std::string vehicle_vin;     // 17字节车架号
        float longitude;             // 经度
        float latitude;              // 纬度
        uint64_t fault_time_seconds; // 故障发生时间(秒)
        uint8_t fault_level_raw;     // 故障级别原始值
        std::string dtc_code;        // 故障码(BCD)
        std::string fault_desc;      // 故障描述(变长字符串)
        // fault_occur_status 字段
        uint16_t vehicle_speed; // 车速
        uint16_t engine_speed;  // 转速
        int16_t coolant_temp;   // 水温
        float oil_pressure;     // 油压
        int16_t voltage_offset; // 电压偏移
        // sys_status 位字段
        uint8_t sys_status_byte;   // 整个状态字节
        uint8_t fault_counter;     // 故障计数器
        uint8_t maint_suggest_raw; // 维修建议原始值
        std::string svc_prov_code; // 服务商代码
        // flag=1时的历史记录字段
        uint32_t fault_last_occurrence_ts; // 上次发生时间
        uint16_t fault_frequency;          // 故障频率
        // 辅助信息
        size_t expected_min_size; // 预期最小字节数(不含变长字符串)
    };

    // 基本大小计算(小端序下相同，只是字节序不同)：
    // messageId(2) + date(4) + vehicle_vin(17) + location(4+4) + fault_time(8) + fault_level(1) + dtc_code(4)
    // + fault_desc(变长，长度+1) + fault_occur_status(2+2+2+4+2) + sys_status(1) + fault_counter(1)
    // + maint_suggest(1) + svc_prov_code(10) + flag(1) + (flag=1时:4+2) + reserved(2)

    TestCase test_cases[] = {
        // 测试1: flag=0 - 不需要历史记录
        {"Flag 0 - No history records",
         0,                    // flag = 0
         "20240123",           // date
         "VIN12345678901234",  // vehicle_vin (17字节)
         116.3975f,            // longitude (北京经度)
         39.9086f,             // latitude (北京纬度)
         1706000000ULL,        // fault_time_seconds (2024-01-23 12:26:40)
         2,                    // fault_level_raw (一般故障)
         "00101",              // dtc_code (BCD格式，需要8位数字，后面用0填充)
         "空气流量传感器故障", // fault_desc
         // fault_occur_status
         60,   // vehicle_speed (60 km/h)
         2500, // engine_speed (2500 rpm)
         85,   // coolant_temp (85℃)
         2.5f, // oil_pressure (2.5 bar)
         12,   // voltage_offset (12 mV)
         // sys_status 字节
         // bit0: ecu_comm_status(0=正常) + bit1: can_bus_status(0=正常) + bit2: supply_voltage(1=异常)
         // 00000100 = 0x04
         0x04, // sys_status_byte
         // 其他字段
         3,        // fault_counter (第3次故障)
         2,        // maint_suggest_raw (立即维修)
         "SVC001", // svc_prov_code
         // flag=0时，历史记录字段不使用
         0, // fault_last_occurrence_ts
         0, // fault_frequency
         // 预期最小大小(不含变长字符串)
         2 + 4 + 17 + 4 + 4 + 8 + 1 + 4 + (0) + (2 + 2 + 2 + 4 + 2) + 1 + 1 + 1 + 10 + 1 + 4 + 2 + 2},

        // 测试2: flag=1 - 需要历史记录
        {"Flag 1 - With history records",
         1,                          // flag = 1
         "20231231",                 // date
         "VIN98765432109876",        // vehicle_vin (17字节)
         -122.4194f,                 // longitude (旧金山经度)
         37.7749f,                   // latitude (旧金山纬度)
         1706001000ULL,              // fault_time_seconds (2024-01-23 12:30:00)
         3,                          // fault_level_raw (严重故障)
         "01234",                    // dtc_code (BCD格式)
         "电池电压过低，请立即检查", // fault_desc (较长描述)
         // fault_occur_status
         80,   // vehicle_speed (80 km/h)
         3000, // engine_speed (3000 rpm)
         90,   // coolant_temp (90℃)
         3.0f, // oil_pressure (3.0 bar)
         -5,   // voltage_offset (-5 mV)
         // sys_status 字节
         // bit0: ecu_comm_status(1=异常) + bit1: can_bus_status(0=正常) + bit2: supply_voltage(0=正常)
         // 00000001 = 0x01
         0x01, // sys_status_byte
         // 其他字段
         5,           // fault_counter (第5次故障)
         3,           // maint_suggest_raw (拖车救援)
         "SVC002ABC", // svc_prov_code
         // flag=1时的历史记录字段
         1705800000ULL, // fault_last_occurrence_ts (上次发生时间)
         10,            // fault_frequency (故障频率10次)
         // 预期最小大小(不含变长字符串)
         2 + 4 + 17 + 4 + 4 + 8 + 1 + 4 + (0) + (2 + 2 + 2 + 4 + 2) + 1 + 1 + 1 + 10 + 1 + 4 + 2 + 2},

        // 测试3: 各种状态组合
        {"Various status combinations",
         1,                   // flag = 1
         "20240101",          // date
         "VIN00000000000000", // vehicle_vin
         0.0f,                // longitude
         0.0f,                // latitude
         0ULL,                // fault_time_seconds
         1,                   // fault_level_raw (警告)
         "0000",              // dtc_code
         "Test fault",        // fault_desc
         // fault_occur_status
         0,    // vehicle_speed
         0,    // engine_speed
         -40,  // coolant_temp (最小值)
         0.0f, // oil_pressure
         -500, // voltage_offset (最小值)
         // sys_status 字节
         // bit0: ecu_comm_status(1=异常) + bit1: can_bus_status(1=异常) + bit2: supply_voltage(1=异常)
         // 00000111 = 0x07
         0x07, // sys_status_byte
         // 其他字段
         0,  // fault_counter
         0,  // maint_suggest_raw (继续监控)
         "", // svc_prov_code
         // flag=1时的历史记录字段
         0, // fault_last_occurrence_ts
         0, // fault_frequency
         // 预期最小大小(不含变长字符串)
         2 + 4 + 17 + 4 + 4 + 8 + 1 + 4 + (0) + (2 + 2 + 2 + 4 + 2) + 1 + 1 + 1 + 10 + 1 + 4 + 2 + 2},
    };

    for (const auto &tc : test_cases)
    {
        // 1. 准备测试数据 (小端序)
        std::vector<uint8_t> test_data;

        // 先计算fault_desc的长度(包括null终止符)
        size_t fault_desc_len = tc.fault_desc.length() + 1;

        // 计算总大小
        size_t total_size = tc.expected_min_size + fault_desc_len;
        test_data.resize(total_size, 0);
        size_t offset = 0;

        // 1. messageId (2字节，固定为2)
        write_with_byte_order(&test_data[offset], static_cast<uint16_t>(2), ByteOrder::Little);
        offset += 2;

        // 2. date (4字节BCD码) - BCD码不受字节序影响
        std::string date_bcd = tc.date;
        // 确保date是8位数字
        if (date_bcd.length() < 8)
        {
            date_bcd = std::string(8 - date_bcd.length(), '0') + date_bcd;
        }
        else if (date_bcd.length() > 8)
        {
            date_bcd = date_bcd.substr(0, 8);
        }

        for (size_t i = 0; i < 4; ++i)
        {
            std::string two_digits = date_bcd.substr(i * 2, 2);
            uint8_t high = (two_digits[0] >= '0' && two_digits[0] <= '9') ? two_digits[0] - '0' : 0;
            uint8_t low = (two_digits[1] >= '0' && two_digits[1] <= '9') ? two_digits[1] - '0' : 0;
            test_data[offset++] = (high << 4) | low;
        }

        // 3. vehicle_vin (17字节定长字符串) - 字符串不受字节序影响
        std::string vin_padded = tc.vehicle_vin;
        if (vin_padded.length() > 17)
        {
            vin_padded = vin_padded.substr(0, 17);
        }
        while (vin_padded.length() < 17)
        {
            vin_padded += '\0';
        }
        std::memcpy(&test_data[offset], vin_padded.data(), 17);
        offset += 17;

        // 4. longitude (4字节浮点数) - 小端序
        write_with_byte_order(&test_data[offset], tc.longitude, ByteOrder::Little);
        offset += 4;

        // 5. latitude (4字节浮点数) - 小端序
        write_with_byte_order(&test_data[offset], tc.latitude, ByteOrder::Little);
        offset += 4;

        // 6. fault_time (8字节) - 小端序
        write_with_byte_order(&test_data[offset], tc.fault_time_seconds, ByteOrder::Little);
        offset += 8;

        // 7. fault_level (1字节) - 不受字节序影响
        test_data[offset++] = tc.fault_level_raw;

        // 8. dtc_code (4字节BCD码) - BCD码不受字节序影响
        std::string dtc_bcd = tc.dtc_code;
        // 确保dtc_code是8位数字或更少
        if (dtc_bcd.length() < 8)
        {
            dtc_bcd = std::string(8 - dtc_bcd.length(), '0') + dtc_bcd;
        }
        else if (dtc_bcd.length() > 8)
        {
            dtc_bcd = dtc_bcd.substr(0, 8);
        }

        for (size_t i = 0; i < 4; ++i)
        {
            std::string two_digits = dtc_bcd.substr(i * 2, 2);
            uint8_t high = (two_digits[0] >= '0' && two_digits[0] <= '9') ? two_digits[0] - '0' : 0;
            uint8_t low = (two_digits[1] >= '0' && two_digits[1] <= '9') ? two_digits[1] - '0' : 0;
            test_data[offset++] = (high << 4) | low;
        }

        // 9. fault_desc (变长字符串，以null结尾) - 字符串不受字节序影响
        std::memcpy(&test_data[offset], tc.fault_desc.data(), tc.fault_desc.length());
        offset += tc.fault_desc.length();
        test_data[offset++] = '\0'; // null终止符

        // 10. fault_occur_status 结构体 - 小端序
        // vehicle_speed (2字节)
        write_with_byte_order(&test_data[offset], tc.vehicle_speed, ByteOrder::Little);
        offset += 2;

        // engine_speed (2字节)
        write_with_byte_order(&test_data[offset], tc.engine_speed, ByteOrder::Little);
        offset += 2;

        // coolant_temp (2字节有符号整数)
        write_with_byte_order(&test_data[offset], tc.coolant_temp, ByteOrder::Little);
        offset += 2;

        // oil_pressure (4字节浮点数)
        write_with_byte_order(&test_data[offset], tc.oil_pressure, ByteOrder::Little);
        offset += 4;

        // voltage_offset (2字节有符号整数)
        write_with_byte_order(&test_data[offset], tc.voltage_offset, ByteOrder::Little);
        offset += 2;

        // 11. sys_status (1字节) - 不受字节序影响
        test_data[offset++] = tc.sys_status_byte;

        // 12. fault_counter (1字节) - 不受字节序影响
        test_data[offset++] = tc.fault_counter;

        // 13. maint_suggest (1字节) - 不受字节序影响
        test_data[offset++] = tc.maint_suggest_raw;

        // 14. svc_prov_code (10字节定长字符串) - 字符串不受字节序影响
        std::string svc_padded = tc.svc_prov_code;
        if (svc_padded.length() > 10)
        {
            svc_padded = svc_padded.substr(0, 10);
        }
        while (svc_padded.length() < 10)
        {
            svc_padded += '\0';
        }
        std::memcpy(&test_data[offset], svc_padded.data(), 10);
        offset += 10;

        // 15. flag (1字节) - 不受字节序影响
        test_data[offset++] = tc.flag;

        // 16. fault_history_records
        // fault_last_occurrence_ts (4字节) - 小端序
        write_with_byte_order(&test_data[offset], tc.fault_last_occurrence_ts, ByteOrder::Little);
        offset += 4;

        // fault_frequency (2字节) - 小端序
        write_with_byte_order(&test_data[offset], tc.fault_frequency, ByteOrder::Little);
        offset += 2;

        // 17. reserved (2字节填充)
        for (int i = 0; i < 2; ++i)
        {
            test_data[offset++] = 0x00;
        }

        // 验证偏移量与预期大小一致
        if (offset != total_size)
        {
            std::cerr << "  [FAIL] " << tc.name << " - Size mismatch: expected "
                      << total_size << ", got " << offset << std::endl;
            return false;
        }

        // 2. 执行反序列化
        NewMessage_comprehensive_8_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_comprehensive_8(
            test_data.data(), test_data.size(), result, ByteOrder::Little);

        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());

        // 验证通用字段
        ASSERT_EQ(result.messageId, 2);   // 固定为2
        ASSERT_EQ(result.date, date_bcd); // BCD应该保留所有数字

        // 车架号验证
        std::string expected_vin = tc.vehicle_vin;
        if (expected_vin.length() > 17)
        {
            expected_vin = expected_vin.substr(0, 17);
        }
        // 去掉尾随的null字符
        size_t null_pos = result.vehicle_vin.find('\0');
        if (null_pos != std::string::npos)
        {
            ASSERT_EQ(result.vehicle_vin.substr(0, null_pos), expected_vin.substr(0, null_pos));
        }
        else
        {
            ASSERT_EQ(result.vehicle_vin, expected_vin);
        }

        // 位置验证
        float tolerance = 0.00001f;
        ASSERT_TRUE(fabs(result.location_data.longitude - tc.longitude) < tolerance);
        ASSERT_TRUE(fabs(result.location_data.latitude - tc.latitude) < tolerance);

        // 时间戳验证
        uint64_t expected_nanos;
        bool conversion_ok = protocol_timestamp::seconds_to_nanos(tc.fault_time_seconds, expected_nanos);
        ASSERT_TRUE(conversion_ok);
        ASSERT_EQ(result.fault_time, expected_nanos);

        // 故障级别验证
        ASSERT_EQ(result.fault_level_value, tc.fault_level_raw);
        // 验证含义字符串
        if (tc.fault_level_raw == 1)
        {
            ASSERT_EQ(result.fault_level_meaning, "警告");
        }
        else if (tc.fault_level_raw == 2)
        {
            ASSERT_EQ(result.fault_level_meaning, "一般故障");
        }
        else if (tc.fault_level_raw == 3)
        {
            ASSERT_EQ(result.fault_level_meaning, "严重故障");
        }
        else if (tc.fault_level_raw == 4)
        {
            ASSERT_EQ(result.fault_level_meaning, "紧急故障");
        }
        else
        {
            ASSERT_EQ(result.fault_level_meaning, "Unknown");
        }

        // dtc_code验证
        ASSERT_EQ(result.dtc_code, dtc_bcd);

        // fault_desc验证
        ASSERT_EQ(result.fault_desc, tc.fault_desc);

        // fault_occur_status验证
        ASSERT_EQ(result.fault_occur_status.vehicle_speed, tc.vehicle_speed);
        ASSERT_EQ(result.fault_occur_status.engine_speed, tc.engine_speed);
        ASSERT_EQ(result.fault_occur_status.coolant_temp, tc.coolant_temp);
        ASSERT_TRUE(fabs(result.fault_occur_status.oil_pressure - tc.oil_pressure) < tolerance);
        ASSERT_EQ(result.fault_occur_status.voltage_offset, tc.voltage_offset);

        // sys_status验证
        uint8_t ecu_comm_status_bits = (tc.sys_status_byte >> 0) & 0x01;
        uint8_t can_bus_status_bits = (tc.sys_status_byte >> 1) & 0x01;
        uint8_t supply_voltage_bits = (tc.sys_status_byte >> 2) & 0x01;

        ASSERT_EQ(result.sys_status.ecu_comm_status, ecu_comm_status_bits);
        if (ecu_comm_status_bits == 0)
        {
            ASSERT_EQ(result.sys_status.ecu_comm_status_meaning, "正常");
        }
        else
        {
            ASSERT_EQ(result.sys_status.ecu_comm_status_meaning, "异常");
        }

        ASSERT_EQ(result.sys_status.can_bus_status, can_bus_status_bits);
        if (can_bus_status_bits == 0)
        {
            ASSERT_EQ(result.sys_status.can_bus_status_meaning, "正常");
        }
        else
        {
            ASSERT_EQ(result.sys_status.can_bus_status_meaning, "异常");
        }

        ASSERT_EQ(result.sys_status.supply_voltagesupply_voltage, supply_voltage_bits);
        if (supply_voltage_bits == 0)
        {
            ASSERT_EQ(result.sys_status.supply_voltagesupply_voltage_meaning, "正常");
        }
        else
        {
            ASSERT_EQ(result.sys_status.supply_voltagesupply_voltage_meaning, "异常");
        }

        // fault_counter验证
        ASSERT_EQ(result.fault_counter, tc.fault_counter);

        // maint_suggest验证
        ASSERT_EQ(result.maint_suggest_value, tc.maint_suggest_raw);
        if (tc.maint_suggest_raw == 0)
        {
            ASSERT_EQ(result.maint_suggest_meaning, "继续监控");
        }
        else if (tc.maint_suggest_raw == 1)
        {
            ASSERT_EQ(result.maint_suggest_meaning, "尽快检查");
        }
        else if (tc.maint_suggest_raw == 2)
        {
            ASSERT_EQ(result.maint_suggest_meaning, "立即维修");
        }
        else if (tc.maint_suggest_raw == 3)
        {
            ASSERT_EQ(result.maint_suggest_meaning, "拖车救援");
        }
        else
        {
            ASSERT_EQ(result.maint_suggest_meaning, "Unknown");
        }

        // svc_prov_code验证
        std::string expected_svc = tc.svc_prov_code;
        if (expected_svc.length() > 10)
        {
            expected_svc = expected_svc.substr(0, 10);
        }
        null_pos = result.svc_prov_code.find('\0');
        if (null_pos != std::string::npos)
        {
            ASSERT_EQ(result.svc_prov_code.substr(0, null_pos), expected_svc.substr(0, null_pos));
        }
        else
        {
            ASSERT_EQ(result.svc_prov_code, expected_svc);
        }

        // flag验证
        ASSERT_EQ(result.flag, tc.flag);

        // fault_history_records验证
        if (tc.flag == 1)
        {
            ASSERT_EQ(result.fault_history_records.fault_last_occurrence_ts, tc.fault_last_occurrence_ts);
            ASSERT_EQ(result.fault_history_records.fault_frequency, tc.fault_frequency);
        }
        else
        {
            // flag=0时，这些字段应该保持默认值(0)
            ASSERT_EQ(result.fault_history_records.fault_last_occurrence_ts, 0);
            ASSERT_EQ(result.fault_history_records.fault_frequency, 0);
        }

        // 4. 执行序列化
        // 计算序列化所需缓冲区大小（注意：序列化函数总是包含历史记录结构体）
        size_t serialized_size = 0;
        serialized_size = test_data.size();
        std::vector<uint8_t> output_buffer(serialized_size, 0);
        WriteResult serialize_result = serialize_NewMessage_comprehensive_8(
            result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);

        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, serialized_size);

        // 6. 验证序列化后的数据与原始数据一致
        // 注意：对于定长字符串字段，原始数据中可能包含null填充，而序列化会重新生成填充
        // 所以我们需要比较有效内容部分

        // 跳过messageId比较（已经验证）
        size_t cmp_offset = 2;

        // 比较date (4字节BCD) - 不受字节序影响
        ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 4);
        cmp_offset += 4;

        // 比较vehicle_vin (17字节)
        // 由于可能有null填充，我们只比较有效部分
        size_t vin_len = strlen(reinterpret_cast<const char *>(test_data.data() + cmp_offset));
        vin_len = (vin_len < 17) ? vin_len : 17;
        ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, vin_len);
        // 填充部分应该都是0
        for (size_t i = vin_len; i < 17; i++)
        {
            ASSERT_EQ(output_buffer[cmp_offset + i], 0);
        }
        cmp_offset += 17;

        // 比较location_data (8字节) - 小端序
        // 注意：浮点数在小端序下的字节表示可能不同，我们直接比较字节
        ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 8);
        cmp_offset += 8;

        // 比较fault_time (8字节) - 小端序
        ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 8);
        cmp_offset += 8;

        // 比较fault_level (1字节)
        ASSERT_EQ(output_buffer[cmp_offset], test_data[cmp_offset]);
        cmp_offset += 1;

        // 比较dtc_code (4字节BCD) - 不受字节序影响
        ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 4);
        cmp_offset += 4;

        // 比较fault_desc (变长字符串)
        // 找到原始fault_desc的结束位置
        size_t orig_fault_desc_len = 0;
        while (cmp_offset + orig_fault_desc_len < test_data.size() &&
               test_data[cmp_offset + orig_fault_desc_len] != 0)
        {
            orig_fault_desc_len++;
        }
        orig_fault_desc_len++; // 包括null终止符

        // 比较字符串内容
        ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, orig_fault_desc_len);
        cmp_offset += orig_fault_desc_len;

        // 比较fault_occur_status (12字节) - 小端序
        ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 12);
        cmp_offset += 12;

        // 比较sys_status (1字节)
        ASSERT_EQ(output_buffer[cmp_offset], test_data[cmp_offset]);
        cmp_offset += 1;

        // 比较fault_counter (1字节)
        ASSERT_EQ(output_buffer[cmp_offset], test_data[cmp_offset]);
        cmp_offset += 1;

        // 比较maint_suggest (1字节)
        ASSERT_EQ(output_buffer[cmp_offset], test_data[cmp_offset]);
        cmp_offset += 1;

        // 比较svc_prov_code (10字节)
        size_t svc_len = strlen(reinterpret_cast<const char *>(test_data.data() + cmp_offset));
        svc_len = (svc_len < 10) ? svc_len : 10;
        ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, svc_len);
        // 填充部分应该都是0
        for (size_t i = svc_len; i < 10; i++)
        {
            ASSERT_EQ(output_buffer[cmp_offset + i], 0);
        }
        cmp_offset += 10;

        // 比较flag (1字节)
        ASSERT_EQ(output_buffer[cmp_offset], test_data[cmp_offset]);
        cmp_offset += 1;

        // 比较fault_history_records
        // fault_last_occurrence_ts (4字节) - 小端序
        ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 4);
        cmp_offset += 4;

        // fault_frequency (2字节) - 小端序
        ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 2);
        cmp_offset += 2;

        // 比较reserved (2字节填充)
        ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 2);

        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_comprehensive_8_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_comprehensive_8 在边界值情况下的序列化和反序列化
 *
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_comprehensive_8_boundary_values()
{
    test_utils::test_begin("newmessage_comprehensive_8_boundary_values (Little Endian)");

    // 测试边界值组合
    struct BoundaryTestCase
    {
        const char *name;
        bool should_succeed; // 预期反序列化是否成功
        // 关键字段边界值
        float longitude;
        float latitude;
        uint64_t fault_time_seconds;
        uint8_t fault_level_raw;
        uint16_t vehicle_speed;
        uint16_t engine_speed;
        int16_t coolant_temp;
        float oil_pressure;
        int16_t voltage_offset;
        uint8_t fault_counter;
        uint8_t flag;
        // 其他字段使用默认值
    };

    BoundaryTestCase test_cases[] = {
        // 测试1: 最小值 (合法)
        {
            "Minimum values (valid)",
            true,
            -180.0f, // 经度最小值
            -90.0f,  // 纬度最小值
            0ULL,    // 时间戳最小值
            1,       // 故障级别最小值
            0,       // 车速最小值
            0,       // 转速最小值
            -40,     // 水温最小值
            0.0f,    // 油压最小值
            -500,    // 电压偏移最小值
            0,       // 故障计数器最小值
            0        // flag最小值
        },

        // 测试2: 最大值 (合法)
        {
            "Maximum values (valid)",
            true,
            180.0f,         // 经度最大值
            90.0f,          // 纬度最大值
            18446744073ULL, // 时间戳最大值
            4,              // 故障级别最大值
            255,            // 车速最大值 (根据协议范围)
            8000,           // 转速最大值 (根据协议范围)
            150,            // 水温最大值
            500.0f,         // 油压最大值
            500,            // 电压偏移最大值
            255,            // 故障计数器最大值 (uint8_t)
            1               // flag最大值
        },

        // 测试3: 零值和中间值 (合法)
        {
            "Zero and mid values (valid)",
            true,
            0.0f,          // 经度零值
            0.0f,          // 纬度零值
            1000000000ULL, // 时间戳中间值
            2,             // 故障级别中间值
            120,           // 车速中间值
            4000,          // 转速中间值
            85,            // 水温中间值
            2.5f,          // 油压中间值
            0,             // 电压偏移零值
            10,            // 故障计数器中间值
            1              // flag=1
        },

        // 测试4: 非法浮点数 (超出范围)
        {
            "Invalid float values (out of range)",
            false,
            -181.0f, // 经度超出范围
            91.0f,   // 纬度超出范围
            1000000000ULL,
            2,
            120,
            4000,
            85,
            2.5f,
            0,
            10,
            0},

        // 测试5: 非法车速 (超出范围)
        {
            "Invalid vehicle speed (out of range)",
            false,
            116.3975f,
            39.9086f,
            1706000000ULL,
            2,
            256, // 车速超出范围 (最大255)
            4000,
            85,
            2.5f,
            0,
            10,
            0},

        // 测试6: 非法转速 (超出范围)
        {
            "Invalid engine speed (out of range)",
            false,
            116.3975f,
            39.9086f,
            1706000000ULL,
            2,
            120,
            8001, // 转速超出范围 (最大8000)
            85,
            2.5f,
            0,
            10,
            0},

        // 测试7: 非法水温 (超出范围)
        {
            "Invalid coolant temp (out of range)",
            false,
            116.3975f,
            39.9086f,
            1706000000ULL,
            2,
            120,
            4000,
            -41, // 水温超出范围 (最小-40)
            2.5f,
            0,
            10,
            0},

        // 测试8: 非法油压 (超出范围)
        {
            "Invalid oil pressure (out of range)",
            false,
            116.3975f,
            39.9086f,
            1706000000ULL,
            2,
            120,
            4000,
            85,
            501.0f, // 油压超出范围 (最大500)
            0,
            10,
            0},

        // 测试9: 非法电压偏移 (超出范围)
        {
            "Invalid voltage offset (out of range)",
            false,
            116.3975f,
            39.9086f,
            1706000000ULL,
            2,
            120,
            4000,
            85,
            2.5f,
            -501, // 电压偏移超出范围 (最小-500)
            10,
            0},

        // 测试10: 非法flag值
        {
            "Invalid flag value",
            false,
            116.3975f,
            39.9086f,
            1706000000ULL,
            2,
            120,
            4000,
            85,
            2.5f,
            0,
            10,
            2 // flag超出范围 (最大1)
        },
    };

    for (const auto &tc : test_cases)
    {
        // 1. 准备测试数据 (小端序)
        std::vector<uint8_t> test_data;

        // 使用默认值填充其他字段
        std::string date = "20240123";
        std::string vehicle_vin = "VIN12345678901234";
        std::string dtc_code = "P01010000"; // 8位BCD
        std::string fault_desc = "Test fault description";
        uint8_t sys_status_byte = 0x04; // ecu_comm_status正常, can_bus_status正常, supply_voltage异常
        uint8_t maint_suggest_raw = 2;  // 立即维修
        std::string svc_prov_code = "SVC001";
        uint32_t fault_last_occurrence_ts = 1705800000ULL;
        uint16_t fault_frequency = 5;

        // 计算fault_desc的长度(包括null终止符)
        size_t fault_desc_len = fault_desc.length() + 1;

        // 计算总大小: flag决定是否包含历史记录
        size_t total_size = 0;
        total_size = 2 + 4 + 17 + 4 + 4 + 8 + 1 + 4 + fault_desc_len + (2 + 2 + 2 + 4 + 2) + 1 + 1 + 1 + 10 + 1 + 4 + 2 + 2;

        test_data.resize(total_size, 0);
        size_t offset = 0;

        try
        {
            // 填充数据
            // 1. messageId (固定为2)
            write_with_byte_order(&test_data[offset], static_cast<uint16_t>(2), ByteOrder::Little);
            offset += 2;

            // 2. date (BCD)
            std::string date_bcd = date;
            if (date_bcd.length() != 8)
            {
                date_bcd.resize(8, '0');
            }
            for (size_t i = 0; i < 4; ++i)
            {
                std::string two_digits = date_bcd.substr(i * 2, 2);
                uint8_t high = (two_digits[0] >= '0' && two_digits[0] <= '9') ? two_digits[0] - '0' : 0;
                uint8_t low = (two_digits[1] >= '0' && two_digits[1] <= '9') ? two_digits[1] - '0' : 0;
                test_data[offset++] = (high << 4) | low;
            }

            // 3. vehicle_vin
            std::string vin_padded = vehicle_vin;
            if (vin_padded.length() > 17)
            {
                vin_padded = vin_padded.substr(0, 17);
            }
            while (vin_padded.length() < 17)
            {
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

            // 6. fault_time
            write_with_byte_order(&test_data[offset], tc.fault_time_seconds, ByteOrder::Little);
            offset += 8;

            // 7. fault_level
            test_data[offset++] = tc.fault_level_raw;

            // 8. dtc_code (BCD)
            std::string dtc_bcd = dtc_code;
            if (dtc_bcd.length() < 8)
            {
                dtc_bcd = std::string(8 - dtc_bcd.length(), '0') + dtc_bcd;
            }
            else if (dtc_bcd.length() > 8)
            {
                dtc_bcd = dtc_bcd.substr(0, 8);
            }

            for (size_t i = 0; i < 4; ++i)
            {
                std::string two_digits = dtc_bcd.substr(i * 2, 2);
                uint8_t high = (two_digits[0] >= '0' && two_digits[0] <= '9') ? two_digits[0] - '0' : 0;
                uint8_t low = (two_digits[1] >= '0' && two_digits[1] <= '9') ? two_digits[1] - '0' : 0;
                test_data[offset++] = (high << 4) | low;
            }

            // 9. fault_desc
            std::memcpy(&test_data[offset], fault_desc.data(), fault_desc.length());
            offset += fault_desc.length();
            test_data[offset++] = '\0';

            // 10. fault_occur_status
            write_with_byte_order(&test_data[offset], tc.vehicle_speed, ByteOrder::Little);
            offset += 2;

            write_with_byte_order(&test_data[offset], tc.engine_speed, ByteOrder::Little);
            offset += 2;

            write_with_byte_order(&test_data[offset], tc.coolant_temp, ByteOrder::Little);
            offset += 2;

            write_with_byte_order(&test_data[offset], tc.oil_pressure, ByteOrder::Little);
            offset += 4;

            write_with_byte_order(&test_data[offset], tc.voltage_offset, ByteOrder::Little);
            offset += 2;

            // 11. sys_status
            test_data[offset++] = sys_status_byte;

            // 12. fault_counter
            test_data[offset++] = tc.fault_counter;

            // 13. maint_suggest
            test_data[offset++] = maint_suggest_raw;

            // 14. svc_prov_code
            std::string svc_padded = svc_prov_code;
            if (svc_padded.length() > 10)
            {
                svc_padded = svc_padded.substr(0, 10);
            }
            while (svc_padded.length() < 10)
            {
                svc_padded += '\0';
            }
            std::memcpy(&test_data[offset], svc_padded.data(), 10);
            offset += 10;

            // 15. flag
            test_data[offset++] = tc.flag;

            // 16. fault_history_records
            write_with_byte_order(&test_data[offset], fault_last_occurrence_ts, ByteOrder::Little);
            offset += 4;

            write_with_byte_order(&test_data[offset], fault_frequency, ByteOrder::Little);
            offset += 2;

            // 17. reserved
            for (int i = 0; i < 2; ++i)
            {
                test_data[offset++] = 0x00;
            }

            // 验证偏移量与预期大小一致
            if (offset != total_size)
            {
                std::cerr << "    [FAIL] Size mismatch: expected "
                          << total_size << ", got " << offset << std::endl;
                return false;
            }

            // 2. 执行反序列化
            NewMessage_comprehensive_8_Result result;
            ParseResult deserialize_result = deserialize_NewMessage_comprehensive_8(
                test_data.data(), test_data.size(), result, ByteOrder::Little);

            // 3. 验证反序列化结果
            if (tc.should_succeed)
            {
                // 预期成功的情况
                if (!deserialize_result.is_success())
                {
                    std::cerr << "    [FAIL] Expected success but deserialize failed: "
                              << deserialize_result.message
                              << " (error code: " << deserialize_result.code << ")" << std::endl;
                    return false;
                }

                ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());

                // 验证关键字段
                float tolerance = 0.00001f;
                ASSERT_TRUE(fabs(result.location_data.longitude - tc.longitude) < tolerance);
                ASSERT_TRUE(fabs(result.location_data.latitude - tc.latitude) < tolerance);

                uint64_t expected_nanos;
                bool conversion_ok = protocol_timestamp::seconds_to_nanos(tc.fault_time_seconds, expected_nanos);
                ASSERT_TRUE(conversion_ok);
                ASSERT_EQ(result.fault_time, expected_nanos);

                ASSERT_EQ(result.fault_level_value, tc.fault_level_raw);
                ASSERT_EQ(result.fault_occur_status.vehicle_speed, tc.vehicle_speed);
                ASSERT_EQ(result.fault_occur_status.engine_speed, tc.engine_speed);
                ASSERT_EQ(result.fault_occur_status.coolant_temp, tc.coolant_temp);
                ASSERT_TRUE(fabs(result.fault_occur_status.oil_pressure - tc.oil_pressure) < tolerance);
                ASSERT_EQ(result.fault_occur_status.voltage_offset, tc.voltage_offset);
                ASSERT_EQ(result.fault_counter, tc.fault_counter);
                ASSERT_EQ(result.flag, tc.flag);

                // 验证范围检查
                // fault_level应该在1-4范围内
                ASSERT_TRUE(tc.fault_level_raw >= 1 && tc.fault_level_raw <= 4);
                // vehicle_speed应该在0-255范围内
                ASSERT_TRUE(tc.vehicle_speed >= 0 && tc.vehicle_speed <= 255);
                // engine_speed应该在0-8000范围内
                ASSERT_TRUE(tc.engine_speed >= 0 && tc.engine_speed <= 8000);
                // coolant_temp应该在-40-150范围内
                ASSERT_TRUE(tc.coolant_temp >= -40 && tc.coolant_temp <= 150);
                // oil_pressure应该在0-500范围内
                ASSERT_TRUE(tc.oil_pressure >= 0.0f && tc.oil_pressure <= 500.0f);
                // voltage_offset应该在-500-500范围内
                ASSERT_TRUE(tc.voltage_offset >= -500 && tc.voltage_offset <= 500);
                // flag应该在0-1范围内
                ASSERT_TRUE(tc.flag == 0 || tc.flag == 1);

                // 4. 执行序列化
                // 计算序列化所需缓冲区大小
                size_t serialized_size = 0;
                serialized_size = test_data.size();

                std::vector<uint8_t> output_buffer(serialized_size, 0);
                WriteResult serialize_result = serialize_NewMessage_comprehensive_8(
                    result, output_buffer.data(), output_buffer.size(), ByteOrder::Little);

                // 5. 验证序列化结果
                if (!serialize_result.is_success())
                {
                    std::cerr << "    [FAIL] Serialization failed: "
                              << serialize_result.message
                              << " (error code: " << serialize_result.code << ")" << std::endl;
                    return false;
                }
                ASSERT_EQ(serialize_result.bytes_written, serialized_size);
            }
            else
            {
                // 预期失败的情况
                if (deserialize_result.is_success())
                {
                    std::cerr << "    [FAIL] Expected failure but deserialize succeeded" << std::endl;
                    return false;
                }

                // 验证错误类型是RangeViolation（对于超出范围的值）
                ASSERT_EQ(deserialize_result.code, ErrorCode::RangeViolation);
                std::cout << "    [OK] Expected validation error: "
                          << deserialize_result.message << std::endl;
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << "    [ERROR] " << tc.name << " - Exception: " << e.what() << std::endl;
            return false;
        }

        std::cout << "    [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_comprehensive_8_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_comprehensive_8 的错误处理
 *
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_comprehensive_8_error_handling()
{
    test_utils::test_begin("newmessage_comprehensive_8_error_handling (Little Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_comprehensive_8_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_comprehensive_8(
            short_buffer,
            0, // 长度为0
            result_data,
            ByteOrder::Little);
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Zero length test passed" << std::endl;
    }

    // 2. 测试反序列化时数据为空的情况
    {
        NewMessage_comprehensive_8_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_comprehensive_8(
            nullptr,
            10, // 需要数据
            result_data,
            ByteOrder::Little);
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试无效的messageId
    {
        // 构造包含无效messageId的数据
        uint8_t invalid_messageid_data[10] = {0};
        // messageId 应该为2，这里设为1
        write_with_byte_order(invalid_messageid_data, static_cast<uint16_t>(1), ByteOrder::Little);

        NewMessage_comprehensive_8_Result result_data;
        ParseResult invalid_messageid_result = deserialize_NewMessage_comprehensive_8(
            invalid_messageid_data,
            2, // 只有messageId
            result_data,
            ByteOrder::Little);
        ASSERT_FALSE(invalid_messageid_result.is_success());
        ASSERT_EQ(invalid_messageid_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid messageId test passed" << std::endl;
    }

    // 4. 测试反序列化时数据不足的情况
    {
        // 只有部分字段，没有完整数据
        uint8_t insufficient_data[50] = {0};
        size_t offset = 0;

        // 填充部分有效数据
        write_with_byte_order(&insufficient_data[offset], static_cast<uint16_t>(2), ByteOrder::Little);
        offset += 2;

        // date (4字节BCD)
        std::string date_bcd = "20240123";
        for (size_t i = 0; i < 4; ++i)
        {
            std::string two_digits = date_bcd.substr(i * 2, 2);
            uint8_t high = two_digits[0] - '0';
            uint8_t low = two_digits[1] - '0';
            insufficient_data[offset++] = (high << 4) | low;
        }

        // 只有部分数据，缺少后续字段
        NewMessage_comprehensive_8_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_comprehensive_8(
            insufficient_data,
            offset, // 只有部分数据
            result_data,
            ByteOrder::Little);
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data test passed" << std::endl;
    }

    // 5. 测试无效的BCD日期
    {
        // 构造包含无效BCD日期的数据
        uint8_t invalid_bcd_data[100] = {0};
        size_t offset = 0;

        // messageId
        write_with_byte_order(&invalid_bcd_data[offset], static_cast<uint16_t>(2), ByteOrder::Little);
        offset += 2;

        // 无效BCD日期：包含非数字字符的编码
        // 0xFF 不是有效的BCD（高4位和低4位都应该是0-9）
        invalid_bcd_data[offset++] = 0xFF; // 无效BCD
        invalid_bcd_data[offset++] = 0x12;
        invalid_bcd_data[offset++] = 0x34;
        invalid_bcd_data[offset++] = 0x56;

        // 其他字段填充有效数据...

        NewMessage_comprehensive_8_Result result_data;
        ParseResult invalid_bcd_result = deserialize_NewMessage_comprehensive_8(
            invalid_bcd_data,
            offset,
            result_data,
            ByteOrder::Little);
        // BCD解析函数应验证有效性
        ASSERT_FALSE(invalid_bcd_result.is_success());
        std::cout << "  [OK] Invalid BCD date test executed" << std::endl;
    }

    // 6. 测试变长字符串没有null终止符的情况
    {
        // 构造数据，其中fault_desc没有null终止符
        uint8_t no_null_term_data[200] = {0};
        size_t offset = 0;

        // 填充前面的字段
        write_with_byte_order(&no_null_term_data[offset], static_cast<uint16_t>(2), ByteOrder::Little);
        offset += 2;

        // date
        std::string date_bcd = "20240123";
        for (size_t i = 0; i < 4; ++i)
        {
            std::string two_digits = date_bcd.substr(i * 2, 2);
            uint8_t high = two_digits[0] - '0';
            uint8_t low = two_digits[1] - '0';
            no_null_term_data[offset++] = (high << 4) | low;
        }

        // vehicle_vin
        std::string vin = "VIN12345678901234";
        std::memcpy(&no_null_term_data[offset], vin.data(), 17);
        offset += 17;

        // location
        write_with_byte_order(&no_null_term_data[offset], 116.3975f, ByteOrder::Little);
        offset += 4;
        write_with_byte_order(&no_null_term_data[offset], 39.9086f, ByteOrder::Little);
        offset += 4;

        // fault_time
        write_with_byte_order(&no_null_term_data[offset], 1706000000ULL, ByteOrder::Little);
        offset += 8;

        // fault_level
        no_null_term_data[offset++] = 2;

        // dtc_code
        std::string dtc_bcd = "P01010000";
        for (size_t i = 0; i < 4; ++i)
        {
            std::string two_digits = dtc_bcd.substr(i * 2, 2);
            uint8_t high = two_digits[0] - '0';
            uint8_t low = two_digits[1] - '0';
            no_null_term_data[offset++] = (high << 4) | low;
        }

        // fault_desc - 没有null终止符，直接填充数据直到缓冲区结束
        std::string long_desc = "This is a very long fault description that has no null terminator";
        std::memcpy(&no_null_term_data[offset], long_desc.data(), long_desc.length());
        offset += long_desc.length();
        // 故意不添加null终止符

        // 填充剩余字段使总长度足够
        // 这里我们只填充部分字段，让解析器在读取fault_desc时耗尽缓冲区

        NewMessage_comprehensive_8_Result result_data;
        ParseResult no_null_term_result = deserialize_NewMessage_comprehensive_8(
            no_null_term_data,
            offset, // 数据长度
            result_data,
            ByteOrder::Little);
        ASSERT_FALSE(no_null_term_result.is_success());
        // 应该返回ErrorCode::InvalidFormat，因为变长字符串缺少null终止符
        ASSERT_EQ(no_null_term_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] No null terminator test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_comprehensive_8_Result original_data;
        original_data.messageId = 2;
        original_data.date = "20240123";
        original_data.vehicle_vin = "VIN12345678901234";
        original_data.location_data.longitude = 116.3975f;
        original_data.location_data.latitude = 39.9086f;
        original_data.fault_time = 1706000000ULL * 1000000000ULL; // 转换为纳秒
        original_data.fault_level_value = 2;
        original_data.fault_desc = "Test fault";
        original_data.fault_occur_status.vehicle_speed = 60;
        original_data.fault_occur_status.engine_speed = 2500;
        original_data.fault_occur_status.coolant_temp = 85;
        original_data.fault_occur_status.oil_pressure = 2.5f;
        original_data.fault_occur_status.voltage_offset = 12;
        original_data.sys_status.ecu_comm_status = 0;
        original_data.sys_status.can_bus_status = 0;
        original_data.sys_status.supply_voltagesupply_voltage = 1;
        original_data.fault_counter = 3;
        original_data.maint_suggest_value = 2;
        original_data.svc_prov_code = "SVC001";
        original_data.flag = 0;

        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_comprehensive_8(
            original_data,
            small_buffer,
            0, // 缓冲区大小为0
            ByteOrder::Little);
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 8. 测试序列化时缓冲区为空的情况
    {
        NewMessage_comprehensive_8_Result original_data;
        original_data.messageId = 2;

        WriteResult null_buffer_result = serialize_NewMessage_comprehensive_8(
            original_data,
            nullptr,
            100,
            ByteOrder::Little);
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 9. 测试序列化时缓冲区不足的情况
    {
        NewMessage_comprehensive_8_Result original_data;
        original_data.messageId = 2;
        original_data.date = "20240123";
        original_data.vehicle_vin = "VIN12345678901234";
        original_data.location_data.longitude = 116.3975f;
        original_data.location_data.latitude = 39.9086f;
        original_data.fault_time = 1706000000ULL * 1000000000ULL;
        original_data.fault_level_value = 2;
        original_data.dtc_code = "P01010000";
        original_data.fault_desc = "Test fault description";
        original_data.fault_occur_status.vehicle_speed = 60;
        original_data.fault_occur_status.engine_speed = 2500;
        original_data.fault_occur_status.coolant_temp = 85;
        original_data.fault_occur_status.oil_pressure = 2.5f;
        original_data.fault_occur_status.voltage_offset = 12;
        original_data.sys_status.ecu_comm_status = 0;
        original_data.sys_status.can_bus_status = 0;
        original_data.sys_status.supply_voltagesupply_voltage = 1;
        original_data.fault_counter = 3;
        original_data.maint_suggest_value = 2;
        original_data.svc_prov_code = "SVC001";
        original_data.flag = 0;

        // 需要缓冲区大小
        // 计算大致大小
        size_t needed_size = 2 + 4 + 17 + 4 + 4 + 8 + 1 + 4 + (original_data.fault_desc.length() + 1) +
                             (2 + 2 + 2 + 4 + 2) + 1 + 1 + 1 + 10 + 1 + 4 + 2 + 2; // 总是包含历史记录结构体
        // 只分配20字节
        uint8_t tiny_buffer[20];
        WriteResult tiny_buffer_result = serialize_NewMessage_comprehensive_8(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Little);
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 10. 测试序列化时无效的BCD数据
    {
        NewMessage_comprehensive_8_Result original_data;
        original_data.messageId = 2;
        original_data.date = "2024AB23"; // 包含非数字字符，无效BCD
        original_data.dtc_code = "P01010000";

        uint8_t buffer[100];
        WriteResult invalid_bcd_result = serialize_NewMessage_comprehensive_8(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Little);
        ASSERT_FALSE(invalid_bcd_result.is_success());
        ASSERT_EQ(invalid_bcd_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid BCD during serialization test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_comprehensive_8_error_handling");
    return true;
}

/**
 * @brief 主测试函数
 */
// int main()
// {
//     std::cout << "Starting NewMessage_comprehensive_8 parser tests (Little Endian)...\n"
//               << std::endl;

//     bool all_passed = true;

//     // 运行所有测试
//     all_passed &= test_newmessage_comprehensive_8_normal_values();
//     std::cout << std::endl;

//     all_passed &= test_newmessage_comprehensive_8_boundary_values();
//     std::cout << std::endl;

//     all_passed &= test_newmessage_comprehensive_8_error_handling();
//     std::cout << std::endl;

//     if (all_passed)
//     {
//         std::cout << "\n========================================\n";
//         std::cout << "ALL TESTS PASSED!\n";
//         std::cout << "========================================\n";
//         return 0;
//     }
//     else
//     {
//         std::cout << "\n========================================\n";
//         std::cout << "SOME TESTS FAILED!\n";
//         std::cout << "========================================\n";
//         return 1;
//     }
// }