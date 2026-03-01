// test_newmessage_comprehensive_11_codec.cpp
// 大端序下，针对充电启停控制指令和执行结果应答协议的测试
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iomanip>
#include "newmessage_comprehensive_11_codec.h"
#include "protocol_timestamp.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_comprehensive_11 的基本功能 - 序列化和反序列化
 *
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 * 测试command1字段为1和2时的不同情况，以及flag字段为0和1时的不同情况
 */
bool test_newmessage_comprehensive_11_normal_values()
{
    test_utils::test_begin("newmessage_comprehensive_11_normal_values (Big Endian)");

    // 1. 测试多种情况：command1=1/2, flag=0/1
    struct TestCase
    {
        const char *name;
        uint8_t command1_cmd; // 命令字：1-充电启停控制指令，2-执行结果应答
        uint8_t flag;         // 是否预约：0-没有、1-有

        // struct1 字段 (command1=1时)
        uint8_t encoding_type_raw;          // 编码类型：0-UTF8、1-BCD、2-ASCLL
        uint64_t command_timestamp_seconds; // 指令下发时间戳(秒)
        std::string pile_id;                // 充电桩编号(BCD，4位数字)
        std::string transaction_id;         // 支付流水号(BCD，4位数字)
        // command_type 位字段
        uint8_t command_type_byte;  // 整个命令类型字节
        std::string sequence_id;    // 指令序列号(BCD，8位数字)
        uint16_t ip_address;        // 桩端通信地址
        uint16_t validity_duration; // 控制有效时长(秒)
        float power_limit;          // 充电功率上限

        // struct2 字段 (command1=2时)
        uint8_t encode_type_raw;             // 编码类型：0-UTF8、1-BCD、2-ASCLL
        uint64_t response_timestamp_seconds; // 应答时间戳(秒)
        std::string charger_id;              // 充电桩编号(BCD，4位数字)
        std::string pay_id;                  // 支付流水号(BCD，4位数字)
        // command_status 位字段
        uint8_t command_status_byte;      // 整个命令状态字节
        uint8_t execution_result_raw;     // 执行结果编码：0-执行成功、1-指令冲突、2-状态不匹配
        std::string failure_reason;       // 失败原因描述(变长字符串)
        uint32_t charger_address;         // 桩端通信地址
        uint32_t validity_time_remaining; // 控制有效时长剩余(秒)

        // struct3 字段 (flag=1时)
        std::string reservation_id;       // 预约流水号(BCD，8位数字)
        uint64_t start_timestamp_seconds; // 预约开始时间(秒)
        uint64_t end_timestamp_seconds;   // 预约结束时间(秒)
        std::string deceive_id;           // 预约设备id(BCD，4位数字)
    };

    TestCase test_cases[] = {
        // 测试1: command1=1 (充电启停控制指令), flag=0 (无预约)
        {
            "Command1=1 (Charge control), Flag=0 (No reservation)",
            1, // command1=1
            0, // flag=0

            // struct1 字段
            0,             // encoding_type: 0-UTF8
            1706000000ULL, // command_timestamp (2024-01-23 12:26:40)
            "0123",        // pile_id
            "4567",        // transaction_id
            // command_type: charge_start=1, charge_pause=0, charge_stop=0
            // 二进制: 00000001 = 0x01
            0x01,       // command_type_byte
            "20240123", // sequence_id
            0xC0A8,     // ip_address (192.168)
            60,         // validity_duration (60秒)
            7.5f,       // power_limit (7.5 kW)

            // struct2 字段 (不使用)
            0, 0, "", "", 0, 0, "", 0, 0,

            // struct3 字段 (不使用)
            "", 0, 0, ""},

        // 测试2: command1=1 (充电启停控制指令), flag=1 (有预约)
        {
            "Command1=1 (Charge control), Flag=1 (With reservation)",
            1, // command1=1
            1, // flag=1

            // struct1 字段
            1,             // encoding_type: 1-BCD
            1706001000ULL, // command_timestamp (2024-01-23 12:30:00)
            "8888",        // pile_id
            "9999",        // transaction_id
            // command_type: charge_start=0, charge_pause=1, charge_stop=1
            // 二进制: 00000110 = 0x06
            0x06,       // command_type_byte
            "20241231", // sequence_id
            0x0A0A,     // ip_address (10.10)
            120,        // validity_duration (120秒)
            22.0f,      // power_limit (22.0 kW)

            // struct2 字段 (不使用)
            0, 0, "", "", 0, 0, "", 0, 0,

            // struct3 字段
            "24080001",    // reservation_id (24年08月+流水)
            1706100000ULL, // start_timestamp
            1706103600ULL, // end_timestamp (1小时后)
            "3333"         // deceive_id
        },

        // 测试3: command1=2 (执行结果应答), flag=0 (无预约)
        {
            "Command1=2 (Response), Flag=0 (No reservation)",
            2, // command1=2
            0, // flag=0

            // struct1 字段 (不使用)
            0, 0, "", "", 0, "", 0, 0, 0.0f,

            // struct2 字段
            2,             // encode_type: 2-ASCLL
            1706000500ULL, // response_timestamp
            "1111",        // charger_id
            "2222",        // pay_id
            // command_status: command_received=1, command_executing=0, charger_type_match=1
            // 二进制: 00000101 = 0x05
            0x05,       // command_status_byte
            0,          // execution_result: 0-执行成功
            "Success",  // failure_reason
            0xC0A80101, // charger_address (192.168.1.1)
            45,         // validity_time_remaining (45秒)

            // struct3 字段 (不使用)
            "", 0, 0, ""},

        // 测试4: command1=2 (执行结果应答), flag=1 (有预约)
        {
            "Command1=2 (Response), Flag=1 (With reservation)",
            2, // command1=2
            1, // flag=1

            // struct1 字段 (不使用)
            0, 0, "", "", 0, "", 0, 0, 0.0f,

            // struct2 字段
            0,             // encode_type: 0-UTF8
            1706002000ULL, // response_timestamp
            "5555",        // charger_id
            "6666",        // pay_id
            // command_status: command_received=1, command_executing=1, charger_type_match=0
            // 二进制: 00000011 = 0x03
            0x03,                                    // command_status_byte
            2,                                       // execution_result: 2-状态不匹配
            "State Mismatch: Vehicle not connected", // failure_reason (较长描述)
            0x0A0A0A0A,                              // charger_address (10.10.10.10)
            0,                                       // validity_time_remaining (0秒)

            // struct3 字段
            "24120001",    // reservation_id (24年12月+流水)
            1706200000ULL, // start_timestamp
            1706207200ULL, // end_timestamp (2小时后)
            "7777"         // deceive_id
        }};

    for (const auto &tc : test_cases)
    {
        // 1. 准备测试数据 (大端序)
        std::vector<uint8_t> test_data;

        // 先计算变长字符串的长度(包括null终止符)
        size_t failure_reason_len = 0;
        if (tc.command1_cmd == 2)
        {
            failure_reason_len = tc.failure_reason.length() + 1;
        }

        // 计算总大小
        size_t total_size = 0;
        total_size += 2; // messageId
        total_size += 1; // command1

        if (tc.command1_cmd == 1)
        {
            // struct1 大小
            total_size += 1; // encoding_type
            total_size += 8; // command_timestamp
            total_size += 2; // pile_id (BCD, 2字节)
            total_size += 2; // transaction_id (BCD, 2字节)
            total_size += 1; // command_type
            total_size += 4; // sequence_id (BCD, 4字节)
            total_size += 2; // ip_address
            total_size += 2; // validity_duration
            total_size += 4; // power_limit
        }
        else if (tc.command1_cmd == 2)
        {
            // struct2 大小
            total_size += 1;                  // encode_type
            total_size += 8;                  // response_timestamp
            total_size += 2;                  // charger_id (BCD, 2字节)
            total_size += 2;                  // pay_id (BCD, 2字节)
            total_size += 1;                  // command_status
            total_size += 1;                  // execution_result
            total_size += failure_reason_len; // failure_reason (变长)
            total_size += 4;                  // charger_address
            total_size += 4;                  // validity_time_remaining
        }

        total_size += 1; // flag

        // struct3 大小
        total_size += 4; // reservation_id (BCD, 4字节)
        total_size += 8; // start_timestamp
        total_size += 8; // end_timestamp
        total_size += 2; // deceive_id (BCD, 2字节)

        total_size += 2; // reserved

        test_data.resize(total_size, 0);
        size_t offset = 0;

        // 1. messageId (2字节，固定为2)
        write_with_byte_order(&test_data[offset], static_cast<uint16_t>(2), ByteOrder::Big);
        offset += 2;

        // 2. command1 (1字节)
        test_data[offset++] = tc.command1_cmd;

        // 3. 根据command1解析对应的数据结构
        if (tc.command1_cmd == 1)
        {
            // struct1 字段
            // 3.1 encoding_type (1字节)
            test_data[offset++] = tc.encoding_type_raw;

            // 3.2 command_timestamp (8字节)
            write_with_byte_order(&test_data[offset], tc.command_timestamp_seconds, ByteOrder::Big);
            offset += 8;

            // 3.3 pile_id (2字节BCD码)
            std::string pile_id_bcd = tc.pile_id;
            if (pile_id_bcd.length() < 4)
            {
                pile_id_bcd = std::string(4 - pile_id_bcd.length(), '0') + pile_id_bcd;
            }
            for (size_t i = 0; i < 2; ++i)
            {
                std::string two_digits = pile_id_bcd.substr(i * 2, 2);
                uint8_t high = (two_digits[0] >= '0' && two_digits[0] <= '9') ? two_digits[0] - '0' : 0;
                uint8_t low = (two_digits[1] >= '0' && two_digits[1] <= '9') ? two_digits[1] - '0' : 0;
                test_data[offset++] = (high << 4) | low;
            }

            // 3.4 transaction_id (2字节BCD码)
            std::string transaction_id_bcd = tc.transaction_id;
            if (transaction_id_bcd.length() < 4)
            {
                transaction_id_bcd = std::string(4 - transaction_id_bcd.length(), '0') + transaction_id_bcd;
            }
            for (size_t i = 0; i < 2; ++i)
            {
                std::string two_digits = transaction_id_bcd.substr(i * 2, 2);
                uint8_t high = (two_digits[0] >= '0' && two_digits[0] <= '9') ? two_digits[0] - '0' : 0;
                uint8_t low = (two_digits[1] >= '0' && two_digits[1] <= '9') ? two_digits[1] - '0' : 0;
                test_data[offset++] = (high << 4) | low;
            }

            // 3.5 command_type (1字节)
            test_data[offset++] = tc.command_type_byte;

            // 3.6 sequence_id (4字节BCD码)
            std::string sequence_id_bcd = tc.sequence_id;
            if (sequence_id_bcd.length() < 8)
            {
                sequence_id_bcd = std::string(8 - sequence_id_bcd.length(), '0') + sequence_id_bcd;
            }
            for (size_t i = 0; i < 4; ++i)
            {
                std::string two_digits = sequence_id_bcd.substr(i * 2, 2);
                uint8_t high = (two_digits[0] >= '0' && two_digits[0] <= '9') ? two_digits[0] - '0' : 0;
                uint8_t low = (two_digits[1] >= '0' && two_digits[1] <= '9') ? two_digits[1] - '0' : 0;
                test_data[offset++] = (high << 4) | low;
            }

            // 3.7 ip_address (2字节)
            write_with_byte_order(&test_data[offset], tc.ip_address, ByteOrder::Big);
            offset += 2;

            // 3.8 validity_duration (2字节)
            write_with_byte_order(&test_data[offset], tc.validity_duration, ByteOrder::Big);
            offset += 2;

            // 3.9 power_limit (4字节浮点数)
            write_with_byte_order(&test_data[offset], tc.power_limit, ByteOrder::Big);
            offset += 4;
        }
        else if (tc.command1_cmd == 2)
        {
            // struct2 字段
            // 3.1 encode_type (1字节)
            test_data[offset++] = tc.encode_type_raw;

            // 3.2 response_timestamp (8字节)
            write_with_byte_order(&test_data[offset], tc.response_timestamp_seconds, ByteOrder::Big);
            offset += 8;

            // 3.3 charger_id (2字节BCD码)
            std::string charger_id_bcd = tc.charger_id;
            if (charger_id_bcd.length() < 4)
            {
                charger_id_bcd = std::string(4 - charger_id_bcd.length(), '0') + charger_id_bcd;
            }
            for (size_t i = 0; i < 2; ++i)
            {
                std::string two_digits = charger_id_bcd.substr(i * 2, 2);
                uint8_t high = (two_digits[0] >= '0' && two_digits[0] <= '9') ? two_digits[0] - '0' : 0;
                uint8_t low = (two_digits[1] >= '0' && two_digits[1] <= '9') ? two_digits[1] - '0' : 0;
                test_data[offset++] = (high << 4) | low;
            }

            // 3.4 pay_id (2字节BCD码)
            std::string pay_id_bcd = tc.pay_id;
            if (pay_id_bcd.length() < 4)
            {
                pay_id_bcd = std::string(4 - pay_id_bcd.length(), '0') + pay_id_bcd;
            }
            for (size_t i = 0; i < 2; ++i)
            {
                std::string two_digits = pay_id_bcd.substr(i * 2, 2);
                uint8_t high = (two_digits[0] >= '0' && two_digits[0] <= '9') ? two_digits[0] - '0' : 0;
                uint8_t low = (two_digits[1] >= '0' && two_digits[1] <= '9') ? two_digits[1] - '0' : 0;
                test_data[offset++] = (high << 4) | low;
            }

            // 3.5 command_status (1字节)
            test_data[offset++] = tc.command_status_byte;

            // 3.6 execution_result (1字节)
            test_data[offset++] = tc.execution_result_raw;

            // 3.7 failure_reason (变长字符串，以null结尾)
            std::memcpy(&test_data[offset], tc.failure_reason.data(), tc.failure_reason.length());
            offset += tc.failure_reason.length();
            test_data[offset++] = '\0'; // null终止符

            // 3.8 charger_address (4字节)
            write_with_byte_order(&test_data[offset], tc.charger_address, ByteOrder::Big);
            offset += 4;

            // 3.9 validity_time_remaining (4字节)
            write_with_byte_order(&test_data[offset], tc.validity_time_remaining, ByteOrder::Big);
            offset += 4;
        }

        // 4. flag (1字节)
        test_data[offset++] = tc.flag;

        // 5. struct3
        // 5.1 reservation_id (4字节BCD码)
        std::string reservation_id_bcd = tc.reservation_id;
        if (reservation_id_bcd.length() < 8)
        {
            reservation_id_bcd = std::string(8 - reservation_id_bcd.length(), '0') + reservation_id_bcd;
        }
        for (size_t i = 0; i < 4; ++i)
        {
            std::string two_digits = reservation_id_bcd.substr(i * 2, 2);
            uint8_t high = (two_digits[0] >= '0' && two_digits[0] <= '9') ? two_digits[0] - '0' : 0;
            uint8_t low = (two_digits[1] >= '0' && two_digits[1] <= '9') ? two_digits[1] - '0' : 0;
            test_data[offset++] = (high << 4) | low;
        }

        // 5.2 start_timestamp (8字节)
        write_with_byte_order(&test_data[offset], tc.start_timestamp_seconds, ByteOrder::Big);
        offset += 8;

        // 5.3 end_timestamp (8字节)
        write_with_byte_order(&test_data[offset], tc.end_timestamp_seconds, ByteOrder::Big);
        offset += 8;

        // 5.4 deceive_id (2字节BCD码)
        std::string deceive_id_bcd = tc.deceive_id;
        if (deceive_id_bcd.length() < 4)
        {
            deceive_id_bcd = std::string(4 - deceive_id_bcd.length(), '0') + deceive_id_bcd;
        }
        for (size_t i = 0; i < 2; ++i)
        {
            std::string two_digits = deceive_id_bcd.substr(i * 2, 2);
            uint8_t high = (two_digits[0] >= '0' && two_digits[0] <= '9') ? two_digits[0] - '0' : 0;
            uint8_t low = (two_digits[1] >= '0' && two_digits[1] <= '9') ? two_digits[1] - '0' : 0;
            test_data[offset++] = (high << 4) | low;
        }

        // 6. reserved (2字节填充)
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
        NewMessage_comprehensive_11_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_comprehensive_11(
            test_data.data(), test_data.size(), result, ByteOrder::Big);

        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());

        // 验证messageId
        ASSERT_EQ(result.messageId, 2); // 固定为2

        // 验证command1
        ASSERT_EQ(result.command1_command, tc.command1_cmd);

        // 根据command1验证对应的结构体
        if (tc.command1_cmd == 1)
        {
            // 验证struct1
            ASSERT_EQ(result.struct1.encoding_type_value, tc.encoding_type_raw);
            // 验证含义字符串
            if (tc.encoding_type_raw == 0)
            {
                ASSERT_EQ(result.struct1.encoding_type_meaning, "UTF8");
            }
            else if (tc.encoding_type_raw == 1)
            {
                ASSERT_EQ(result.struct1.encoding_type_meaning, "BCD");
            }
            else if (tc.encoding_type_raw == 2)
            {
                ASSERT_EQ(result.struct1.encoding_type_meaning, "ASCLL");
            }
            else
            {
                ASSERT_EQ(result.struct1.encoding_type_meaning, "Unknown");
            }

            // 验证时间戳
            uint64_t expected_nanos;
            bool conversion_ok = protocol_timestamp::seconds_to_nanos(tc.command_timestamp_seconds, expected_nanos);
            ASSERT_TRUE(conversion_ok);
            ASSERT_EQ(result.struct1.command_timestamp, expected_nanos);

            // 验证BCD字段
            std::string pile_id_bcd = tc.pile_id;
            if (pile_id_bcd.length() < 4)
            {
                pile_id_bcd = std::string(4 - pile_id_bcd.length(), '0') + pile_id_bcd;
            }
            ASSERT_EQ(result.struct1.pile_id, pile_id_bcd);

            std::string transaction_id_bcd = tc.transaction_id;
            if (transaction_id_bcd.length() < 4)
            {
                transaction_id_bcd = std::string(4 - transaction_id_bcd.length(), '0') + transaction_id_bcd;
            }
            ASSERT_EQ(result.struct1.transaction_id, transaction_id_bcd);

            // 验证command_type位字段
            uint8_t charge_start_bits = (tc.command_type_byte >> 0) & 0x01;
            uint8_t charge_pause_bits = (tc.command_type_byte >> 1) & 0x01;
            uint8_t charge_stop_bits = (tc.command_type_byte >> 2) & 0x01;

            ASSERT_EQ(result.struct1.command_type.charge_start, charge_start_bits);
            if (charge_start_bits == 0)
            {
                ASSERT_EQ(result.struct1.command_type.charge_start_meaning, "不执行");
            }
            else
            {
                ASSERT_EQ(result.struct1.command_type.charge_start_meaning, "执行");
            }

            ASSERT_EQ(result.struct1.command_type.charge_pause, charge_pause_bits);
            if (charge_pause_bits == 0)
            {
                ASSERT_EQ(result.struct1.command_type.charge_pause_meaning, "不执行");
            }
            else
            {
                ASSERT_EQ(result.struct1.command_type.charge_pause_meaning, "执行");
            }

            ASSERT_EQ(result.struct1.command_type.charge_stop, charge_stop_bits);
            if (charge_stop_bits == 0)
            {
                ASSERT_EQ(result.struct1.command_type.charge_stop_meaning, "不执行");
            }
            else
            {
                ASSERT_EQ(result.struct1.command_type.charge_stop_meaning, "执行");
            }

            // 验证sequence_id
            std::string sequence_id_bcd = tc.sequence_id;
            if (sequence_id_bcd.length() < 8)
            {
                sequence_id_bcd = std::string(8 - sequence_id_bcd.length(), '0') + sequence_id_bcd;
            }
            ASSERT_EQ(result.struct1.sequence_id, sequence_id_bcd);

            // 验证其他字段
            ASSERT_EQ(result.struct1.ip_address, tc.ip_address);
            ASSERT_EQ(result.struct1.validity_duration, tc.validity_duration);

            float tolerance = 0.00001f;
            ASSERT_TRUE(fabs(result.struct1.power_limit - tc.power_limit) < tolerance);
        }
        else if (tc.command1_cmd == 2)
        {
            // 验证struct2
            ASSERT_EQ(result.struct2.encode_type_value, tc.encode_type_raw);
            // 验证含义字符串
            if (tc.encode_type_raw == 0)
            {
                ASSERT_EQ(result.struct2.encode_type_meaning, "UTF8");
            }
            else if (tc.encode_type_raw == 1)
            {
                ASSERT_EQ(result.struct2.encode_type_meaning, "BCD");
            }
            else if (tc.encode_type_raw == 2)
            {
                ASSERT_EQ(result.struct2.encode_type_meaning, "ASCLL");
            }
            else
            {
                ASSERT_EQ(result.struct2.encode_type_meaning, "Unknown");
            }

            // 验证时间戳
            uint64_t expected_nanos;
            bool conversion_ok = protocol_timestamp::seconds_to_nanos(tc.response_timestamp_seconds, expected_nanos);
            ASSERT_TRUE(conversion_ok);
            ASSERT_EQ(result.struct2.response_timestamp, expected_nanos);

            // 验证BCD字段
            std::string charger_id_bcd = tc.charger_id;
            if (charger_id_bcd.length() < 4)
            {
                charger_id_bcd = std::string(4 - charger_id_bcd.length(), '0') + charger_id_bcd;
            }
            ASSERT_EQ(result.struct2.charger_id, charger_id_bcd);

            std::string pay_id_bcd = tc.pay_id;
            if (pay_id_bcd.length() < 4)
            {
                pay_id_bcd = std::string(4 - pay_id_bcd.length(), '0') + pay_id_bcd;
            }
            ASSERT_EQ(result.struct2.pay_id, pay_id_bcd);

            // 验证command_status位字段
            uint8_t command_received_bits = (tc.command_status_byte >> 0) & 0x01;
            uint8_t command_executing_bits = (tc.command_status_byte >> 1) & 0x01;
            uint8_t charger_type_match_bits = (tc.command_status_byte >> 2) & 0x01;

            ASSERT_EQ(result.struct2.command_status.command_received, command_received_bits);
            if (command_received_bits == 0)
            {
                ASSERT_EQ(result.struct2.command_status.command_received_meaning, "否");
            }
            else
            {
                ASSERT_EQ(result.struct2.command_status.command_received_meaning, "是");
            }

            ASSERT_EQ(result.struct2.command_status.command_executing, command_executing_bits);
            if (command_executing_bits == 0)
            {
                ASSERT_EQ(result.struct2.command_status.command_executing_meaning, "否");
            }
            else
            {
                ASSERT_EQ(result.struct2.command_status.command_executing_meaning, "是");
            }

            ASSERT_EQ(result.struct2.command_status.charger_type_match, charger_type_match_bits);
            if (charger_type_match_bits == 0)
            {
                ASSERT_EQ(result.struct2.command_status.charger_type_match_meaning, "否");
            }
            else
            {
                ASSERT_EQ(result.struct2.command_status.charger_type_match_meaning, "是");
            }

            // 验证execution_result
            ASSERT_EQ(result.struct2.execution_result_value, tc.execution_result_raw);
            if (tc.execution_result_raw == 0)
            {
                ASSERT_EQ(result.struct2.execution_result_meaning, "执行成功");
            }
            else if (tc.execution_result_raw == 1)
            {
                ASSERT_EQ(result.struct2.execution_result_meaning, "指令冲突");
            }
            else if (tc.execution_result_raw == 2)
            {
                ASSERT_EQ(result.struct2.execution_result_meaning, "桩端忙");
            }
            else
            {
                ASSERT_EQ(result.struct2.execution_result_meaning, "Unknown");
            }

            // 验证failure_reason
            ASSERT_EQ(result.struct2.failure_reason, tc.failure_reason);

            // 验证其他字段
            ASSERT_EQ(result.struct2.charger_address, tc.charger_address);
            ASSERT_EQ(result.struct2.validity_time_remaining, tc.validity_time_remaining);
        }

        // 验证flag
        ASSERT_EQ(result.flag, tc.flag);

        // 验证struct3
        // 验证reservation_id
        reservation_id_bcd = tc.reservation_id;
        if (reservation_id_bcd.length() < 8)
        {
            reservation_id_bcd = std::string(8 - reservation_id_bcd.length(), '0') + reservation_id_bcd;
        }
        ASSERT_EQ(result.struct3.reservation_id, reservation_id_bcd);

        // 验证时间戳
        uint64_t expected_start_nanos;
        bool start_conversion_ok = protocol_timestamp::seconds_to_nanos(tc.start_timestamp_seconds, expected_start_nanos);
        ASSERT_TRUE(start_conversion_ok);
        ASSERT_EQ(result.struct3.start_timestamp, expected_start_nanos);

        uint64_t expected_end_nanos;
        bool end_conversion_ok = protocol_timestamp::seconds_to_nanos(tc.end_timestamp_seconds, expected_end_nanos);
        ASSERT_TRUE(end_conversion_ok);
        ASSERT_EQ(result.struct3.end_timestamp, expected_end_nanos);

        // 验证deceive_id
        deceive_id_bcd = tc.deceive_id;
        if (deceive_id_bcd.length() < 4)
        {
            deceive_id_bcd = std::string(4 - deceive_id_bcd.length(), '0') + deceive_id_bcd;
        }
        ASSERT_EQ(result.struct3.deceive_id, deceive_id_bcd);

        // 4. 执行序列化
        // 注意：不管flag是什么，序列化都会解析struct3，所以需要分配足够的空间
        // 计算最大可能的大小
        size_t max_possible_size = test_data.size();
        if (tc.flag == 0)
        {
            // 如果flag=0，序列化会写入struct3，所以需要加上struct3的大小
            // struct3大小: 4+8+8+2 = 22字节
            max_possible_size += 22;
        }

        std::vector<uint8_t> output_buffer(max_possible_size, 0);
        WriteResult serialize_result = serialize_NewMessage_comprehensive_11(
            result, output_buffer.data(), output_buffer.size(), ByteOrder::Big);

        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());

        ASSERT_EQ(serialize_result.bytes_written, test_data.size());

        // 6. 验证序列化后的数据与原始数据一致（对于flag=1的情况）
        // 对于flag=0的情况，由于序列化会写入struct3，我们无法直接比较
        if (tc.flag == 1)
        {
            // 比较messageId
            ASSERT_MEM_EQ(output_buffer.data(), test_data.data(), 2);
            size_t cmp_offset = 2;

            // 比较command1
            ASSERT_EQ(output_buffer[cmp_offset], test_data[cmp_offset]);
            cmp_offset += 1;

            // 根据command1比较对应的数据结构
            if (tc.command1_cmd == 1)
            {
                // struct1字段比较
                // encoding_type
                ASSERT_EQ(output_buffer[cmp_offset], test_data[cmp_offset]);
                cmp_offset += 1;

                // command_timestamp
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 8);
                cmp_offset += 8;

                // pile_id (BCD)
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 2);
                cmp_offset += 2;

                // transaction_id (BCD)
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 2);
                cmp_offset += 2;

                // command_type
                ASSERT_EQ(output_buffer[cmp_offset], test_data[cmp_offset]);
                cmp_offset += 1;

                // sequence_id (BCD)
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 4);
                cmp_offset += 4;

                // ip_address
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 2);
                cmp_offset += 2;

                // validity_duration
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 2);
                cmp_offset += 2;

                // power_limit
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 4);
                cmp_offset += 4;
            }
            else if (tc.command1_cmd == 2)
            {
                // struct2字段比较
                // encode_type
                ASSERT_EQ(output_buffer[cmp_offset], test_data[cmp_offset]);
                cmp_offset += 1;

                // response_timestamp
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 8);
                cmp_offset += 8;

                // charger_id (BCD)
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 2);
                cmp_offset += 2;

                // pay_id (BCD)
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 2);
                cmp_offset += 2;

                // command_status
                ASSERT_EQ(output_buffer[cmp_offset], test_data[cmp_offset]);
                cmp_offset += 1;

                // execution_result
                ASSERT_EQ(output_buffer[cmp_offset], test_data[cmp_offset]);
                cmp_offset += 1;

                // failure_reason (变长字符串)
                // 找到原始failure_reason的结束位置
                size_t orig_failure_reason_len = 0;
                while (cmp_offset + orig_failure_reason_len < test_data.size() &&
                       test_data[cmp_offset + orig_failure_reason_len] != 0)
                {
                    orig_failure_reason_len++;
                }
                orig_failure_reason_len++; // 包括null终止符

                // 比较字符串内容
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, orig_failure_reason_len);
                cmp_offset += orig_failure_reason_len;

                // charger_address
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 4);
                cmp_offset += 4;

                // validity_time_remaining
                ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 4);
                cmp_offset += 4;
            }

            // 比较flag
            ASSERT_EQ(output_buffer[cmp_offset], test_data[cmp_offset]);
            cmp_offset += 1;

            // 比较struct3
            // reservation_id (BCD)
            ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 4);
            cmp_offset += 4;

            // start_timestamp
            ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 8);
            cmp_offset += 8;

            // end_timestamp
            ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 8);
            cmp_offset += 8;

            // deceive_id (BCD)
            ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 2);
            cmp_offset += 2;

            // 比较reserved
            ASSERT_MEM_EQ(output_buffer.data() + cmp_offset, test_data.data() + cmp_offset, 2);
        }

        std::cout << "  [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_comprehensive_11_normal_values");
    return true;
}

/**
 * @brief 测试 NewMessage_comprehensive_11 在边界值情况下的序列化和反序列化
 *
 * 验证在边界值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_comprehensive_11_boundary_values()
{
    test_utils::test_begin("newmessage_comprehensive_11_boundary_values (Big Endian)");

    // 测试边界值组合
    struct BoundaryTestCase
    {
        const char *name;
        bool should_succeed;  // 预期反序列化是否成功
        uint8_t command1_cmd; // 命令字
        uint8_t flag;         // flag

        // 关键字段边界值
        uint8_t encoding_type_raw;          // struct1编码类型
        uint64_t command_timestamp_seconds; // struct1时间戳
        uint16_t ip_address;                // struct1 IP地址
        uint16_t validity_duration;         // struct1有效时长
        float power_limit;                  // struct1功率上限

        uint8_t encode_type_raw;             // struct2编码类型
        uint64_t response_timestamp_seconds; // struct2时间戳
        uint8_t execution_result_raw;        // struct2执行结果
        uint32_t charger_address;            // struct2充电地址
        uint32_t validity_time_remaining;    // struct2剩余时间

        uint64_t start_timestamp_seconds; // struct3开始时间
        uint64_t end_timestamp_seconds;   // struct3结束时间
    };

    BoundaryTestCase test_cases[] = {
        // 测试1: 最小值 (合法)
        {
            "Minimum values (valid)",
            true,
            1, // command1=1
            0, // flag=0

            // struct1 字段
            0,    // encoding_type最小值
            0ULL, // 时间戳最小值
            0,    // IP地址最小值
            0,    // 有效时长最小值
            0.0f, // 功率最小值

            // struct2 字段 (不使用)
            0, 0ULL, 0, 0, 0,

            // struct3 字段 (不使用)
            0ULL, 0ULL},

        // 测试2: 最大值 (合法)
        {
            "Maximum values (valid)",
            true,
            2, // command1=2
            1, // flag=1

            // struct1 字段 (不使用)
            0, 0ULL, 0, 0, 0.0f,

            // struct2 字段
            2,              // encode_type最大值
            18446744073ULL, // 时间戳最大值
            2,              // execution_result最大值
            0xFFFFFFFF,     // 地址最大值
            0xFFFFFFFF,     // 剩余时间最大值

            // struct3 字段
            18446744073ULL, // 开始时间最大值
            18446744073ULL  // 结束时间最大值
        },

        // 测试3: 非法command1值
        {
            "Invalid command1 value",
            false,
            3, // command1无效值（只能是1或2）
            0,

            // struct1 字段
            0, 0ULL, 0, 0, 0.0f,

            // struct2 字段
            0, 0ULL, 0, 0, 0,

            // struct3 字段
            0ULL, 0ULL},

        // 测试4: 非法flag值
        {
            "Invalid flag value",
            false,
            1, // command1=1
            2, // flag无效值（只能是0或1）

            // struct1 字段
            0, 0ULL, 0, 0, 0.0f,

            // struct2 字段
            0, 0ULL, 0, 0, 0,

            // struct3 字段
            0ULL, 0ULL},

        // 测试5: 非法encoding_type值 (struct1)
        {
            "Invalid encoding_type value (struct1)",
            true, // 解析应该成功，但含义会是"Unknown"
            1,    // command1=1
            0,    // flag=0

            3, // encoding_type无效值（只能是0,1,2）
            1000000000ULL,
            0xC0A8,
            60,
            7.5f,

            // struct2 字段
            0, 0ULL, 0, 0, 0,

            // struct3 字段
            0ULL, 0ULL},

        // 测试6: 时间戳溢出
        {
            "Timestamp overflow",
            false,
            1,
            0,

            // struct1 字段
            0,
            20000000000ULL, // 会导致seconds_to_nanos溢出的值
            0xC0A8,
            60,
            7.5f,

            // struct2 字段
            0, 0ULL, 0, 0, 0,

            // struct3 字段
            0ULL, 0ULL}};

    for (const auto &tc : test_cases)
    {
        // 1. 准备测试数据 (大端序)
        std::vector<uint8_t> test_data;

        // 使用默认值填充其他字段
        std::string pile_id = "0000";
        std::string transaction_id = "0000";
        uint8_t command_type_byte = 0x00; // 所有位为0
        std::string sequence_id = "00000000";

        std::string charger_id = "0000";
        std::string pay_id = "0000";
        uint8_t command_status_byte = 0x00; // 所有位为0
        std::string failure_reason = "Test failure reason";

        std::string reservation_id = "00000000";
        std::string deceive_id = "0000";

        // 计算变长字符串的长度
        size_t failure_reason_len = failure_reason.length() + 1;

        // 计算总大小
        size_t total_size = 0;
        total_size += 2; // messageId
        total_size += 1; // command1

        if (tc.command1_cmd == 1 || tc.command1_cmd == 2)
        {
            if (tc.command1_cmd == 1)
            {
                total_size += 1 + 8 + 2 + 2 + 1 + 4 + 2 + 2 + 4; // struct1
            }
            else if (tc.command1_cmd == 2)
            {
                total_size += 1 + 8 + 2 + 2 + 1 + 1 + failure_reason_len + 4 + 4; // struct2
            }
        }

        total_size += 1;             // flag
        total_size += 4 + 8 + 8 + 2; // struct3

        total_size += 2; // reserved

        test_data.resize(total_size, 0);
        size_t offset = 0;

        try
        {
            // 填充数据
            // 1. messageId (固定为2)
            write_with_byte_order(&test_data[offset], static_cast<uint16_t>(2), ByteOrder::Big);
            offset += 2;

            // 2. command1
            test_data[offset++] = tc.command1_cmd;

            // 3. 根据command1填充对应的数据结构
            if (tc.command1_cmd == 1)
            {
                // struct1 字段
                test_data[offset++] = tc.encoding_type_raw;

                write_with_byte_order(&test_data[offset], tc.command_timestamp_seconds, ByteOrder::Big);
                offset += 8;

                // pile_id (BCD)
                for (size_t i = 0; i < 2; ++i)
                {
                    std::string two_digits = pile_id.substr(i * 2, 2);
                    uint8_t high = two_digits[0] - '0';
                    uint8_t low = two_digits[1] - '0';
                    test_data[offset++] = (high << 4) | low;
                }

                // transaction_id (BCD)
                for (size_t i = 0; i < 2; ++i)
                {
                    std::string two_digits = transaction_id.substr(i * 2, 2);
                    uint8_t high = two_digits[0] - '0';
                    uint8_t low = two_digits[1] - '0';
                    test_data[offset++] = (high << 4) | low;
                }

                test_data[offset++] = command_type_byte;

                // sequence_id (BCD)
                for (size_t i = 0; i < 4; ++i)
                {
                    std::string two_digits = sequence_id.substr(i * 2, 2);
                    uint8_t high = two_digits[0] - '0';
                    uint8_t low = two_digits[1] - '0';
                    test_data[offset++] = (high << 4) | low;
                }

                write_with_byte_order(&test_data[offset], tc.ip_address, ByteOrder::Big);
                offset += 2;

                write_with_byte_order(&test_data[offset], tc.validity_duration, ByteOrder::Big);
                offset += 2;

                write_with_byte_order(&test_data[offset], tc.power_limit, ByteOrder::Big);
                offset += 4;
            }
            else if (tc.command1_cmd == 2)
            {
                // struct2 字段
                test_data[offset++] = tc.encode_type_raw;

                write_with_byte_order(&test_data[offset], tc.response_timestamp_seconds, ByteOrder::Big);
                offset += 8;

                // charger_id (BCD)
                for (size_t i = 0; i < 2; ++i)
                {
                    std::string two_digits = charger_id.substr(i * 2, 2);
                    uint8_t high = two_digits[0] - '0';
                    uint8_t low = two_digits[1] - '0';
                    test_data[offset++] = (high << 4) | low;
                }

                // pay_id (BCD)
                for (size_t i = 0; i < 2; ++i)
                {
                    std::string two_digits = pay_id.substr(i * 2, 2);
                    uint8_t high = two_digits[0] - '0';
                    uint8_t low = two_digits[1] - '0';
                    test_data[offset++] = (high << 4) | low;
                }

                test_data[offset++] = command_status_byte;

                test_data[offset++] = tc.execution_result_raw;

                // failure_reason
                std::memcpy(&test_data[offset], failure_reason.data(), failure_reason.length());
                offset += failure_reason.length();
                test_data[offset++] = '\0';

                write_with_byte_order(&test_data[offset], tc.charger_address, ByteOrder::Big);
                offset += 4;

                write_with_byte_order(&test_data[offset], tc.validity_time_remaining, ByteOrder::Big);
                offset += 4;
            }

            // 4. flag
            test_data[offset++] = tc.flag;

            // 5. struct3
            // reservation_id (BCD)
            for (size_t i = 0; i < 4; ++i)
            {
                std::string two_digits = reservation_id.substr(i * 2, 2);
                uint8_t high = two_digits[0] - '0';
                uint8_t low = two_digits[1] - '0';
                test_data[offset++] = (high << 4) | low;
            }

            write_with_byte_order(&test_data[offset], tc.start_timestamp_seconds, ByteOrder::Big);
            offset += 8;

            write_with_byte_order(&test_data[offset], tc.end_timestamp_seconds, ByteOrder::Big);
            offset += 8;

            // deceive_id (BCD)
            for (size_t i = 0; i < 2; ++i)
            {
                std::string two_digits = deceive_id.substr(i * 2, 2);
                uint8_t high = two_digits[0] - '0';
                uint8_t low = two_digits[1] - '0';
                test_data[offset++] = (high << 4) | low;
            }

            // 6. reserved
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
            NewMessage_comprehensive_11_Result result;
            ParseResult deserialize_result = deserialize_NewMessage_comprehensive_11(
                test_data.data(), test_data.size(), result, ByteOrder::Big);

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
                ASSERT_EQ(result.messageId, 2);
                ASSERT_EQ(result.command1_command, tc.command1_cmd);
                ASSERT_EQ(result.flag, tc.flag);

                // 验证范围检查
                // command1应该在1-2范围内
                ASSERT_TRUE(tc.command1_cmd == 1 || tc.command1_cmd == 2);
                // flag应该在0-1范围内
                ASSERT_TRUE(tc.flag == 0 || tc.flag == 1);

                // 4. 执行序列化
                // 计算最大可能的大小
                size_t max_possible_size = test_data.size();
                if (tc.flag == 0)
                {
                    max_possible_size += 22; // struct3大小
                }

                std::vector<uint8_t> output_buffer(max_possible_size, 0);
                WriteResult serialize_result = serialize_NewMessage_comprehensive_11(
                    result, output_buffer.data(), output_buffer.size(), ByteOrder::Big);

                // 5. 验证序列化结果
                if (!serialize_result.is_success())
                {
                    std::cerr << "    [FAIL] Serialization failed: "
                              << serialize_result.message
                              << " (error code: " << serialize_result.code << ")" << std::endl;
                    return false;
                }

                // 验证写入的字节数
                ASSERT_EQ(serialize_result.bytes_written, test_data.size());
            }
            else
            {
                // 预期失败的情况
                if (deserialize_result.is_success())
                {
                    std::cerr << "    [FAIL] Expected failure but deserialize succeeded" << std::endl;
                    return false;
                }
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << "    [ERROR] " << tc.name << " - Exception: " << e.what() << std::endl;
            return false;
        }

        std::cout << "    [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_comprehensive_11_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_comprehensive_11 的错误处理
 *
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_comprehensive_11_error_handling()
{
    test_utils::test_begin("newmessage_comprehensive_11_error_handling (Big Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_comprehensive_11_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_comprehensive_11(
            short_buffer,
            0, // 长度为0
            result_data,
            ByteOrder::Big);
        ASSERT_FALSE(zero_length_result.is_success());
        ASSERT_EQ(zero_length_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Zero length test passed" << std::endl;
    }

    // 2. 测试反序列化时数据为空的情况
    {
        NewMessage_comprehensive_11_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_comprehensive_11(
            nullptr,
            10, // 需要数据
            result_data,
            ByteOrder::Big);
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试无效的messageId
    {
        // 构造包含无效messageId的数据
        uint8_t invalid_messageid_data[10] = {0};
        // messageId 应该为2，这里设为1
        write_with_byte_order(invalid_messageid_data, static_cast<uint16_t>(1), ByteOrder::Big);

        NewMessage_comprehensive_11_Result result_data;
        ParseResult invalid_messageid_result = deserialize_NewMessage_comprehensive_11(
            invalid_messageid_data,
            2, // 只有messageId
            result_data,
            ByteOrder::Big);
        ASSERT_FALSE(invalid_messageid_result.is_success());
        ASSERT_EQ(invalid_messageid_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid messageId test passed" << std::endl;
    }

    // 4. 测试反序列化时数据不足的情况
    {
        // 只有部分字段，没有完整数据
        uint8_t insufficientData[50] = {0};
        size_t offset = 0;

        // 填充部分有效数据
        write_with_byte_order(&insufficientData[offset], static_cast<uint16_t>(2), ByteOrder::Big);
        offset += 2;

        // command1
        insufficientData[offset++] = 1; // command1=1

        // 只有部分struct1数据
        insufficientData[offset++] = 0; // encoding_type

        // command_timestamp (只有4字节，不是8字节)
        write_with_byte_order(&insufficientData[offset], static_cast<uint32_t>(1000), ByteOrder::Big);
        offset += 4;

        NewMessage_comprehensive_11_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_comprehensive_11(
            insufficientData,
            offset, // 只有部分数据
            result_data,
            ByteOrder::Big);
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data test passed" << std::endl;
    }

    // 5. 测试变长字符串没有null终止符的情况 (command1=2时)
    {
        // 构造数据，其中failure_reason没有null终止符
        uint8_t no_null_term_data[200] = {0};
        size_t offset = 0;

        // 填充前面的字段
        write_with_byte_order(&no_null_term_data[offset], static_cast<uint16_t>(2), ByteOrder::Big);
        offset += 2;

        // command1=2
        no_null_term_data[offset++] = 2;

        // struct2字段
        no_null_term_data[offset++] = 0; // encode_type

        write_with_byte_order(&no_null_term_data[offset], 1706000000ULL, ByteOrder::Big);
        offset += 8;

        // charger_id (BCD)
        no_null_term_data[offset++] = 0x00;
        no_null_term_data[offset++] = 0x00;

        // pay_id (BCD)
        no_null_term_data[offset++] = 0x00;
        no_null_term_data[offset++] = 0x00;

        no_null_term_data[offset++] = 0x00; // command_status
        no_null_term_data[offset++] = 0x00; // execution_result

        // failure_reason - 没有null终止符
        std::string long_desc = "This is a very long failure description that has no null terminator";
        std::memcpy(&no_null_term_data[offset], long_desc.data(), long_desc.length());
        offset += long_desc.length();
        // 故意不添加null终止符

        // 填充剩余字段使总长度足够
        write_with_byte_order(&no_null_term_data[offset], 0xC0A80101, ByteOrder::Big);
        offset += 4;

        write_with_byte_order(&no_null_term_data[offset], 45, ByteOrder::Big);
        offset += 4;

        // flag
        no_null_term_data[offset++] = 0;

        // reserved
        no_null_term_data[offset++] = 0x00;
        no_null_term_data[offset++] = 0x00;

        NewMessage_comprehensive_11_Result result_data;
        ParseResult no_null_term_result = deserialize_NewMessage_comprehensive_11(
            no_null_term_data,
            offset, // 数据长度
            result_data,
            ByteOrder::Big);
        ASSERT_FALSE(no_null_term_result.is_success());
        // 反序列化函数在读取failure_reason时会一直读取直到缓冲区末尾，因为找不到null终止符
        // 由于我们填充的数据中没有null，所以它会读取到我们传递的数据末尾（offset）。然后，
        // 当它试图读取下一个字段（charger_address）时，就会超出数据长度，从而返回ErrorCode::InsufficientData
        ASSERT_EQ(no_null_term_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] No null terminator test passed" << std::endl;
    }

    // 6. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_comprehensive_11_Result original_data;
        original_data.messageId = 2;
        original_data.command1_command = 1;
        original_data.flag = 0;

        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_comprehensive_11(
            original_data,
            small_buffer,
            0, // 缓冲区大小为0
            ByteOrder::Big);
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 7. 测试序列化时缓冲区为空的情况
    {
        NewMessage_comprehensive_11_Result original_data;
        original_data.messageId = 2;

        WriteResult null_buffer_result = serialize_NewMessage_comprehensive_11(
            original_data,
            nullptr,
            100,
            ByteOrder::Big);
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 8. 测试序列化时缓冲区不足的情况
    {
        NewMessage_comprehensive_11_Result original_data;
        original_data.messageId = 2;
        original_data.command1_command = 1;
        original_data.flag = 0;
        original_data.struct1.encoding_type_value = 0;
        original_data.struct1.command_timestamp = 1706000000ULL * 1000000000ULL;
        original_data.struct1.pile_id = "0123";
        original_data.struct1.transaction_id = "4567";
        original_data.struct1.command_type.charge_start = 1;
        original_data.struct1.sequence_id = "20240123";
        original_data.struct1.ip_address = 0xC0A8;
        original_data.struct1.validity_duration = 60;
        original_data.struct1.power_limit = 7.5f;

        // 需要缓冲区大小
        // 计算大致大小: 2+1+(1+8+2+2+1+4+2+2+4)+1+22+2 = 53字节
        // 只分配20字节
        uint8_t tiny_buffer[20];
        WriteResult tiny_buffer_result = serialize_NewMessage_comprehensive_11(
            original_data,
            tiny_buffer,
            sizeof(tiny_buffer),
            ByteOrder::Big);
        ASSERT_FALSE(tiny_buffer_result.is_success());
        ASSERT_EQ(tiny_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Small buffer test passed" << std::endl;
    }

    // 9. 测试序列化时无效的BCD数据
    {
        NewMessage_comprehensive_11_Result original_data;
        original_data.messageId = 2;
        original_data.command1_command = 1;
        original_data.struct1.pile_id = "01AB"; // 包含非数字字符，无效BCD

        uint8_t buffer[100];
        WriteResult invalid_bcd_result = serialize_NewMessage_comprehensive_11(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Big);
        ASSERT_FALSE(invalid_bcd_result.is_success());
        ASSERT_EQ(invalid_bcd_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid BCD during serialization test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_comprehensive_11_error_handling");
    return true;
}

/**
 * @brief 主测试函数
 */
// int main()
// {
//     std::cout << "Starting NewMessage_comprehensive_11 parser tests...\n"
//               << std::endl;

//     bool all_passed = true;

//     // 运行所有测试
//     all_passed &= test_newmessage_comprehensive_11_normal_values();
//     std::cout << std::endl;

//     all_passed &= test_newmessage_comprehensive_11_boundary_values();
//     std::cout << std::endl;

//     all_passed &= test_newmessage_comprehensive_11_error_handling();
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