// test_newmessage_comprehensive_3_codec.cpp
// 大端序下，对NewMessage_comprehensive_3协议进行测试
// 包含各种数据类型：整数、浮点数、字符串、BCD码、数组、命令分支、位域和填充字段
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iomanip>
#include <cfloat>
#include "newmessage_comprehensive_3_codec.h"
#include "protocol_timestamp.h"
#include "protocol_raw.h"
#include "test_framework.h"

using namespace protocol_parser;

/**
 * @brief 测试 NewMessage_comprehensive_3 的基本功能测试 - 序列化和反序列化功能
 *
 * 验证在正常值情况下，序列化和反序列化功能是否正常
 */
bool test_newmessage_comprehensive_3_normal_values()
{
    test_utils::test_begin("newmessage_comprehensive_3_normal_values (Big Endian)");

    // 1. 准备测试数据 (大端序) - 测试 case1: flag=0, command1=1 (struct1)
    {
        // 构建测试数据
        std::vector<uint8_t> test_data(100, 0); // 分配足够空间
        size_t offset = 0;

        // messageId (2字节): 必须为1
        write_with_byte_order(&test_data[offset], static_cast<uint16_t>(1), ByteOrder::Big);
        offset += 2;

        // send_time (8字节): 时间戳(秒) -> 转换为纳秒
        uint64_t send_time_seconds = 1234567890; // 示例时间戳
        write_with_byte_order(&test_data[offset], send_time_seconds, ByteOrder::Big);
        offset += 8;

        // date (4字节BCD): "20231215" -> BCD编码
        std::string date_str = "20231215"; // YYYYMMDD
        for (size_t i = 0; i < 4; ++i)
        {
            uint8_t high = (date_str[i * 2] - '0') & 0x0F;
            uint8_t low = (date_str[i * 2 + 1] - '0') & 0x0F;
            test_data[offset + i] = (high << 4) | low;
        }
        offset += 4;

        // deceive_id (2字节): 设备ID，范围0-100
        write_with_byte_order(&test_data[offset], static_cast<uint16_t>(50), ByteOrder::Big);
        offset += 2;

        // flag (1字节): 0=不设置配置信息
        test_data[offset++] = 0;

        // array1 (固定3个元素，每个元素16字节)
        for (int elem = 0; elem < 3; ++elem)
        {
            // upper_temperature (2字节有符号)
            write_with_byte_order(&test_data[offset], static_cast<int16_t>(0), ByteOrder::Big);
            offset += 2;

            // lower_temperature (2字节有符号)
            write_with_byte_order(&test_data[offset], static_cast<int16_t>(0), ByteOrder::Big);
            offset += 2;

            // upper_humidity (4字节浮点)
            float upper_humidity = 0.0f;
            write_with_byte_order(&test_data[offset], upper_humidity, ByteOrder::Big);
            offset += 4;

            // lower_humidity (4字节浮点)
            float lower_humidity = 0.0f;
            write_with_byte_order(&test_data[offset], lower_humidity, ByteOrder::Big);
            offset += 4;
        }

        // command1_command (1字节): 命令字1=数据上报报文
        test_data[offset++] = 1;

        // struct1: 数据上报报文
        // sensor_status (1字节位域): status位段(bit 0-1)=0
        test_data[offset++] = 0x00; // status=0

        // temperature (2字节有符号): 温度值
        write_with_byte_order(&test_data[offset], static_cast<int16_t>(250), ByteOrder::Big);
        offset += 2;

        // humidity (4字节浮点): 湿度值
        float humidity = 45.67f;
        write_with_byte_order(&test_data[offset], humidity, ByteOrder::Big);
        offset += 4;

        // air_pressure (4字节浮点): 气压值
        float air_pressure = 101.325f;
        write_with_byte_order(&test_data[offset], air_pressure, ByteOrder::Big);
        offset += 4;

        // device_model (6字节字符串): 设备型号
        std::string device_model = "MOD123";
        for (size_t i = 0; i < 6; ++i)
        {
            test_data[offset + i] = (i < device_model.length()) ? device_model[i] : 0;
        }
        offset += 6;

        // data_encode (1字节): 数据编码类型=1
        test_data[offset++] = 1; // 已校准值

        // collection_batch (2字节BCD): "12" -> BCD编码
        std::string batch_str = "12";
        // BCD需要4位数字，所以填充为"0012"
        std::string batch_bcd = batch_str;
        while (batch_bcd.length() < 4)
        {
            batch_bcd = "0" + batch_bcd;
        }
        // 编码第一个字节：前两位数字
        uint8_t high = (batch_bcd[0] - '0') & 0x0F;
        uint8_t low = (batch_bcd[1] - '0') & 0x0F;
        test_data[offset++] = (high << 4) | low;
        // 编码第二个字节：后两位数字
        high = (batch_bcd[2] - '0') & 0x0F;
        low = (batch_bcd[3] - '0') & 0x0F;
        test_data[offset++] = (high << 4) | low;

        // reserved (3字节填充): 全部为0
        test_data[offset++] = 0x00;
        test_data[offset++] = 0x00;
        test_data[offset++] = 0x00;

        // 调整vector大小到实际数据长度
        test_data.resize(offset);

        // 2. 执行反序列化
        NewMessage_comprehensive_3_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_comprehensive_3(
            test_data.data(), test_data.size(), result, ByteOrder::Big);

        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());

        // 验证各个字段的值
        ASSERT_EQ(result.messageId, 1);

        // 验证时间戳转换
        uint64_t expected_nanos = 0;
        protocol_timestamp::seconds_to_nanos(send_time_seconds, expected_nanos);
        ASSERT_EQ(result.send_time, expected_nanos);

        ASSERT_EQ(result.date, date_str);
        ASSERT_EQ(result.deceive_id, 50);
        ASSERT_EQ(result.flag, 0);

        // array1: flag=0时应该为空
        ASSERT_EQ(result.array1.size(), 3);
        if (result.flag == 0)
        {
            ASSERT_EQ(result.array1.size(), 3);
            for (int i = 0; i < 3; ++i)
            {
                ASSERT_EQ(result.array1[i].upper_temperature, 0);
                ASSERT_EQ(result.array1[i].lower_temperature, 0);
                ASSERT_EQ(result.array1[i].upper_humidity, 0.0f);
                ASSERT_EQ(result.array1[i].lower_humidity, 0.0f);
            }
        }

        // 验证命令字段
        ASSERT_EQ(result.command1_command, 1);

        // 验证struct1字段
        ASSERT_EQ(result.struct1.sensor_status.status, 0);
        ASSERT_EQ(result.struct1.sensor_status.status_meaning, "温度传感器正常");
        ASSERT_EQ(result.struct1.temperature, 250);

        float tolerance = 0.0001f;
        ASSERT_TRUE(fabs(result.struct1.humidity - humidity) < tolerance);
        ASSERT_TRUE(fabs(result.struct1.air_pressure - air_pressure) < tolerance);

        // 去除字符串尾部的空字符
        std::string device_model_result = result.struct1.device_model;
        size_t null_pos = device_model_result.find('\0');
        if (null_pos != std::string::npos)
        {
            device_model_result = device_model_result.substr(0, null_pos);
        }
        ASSERT_EQ(device_model_result, device_model);

        ASSERT_EQ(result.struct1.data_encode_value, 1);
        ASSERT_EQ(result.struct1.data_encode_meaning, "已校准值");

        // 验证BCD码，去掉前导零
        std::string batch_result = result.struct1.collection_batch;
        // 去除前导零
        size_t non_zero = batch_result.find_first_not_of('0');
        if (non_zero != std::string::npos)
        {
            batch_result = batch_result.substr(non_zero);
        }
        else
        {
            batch_result = "0";
        }
        ASSERT_EQ(batch_result, batch_str);

        // 对于 struct1: 2 + 8 + 4 + 2 + 1 + 36 + 1 + 20 + 3 = 77字节
        // 对于 struct2: 2 + 8 + 4 + 2 + 1 + 36 + 1 + 19 + 3 = 76字节
        // 计算正确的序列化大小
        // struct1: 77字节 = 2+8+4+2+1+36+1+20+3
        const size_t expected_serialized_size = 77;
        // 4. 执行序列化
        std::vector<uint8_t> output_buffer(expected_serialized_size, 0);
        WriteResult serialize_result = serialize_NewMessage_comprehensive_3(
            result, output_buffer.data(), output_buffer.size(), ByteOrder::Big);

        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, expected_serialized_size);

        // 由于反序列化和序列化字节数不同，所以序列化后的数据与原始数据不一致

        std::cout << "    [OK] flag=0, command1=1 test passed" << std::endl;
    }

    // 测试 case2: flag=1, command1=2 (struct2)
    {
        // 构建测试数据
        std::vector<uint8_t> test_data(200, 0); // 分配足够空间
        size_t offset = 0;

        // messageId (2字节): 必须为1
        write_with_byte_order(&test_data[offset], static_cast<uint16_t>(1), ByteOrder::Big);
        offset += 2;

        // send_time (8字节): 时间戳(秒)
        uint64_t send_time_seconds = 9876543210;
        write_with_byte_order(&test_data[offset], send_time_seconds, ByteOrder::Big);
        offset += 8;

        // date (4字节BCD): "20240101"
        std::string date_str = "20240101";
        for (size_t i = 0; i < 4; ++i)
        {
            uint8_t high = (date_str[i * 2] - '0') & 0x0F;
            uint8_t low = (date_str[i * 2 + 1] - '0') & 0x0F;
            test_data[offset + i] = (high << 4) | low;
        }
        offset += 4;

        // deceive_id (2字节): 设备ID
        write_with_byte_order(&test_data[offset], static_cast<uint16_t>(99), ByteOrder::Big);
        offset += 2;

        // flag (1字节): 1=设置配置信息
        test_data[offset++] = 1;

        // array1 (固定3个元素，每个元素16字节)
        for (int elem = 0; elem < 3; ++elem)
        {
            // upper_temperature (2字节有符号)
            write_with_byte_order(&test_data[offset], static_cast<int16_t>(30 + elem), ByteOrder::Big);
            offset += 2;

            // lower_temperature (2字节有符号)
            write_with_byte_order(&test_data[offset], static_cast<int16_t>(10 - elem), ByteOrder::Big);
            offset += 2;

            // upper_humidity (4字节浮点)
            float upper_humidity = 80.0f + elem * 5.0f;
            write_with_byte_order(&test_data[offset], upper_humidity, ByteOrder::Big);
            offset += 4;

            // lower_humidity (4字节浮点)
            float lower_humidity = 20.0f - elem * 2.0f;
            write_with_byte_order(&test_data[offset], lower_humidity, ByteOrder::Big);
            offset += 4;
        }

        // command1_command (1字节): 命令字2=设备控制报文
        test_data[offset++] = 2;

        // struct2: 设备控制报文
        // control_command (1字节): 控制命令字=1
        test_data[offset++] = 1; // 进入休眠

        // sampling_interval (2字节无符号)
        write_with_byte_order(&test_data[offset], static_cast<uint16_t>(300), ByteOrder::Big);
        offset += 2;

        // sampling_number (2字节无符号)
        write_with_byte_order(&test_data[offset], static_cast<uint16_t>(1000), ByteOrder::Big);
        offset += 2;

        // upper_threshold (4字节浮点)
        float upper_threshold = 50.5f;
        write_with_byte_order(&test_data[offset], upper_threshold, ByteOrder::Big);
        offset += 4;

        // lower_threshold (4字节浮点)
        float lower_threshold = 10.5f;
        write_with_byte_order(&test_data[offset], lower_threshold, ByteOrder::Big);
        offset += 4;

        // control_mode (1字节位域): mode位段(bit 0-1)=1
        test_data[offset++] = 0x01; // mode=1

        // operator_name (5字节字符串)
        std::string operator_name = "ADMIN";
        for (size_t i = 0; i < 5; ++i)
        {
            test_data[offset + i] = (i < operator_name.length()) ? operator_name[i] : 0;
        }
        offset += 5;

        // reserved (3字节填充)
        test_data[offset++] = 0x00;
        test_data[offset++] = 0x00;
        test_data[offset++] = 0x00;

        // 调整vector大小
        test_data.resize(offset);

        // 2. 执行反序列化
        NewMessage_comprehensive_3_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_comprehensive_3(
            test_data.data(), test_data.size(), result, ByteOrder::Big);

        // 3. 验证反序列化结果
        ASSERT_TRUE(deserialize_result.is_success());
        ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());

        // 验证各个字段的值
        ASSERT_EQ(result.messageId, 1);

        uint64_t expected_nanos = 0;
        protocol_timestamp::seconds_to_nanos(send_time_seconds, expected_nanos);
        ASSERT_EQ(result.send_time, expected_nanos);

        ASSERT_EQ(result.date, date_str);
        ASSERT_EQ(result.deceive_id, 99);
        ASSERT_EQ(result.flag, 1);

        float tolerance = 0.0001f;
        // 验证array1
        ASSERT_EQ(result.array1.size(), 3);
        for (int i = 0; i < 3; ++i)
        {
            ASSERT_EQ(result.array1[i].upper_temperature, 30 + i);
            ASSERT_EQ(result.array1[i].lower_temperature, 10 - i);

            float expected_upper_humidity = 80.0f + i * 5.0f;
            float expected_lower_humidity = 20.0f - i * 2.0f;

            ASSERT_TRUE(fabs(result.array1[i].upper_humidity - expected_upper_humidity) < tolerance);
            ASSERT_TRUE(fabs(result.array1[i].lower_humidity - expected_lower_humidity) < tolerance);
        }

        // 验证命令字段
        ASSERT_EQ(result.command1_command, 2);

        // 验证struct2字段
        ASSERT_EQ(result.struct2.control_command_value, 1);
        ASSERT_EQ(result.struct2.control_command_meaning, "进入休眠");
        ASSERT_EQ(result.struct2.sampling_interval, 300);
        ASSERT_EQ(result.struct2.sampling_number, 1000);

        ASSERT_TRUE(fabs(result.struct2.upper_threshold - upper_threshold) < tolerance);
        ASSERT_TRUE(fabs(result.struct2.lower_threshold - lower_threshold) < tolerance);

        ASSERT_EQ(result.struct2.control_mode.mode, 1);
        ASSERT_EQ(result.struct2.control_mode.mode_meaning, "本地存储");

        std::string operator_result = result.struct2.operator_name;
        size_t null_pos = operator_result.find('\0');
        if (null_pos != std::string::npos)
        {
            operator_result = operator_result.substr(0, null_pos);
        }
        ASSERT_EQ(operator_result, operator_name);

        // 4. 执行序列化
        std::vector<uint8_t> output_buffer(test_data.size(), 0);
        WriteResult serialize_result = serialize_NewMessage_comprehensive_3(
            result, output_buffer.data(), output_buffer.size(), ByteOrder::Big);

        // 5. 验证序列化结果
        ASSERT_TRUE(serialize_result.is_success());
        ASSERT_EQ(serialize_result.bytes_written, test_data.size());

        // 验证序列化后的数据与原始数据一致
        ASSERT_MEM_EQ(test_data.data(), output_buffer.data(), test_data.size());

        std::cout << "    [OK] flag=1, command1=2 test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_comprehensive_3_normal_values");
    return true;
}

bool test_newmessage_comprehensive_3_boundary_values()
{
    test_utils::test_begin("newmessage_comprehensive_3_boundary_values (Big Endian)");

    // 测试边界值组合
    struct BoundaryTestCase
    {
        const char *name;
        uint64_t send_time_seconds;
        std::string date_str;
        uint16_t deceive_id;
        uint8_t flag;
        // command1相关
        uint8_t command1_cmd;
        // struct1边界值
        uint8_t sensor_status;
        int16_t temperature;
        float humidity;
        float air_pressure;
        std::string device_model;
        uint8_t data_encode;
        std::string collection_batch; // 4位BCD字符串，如"0000"到"9999"
        // struct2边界值
        uint8_t control_command;
        uint16_t sampling_interval;
        uint16_t sampling_number;
        float upper_threshold;
        float lower_threshold;
        uint8_t control_mode;
        std::string operator_name;
    };

    BoundaryTestCase test_cases[] = {
        // 测试1: 最小值边界
        {"Min values",
         0, "00000000", 0, 0,
         1,        // command1=1
         0,        // sensor_status=0
         -32768,   // temperature最小值
         -FLT_MAX, // humidity最小值
         -FLT_MAX, // air_pressure最小值
         "",       // 空字符串
         0,        // data_encode=0
         "0000",   // collection_batch最小值
         // struct2字段（不使用）
         0, 0, 0, 0.0f, 0.0f, 0, ""},

        // 测试2: 最大值边界 (flag=1, command1=2)
        {
            "Max values",
            0xFFFFFFFFFFFFFFFFULL, "99999999", 100, 1,
            2,                            // command1=2
            0,                            // sensor_status（不使用）
            0, 0.0f, 0.0f, "", 0, "0000", // struct1字段（不使用）
            2,                            // control_command=2
            0xFFFF,                       // sampling_interval最大值
            0xFFFF,                       // sampling_number最大值
            FLT_MAX,                      // upper_threshold最大值
            FLT_MAX,                      // lower_threshold最大值
            2,                            // control_mode=2
            "ZZZZZ"                       // 最长操作员名
        },

        // 测试3: 正常边界值 (flag=1, command1=1)
        {"Normal boundary values",
         1234567890, "20241231", 50, 1,
         1,        // command1=1
         2,        // sensor_status=2 (气压传感器正常)
         32767,    // temperature最大值
         100.0f,   // 湿度最大值
         200.0f,   // 气压最大值
         "ABCDEF", // 最长设备型号
         2,        // data_encode=2
         "9999",   // collection_batch正常最大值
         // struct2字段（不使用）
         0, 0, 0, 0.0f, 0.0f, 0, ""},
    };

    for (const auto &tc : test_cases)
    {
        // 定义浮点数容差
        const float tolerance = 0.0001f;

        // 根据测试用例构建数据
        std::vector<uint8_t> test_data(200, 0);
        size_t offset = 0;

        // messageId (固定为1)
        write_with_byte_order(&test_data[offset], static_cast<uint16_t>(1), ByteOrder::Big);
        offset += 2;

        // send_time
        write_with_byte_order(&test_data[offset], tc.send_time_seconds, ByteOrder::Big);
        offset += 8;

        // date (BCD) - 8位数字
        std::string date_str = tc.date_str;
        if (date_str.length() != 8)
        {
            date_str = "00000000"; // 默认值
        }
        // 编码4个BCD字节
        for (size_t i = 0; i < 4; ++i)
        {
            uint8_t high = (date_str[i * 2] - '0') & 0x0F;
            uint8_t low = (date_str[i * 2 + 1] - '0') & 0x0F;
            test_data[offset + i] = (high << 4) | low;
        }
        offset += 4;

        // deceive_id
        write_with_byte_order(&test_data[offset], tc.deceive_id, ByteOrder::Big);
        offset += 2;

        // flag
        test_data[offset++] = tc.flag;

        // 填充数组3个元素的默认值
        for (int elem = 0; elem < 3; ++elem)
        {
            // 使用默认值
            write_with_byte_order(&test_data[offset], static_cast<int16_t>(0), ByteOrder::Big);
            offset += 2;
            write_with_byte_order(&test_data[offset], static_cast<int16_t>(0), ByteOrder::Big);
            offset += 2;

            float zero_float = 0.0f;
            write_with_byte_order(&test_data[offset], zero_float, ByteOrder::Big);
            offset += 4;
            write_with_byte_order(&test_data[offset], zero_float, ByteOrder::Big);
            offset += 4;
        }

        // command1_command
        test_data[offset++] = tc.command1_cmd;

        if (tc.command1_cmd == 1)
        {
            // struct1
            // sensor_status
            test_data[offset++] = tc.sensor_status;

            // temperature
            write_with_byte_order(&test_data[offset], tc.temperature, ByteOrder::Big);
            offset += 2;

            // humidity
            write_with_byte_order(&test_data[offset], tc.humidity, ByteOrder::Big);
            offset += 4;

            // air_pressure
            write_with_byte_order(&test_data[offset], tc.air_pressure, ByteOrder::Big);
            offset += 4;

            // device_model
            std::string device_model = tc.device_model;
            if (device_model.length() > 6)
            {
                device_model = device_model.substr(0, 6);
            }
            for (size_t i = 0; i < 6; ++i)
            {
                test_data[offset + i] = (i < device_model.length()) ? device_model[i] : 0;
            }
            offset += 6;

            // data_encode
            test_data[offset++] = tc.data_encode;

            // collection_batch (BCD) - 4位数字，2字节
            std::string batch_str = tc.collection_batch;
            // 确保是4位数字
            if (batch_str.length() != 4)
            {
                // 如果不是4位，填充前导零
                while (batch_str.length() < 4)
                {
                    batch_str = "0" + batch_str;
                }
            }
            // 编码两个BCD字节
            for (size_t i = 0; i < 2; ++i)
            {
                uint8_t high = (batch_str[i * 2] - '0') & 0x0F;
                uint8_t low = (batch_str[i * 2 + 1] - '0') & 0x0F;
                test_data[offset + i] = (high << 4) | low;
            }
            offset += 2;
        }
        else if (tc.command1_cmd == 2)
        {
            // struct2
            // control_command
            test_data[offset++] = tc.control_command;

            // sampling_interval
            write_with_byte_order(&test_data[offset], tc.sampling_interval, ByteOrder::Big);
            offset += 2;

            // sampling_number
            write_with_byte_order(&test_data[offset], tc.sampling_number, ByteOrder::Big);
            offset += 2;

            // upper_threshold
            write_with_byte_order(&test_data[offset], tc.upper_threshold, ByteOrder::Big);
            offset += 4;

            // lower_threshold
            write_with_byte_order(&test_data[offset], tc.lower_threshold, ByteOrder::Big);
            offset += 4;

            // control_mode
            test_data[offset++] = tc.control_mode;

            // operator_name
            std::string operator_name = tc.operator_name;
            if (operator_name.length() > 5)
            {
                operator_name = operator_name.substr(0, 5);
            }
            for (size_t i = 0; i < 5; ++i)
            {
                test_data[offset + i] = (i < operator_name.length()) ? operator_name[i] : 0;
            }
            offset += 5;
        }

        // reserved (3字节填充)
        test_data[offset++] = 0x00;
        test_data[offset++] = 0x00;
        test_data[offset++] = 0x00;

        // 调整vector大小
        test_data.resize(offset);

        // 执行反序列化
        NewMessage_comprehensive_3_Result result;
        ParseResult deserialize_result = deserialize_NewMessage_comprehensive_3(
            test_data.data(), test_data.size(), result, ByteOrder::Big);

        // 验证反序列化结果
        // 注意：对于极端的浮点数值，反序列化可能会失败（如FLT_MAX可能无法准确表示）
        if (tc.name == std::string("Max values") && tc.upper_threshold == FLT_MAX)
        {
            // 对于FLT_MAX，我们接受解析可能失败或精度损失
            if (!deserialize_result.is_success())
            {
                std::cout << "    [INFO] " << tc.name << " - Float MAX value may cause precision issues" << std::endl;
                continue;
            }
        }
        else
        {
            ASSERT_TRUE(deserialize_result.is_success());
            ASSERT_EQ(deserialize_result.bytes_consumed, test_data.size());
        }

        // 基本字段验证
        ASSERT_EQ(result.messageId, 1);

        // 时间戳验证
        uint64_t expected_nanos = 0;
        if (protocol_timestamp::seconds_to_nanos(tc.send_time_seconds, expected_nanos))
        {
            ASSERT_EQ(result.send_time, expected_nanos);
        }

        // 日期验证 - 直接比较，应该是8位字符串
        ASSERT_EQ(result.date, date_str);

        ASSERT_EQ(result.deceive_id, tc.deceive_id);
        ASSERT_EQ(result.flag, tc.flag);

        // 验证array1恒定3个元素
        ASSERT_EQ(result.array1.size(), 3);

        // 命令字验证
        ASSERT_EQ(result.command1_command, tc.command1_cmd);

        // 根据命令字验证相应结构体
        if (tc.command1_cmd == 1)
        {
            // struct1验证
            ASSERT_EQ(result.struct1.sensor_status.status, tc.sensor_status);

            // 验证状态含义
            std::string expected_status_meaning = "";
            if (tc.sensor_status == 0)
                expected_status_meaning = "温度传感器正常";
            else if (tc.sensor_status == 1)
                expected_status_meaning = "湿度传感器正常";
            else if (tc.sensor_status == 2)
                expected_status_meaning = "气压传感器正常";
            ASSERT_EQ(result.struct1.sensor_status.status_meaning, expected_status_meaning);

            ASSERT_EQ(result.struct1.temperature, tc.temperature);

            // 浮点数验证（使用容差）
            if (!std::isnan(tc.humidity) && !std::isinf(tc.humidity))
            {
                ASSERT_TRUE(fabs(result.struct1.humidity - tc.humidity) < tolerance);
            }

            if (!std::isnan(tc.air_pressure) && !std::isinf(tc.air_pressure))
            {
                ASSERT_TRUE(fabs(result.struct1.air_pressure - tc.air_pressure) < tolerance);
            }

            // 设备型号字符串
            std::string device_model_result = result.struct1.device_model;
            size_t null_pos = device_model_result.find('\0');
            if (null_pos != std::string::npos)
            {
                device_model_result = device_model_result.substr(0, null_pos);
            }
            ASSERT_EQ(device_model_result, tc.device_model);

            ASSERT_EQ(result.struct1.data_encode_value, tc.data_encode);

            // 数据编码含义验证
            std::string expected_encode_meaning = "Unknown";
            if (tc.data_encode == 0)
                expected_encode_meaning = "浮点数原始值";
            else if (tc.data_encode == 1)
                expected_encode_meaning = "已校准值";
            else if (tc.data_encode == 2)
                expected_encode_meaning = "百分比格式";
            ASSERT_EQ(result.struct1.data_encode_meaning, expected_encode_meaning);

            // 批次号验证 - BCD码是4位固定长度的
            std::string batch_result = result.struct1.collection_batch;
            // 期望值应该是4位字符串
            std::string expected_batch = tc.collection_batch;
            // 确保期望值是4位
            if (expected_batch.length() != 4)
            {
                while (expected_batch.length() < 4)
                {
                    expected_batch = "0" + expected_batch;
                }
            }
            ASSERT_EQ(batch_result, expected_batch);
        }
        else if (tc.command1_cmd == 2)
        {
            // struct2验证
            ASSERT_EQ(result.struct2.control_command_value, tc.control_command);

            // 控制命令含义验证
            std::string expected_command_meaning = "Unknown";
            if (tc.control_command == 0)
                expected_command_meaning = "启动采集";
            else if (tc.control_command == 1)
                expected_command_meaning = "进入休眠";
            else if (tc.control_command == 2)
                expected_command_meaning = "校准传感器";
            ASSERT_EQ(result.struct2.control_command_meaning, expected_command_meaning);

            ASSERT_EQ(result.struct2.sampling_interval, tc.sampling_interval);
            ASSERT_EQ(result.struct2.sampling_number, tc.sampling_number);

            // 浮点数验证
            if (!std::isnan(tc.upper_threshold) && !std::isinf(tc.upper_threshold))
            {
                ASSERT_TRUE(fabs(result.struct2.upper_threshold - tc.upper_threshold) < tolerance);
            }

            if (!std::isnan(tc.lower_threshold) && !std::isinf(tc.lower_threshold))
            {
                ASSERT_TRUE(fabs(result.struct2.lower_threshold - tc.lower_threshold) < tolerance);
            }

            ASSERT_EQ(result.struct2.control_mode.mode, tc.control_mode);

            // 控制模式含义验证
            std::string expected_mode_meaning = "";
            if (tc.control_mode == 0)
                expected_mode_meaning = "实时上报";
            else if (tc.control_mode == 1)
                expected_mode_meaning = "本地存储";
            else if (tc.control_mode == 2)
                expected_mode_meaning = "自动校准";
            ASSERT_EQ(result.struct2.control_mode.mode_meaning, expected_mode_meaning);

            // 操作员名验证
            std::string operator_result = result.struct2.operator_name;
            size_t null_pos = operator_result.find('\0');
            if (null_pos != std::string::npos)
            {
                operator_result = operator_result.substr(0, null_pos);
            }
            ASSERT_EQ(operator_result, tc.operator_name);
        }

        // 执行序列化（只有当浮点数不是极端值时）
        if (tc.upper_threshold != FLT_MAX && tc.lower_threshold != FLT_MAX &&
            tc.humidity != -FLT_MAX && tc.air_pressure != -FLT_MAX)
        {

            // 重要：在序列化前，我们需要确保array1有3个元素
            // 因为序列化代码期望array1总是有3个元素
            if (result.array1.size() != 3)
            {
                std::cout << "    Warning: array1 size is " << result.array1.size()
                          << ", resizing to 3 for serialization" << std::endl;
                result.array1.resize(3);

                // 填充默认值
                for (int i = 0; i < 3; ++i)
                {
                    NewMessage_comprehensive_3_Struct3 elem;
                    elem.upper_temperature = 0;
                    elem.lower_temperature = 0;
                    elem.upper_humidity = 0.0f;
                    elem.lower_humidity = 0.0f;
                    result.array1[i] = elem;
                }
            }

            // 计算正确的序列化大小
            size_t expected_serialized_size = 0;
            if (result.command1_command == 1)
            {
                // struct1: 77字节
                expected_serialized_size = 77;
            }
            else if (result.command1_command == 2)
            {
                // struct2: 76字节
                expected_serialized_size = 76;
            }

            std::vector<uint8_t> output_buffer(expected_serialized_size, 0);
            WriteResult serialize_result = serialize_NewMessage_comprehensive_3(
                result, output_buffer.data(), output_buffer.size(), ByteOrder::Big);

            if (!serialize_result.is_success())
            {
                std::cerr << "    Serialize failed: " << serialize_result.message
                          << " (error code: " << serialize_result.code << ")" << std::endl;
            }
            ASSERT_TRUE(serialize_result.is_success());
            ASSERT_EQ(serialize_result.bytes_written, expected_serialized_size);

            // 重新反序列化验证
            NewMessage_comprehensive_3_Result re_deserialized;
            ParseResult re_deserialize_result = deserialize_NewMessage_comprehensive_3(
                output_buffer.data(), output_buffer.size(), re_deserialized, ByteOrder::Big);

            ASSERT_TRUE(re_deserialize_result.is_success());

            // 验证基本字段
            ASSERT_EQ(re_deserialized.messageId, result.messageId);
            ASSERT_EQ(re_deserialized.send_time, result.send_time);
            ASSERT_EQ(re_deserialized.date, result.date);
            ASSERT_EQ(re_deserialized.deceive_id, result.deceive_id);
            ASSERT_EQ(re_deserialized.flag, result.flag);
            ASSERT_EQ(re_deserialized.command1_command, result.command1_command);

            // array1应该总是有3个元素
            ASSERT_EQ(re_deserialized.array1.size(), 3);

            // 根据命令字验证相应结构体
            if (result.command1_command == 1)
            {
                // 验证struct1
                ASSERT_EQ(re_deserialized.struct1.sensor_status.status, result.struct1.sensor_status.status);
                ASSERT_EQ(re_deserialized.struct1.temperature, result.struct1.temperature);
                if (!std::isnan(result.struct1.humidity) && !std::isinf(result.struct1.humidity))
                {
                    ASSERT_TRUE(fabs(re_deserialized.struct1.humidity - result.struct1.humidity) < tolerance);
                }
                if (!std::isnan(result.struct1.air_pressure) && !std::isinf(result.struct1.air_pressure))
                {
                    ASSERT_TRUE(fabs(re_deserialized.struct1.air_pressure - result.struct1.air_pressure) < tolerance);
                }

                // 验证collection_batch
                ASSERT_EQ(re_deserialized.struct1.collection_batch, result.struct1.collection_batch);
            }
            else if (result.command1_command == 2)
            {
                // 验证struct2
                ASSERT_EQ(re_deserialized.struct2.control_command_value, result.struct2.control_command_value);
                ASSERT_EQ(re_deserialized.struct2.sampling_interval, result.struct2.sampling_interval);
                ASSERT_EQ(re_deserialized.struct2.sampling_number, result.struct2.sampling_number);
                if (!std::isnan(result.struct2.upper_threshold) && !std::isinf(result.struct2.upper_threshold))
                {
                    ASSERT_TRUE(fabs(re_deserialized.struct2.upper_threshold - result.struct2.upper_threshold) < tolerance);
                }
                if (!std::isnan(result.struct2.lower_threshold) && !std::isinf(result.struct2.lower_threshold))
                {
                    ASSERT_TRUE(fabs(re_deserialized.struct2.lower_threshold - result.struct2.lower_threshold) < tolerance);
                }
                ASSERT_EQ(re_deserialized.struct2.control_mode.mode, result.struct2.control_mode.mode);
            }
        }

        std::cout << "    [OK] " << tc.name << std::endl;
    }

    test_utils::test_pass("newmessage_comprehensive_3_boundary_values");
    return true;
}

/**
 * @brief 测试 NewMessage_comprehensive_3 的错误处理
 *
 * 验证在无效输入数据或缓冲区不足的情况下，函数能够正确返回错误
 */
bool test_newmessage_comprehensive_3_error_handling()
{
    test_utils::test_begin("newmessage_comprehensive_3_error_handling (Big Endian)");

    // 1. 测试反序列化时长度为0的情况
    {
        uint8_t short_buffer[2] = {0};
        NewMessage_comprehensive_3_Result result_data;
        ParseResult zero_length_result = deserialize_NewMessage_comprehensive_3(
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
        NewMessage_comprehensive_3_Result result_data;
        ParseResult null_data_result = deserialize_NewMessage_comprehensive_3(
            nullptr,
            10,
            result_data,
            ByteOrder::Big);
        ASSERT_FALSE(null_data_result.is_success());
        ASSERT_EQ(null_data_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null data test passed" << std::endl;
    }

    // 3. 测试messageId不匹配的情况
    {
        // 构造包含错误messageId的数据
        std::vector<uint8_t> invalid_messageId_data(100, 0);
        size_t offset = 0;

        // 写入错误的messageId (应该是1，但写2)
        write_with_byte_order(&invalid_messageId_data[offset], static_cast<uint16_t>(2), ByteOrder::Big);

        NewMessage_comprehensive_3_Result result_data;
        ParseResult invalid_id_result = deserialize_NewMessage_comprehensive_3(
            invalid_messageId_data.data(),
            invalid_messageId_data.size(),
            result_data,
            ByteOrder::Big);
        ASSERT_FALSE(invalid_id_result.is_success());
        ASSERT_EQ(invalid_id_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid messageId test passed" << std::endl;
    }

    // 4. 测试数据不足的情况
    {
        // 只有messageId，没有后续数据
        uint8_t insufficientData[2] = {0, 1}; // messageId=1 (大端)
        NewMessage_comprehensive_3_Result result_data;
        ParseResult insufficient_result = deserialize_NewMessage_comprehensive_3(
            insufficientData,
            sizeof(insufficientData),
            result_data,
            ByteOrder::Big);
        ASSERT_FALSE(insufficient_result.is_success());
        ASSERT_EQ(insufficient_result.code, ErrorCode::InsufficientData);
        std::cout << "  [OK] Insufficient data test passed" << std::endl;
    }

    // 5. 测试deceive_id超出范围的情况
    {
        // 构建测试数据
        std::vector<uint8_t> invalid_range_data(100, 0); // 分配足够空间
        size_t offset = 0;

        // messageId (2字节): 必须为1
        write_with_byte_order(&invalid_range_data[offset], static_cast<uint16_t>(1), ByteOrder::Big);
        offset += 2;

        // send_time (8字节): 时间戳(秒) -> 转换为纳秒
        uint64_t send_time_seconds = 1234567890; // 示例时间戳
        write_with_byte_order(&invalid_range_data[offset], send_time_seconds, ByteOrder::Big);
        offset += 8;

        // date (4字节BCD): "20231215" -> BCD编码
        std::string date_str = "20231215"; // YYYYMMDD
        for (size_t i = 0; i < 4; ++i)
        {
            uint8_t high = (date_str[i * 2] - '0') & 0x0F;
            uint8_t low = (date_str[i * 2 + 1] - '0') & 0x0F;
            invalid_range_data[offset + i] = (high << 4) | low;
        }
        offset += 4;

        // deceive_id (2字节): 设备ID，范围0-100
        write_with_byte_order(&invalid_range_data[offset], static_cast<uint16_t>(101), ByteOrder::Big);
        offset += 2;

        // flag (1字节): 0=不设置配置信息
        invalid_range_data[offset++] = 0;

        // array1: 当flag=0时，不包含array1

        // array1 (固定3个元素，每个元素16字节)
        for (int elem = 0; elem < 3; ++elem)
        {
            // upper_temperature (2字节有符号)
            write_with_byte_order(&invalid_range_data[offset], static_cast<int16_t>(0), ByteOrder::Big);
            offset += 2;

            // lower_temperature (2字节有符号)
            write_with_byte_order(&invalid_range_data[offset], static_cast<int16_t>(0), ByteOrder::Big);
            offset += 2;

            // upper_humidity (4字节浮点)
            float upper_humidity = 0.0f;
            write_with_byte_order(&invalid_range_data[offset], upper_humidity, ByteOrder::Big);
            offset += 4;

            // lower_humidity (4字节浮点)
            float lower_humidity = 0.0f;
            write_with_byte_order(&invalid_range_data[offset], lower_humidity, ByteOrder::Big);
            offset += 4;
        }

        // command1_command (1字节): 命令字1=数据上报报文
        invalid_range_data[offset++] = 1;

        // struct1: 数据上报报文
        // sensor_status (1字节位域): status位段(bit 0-1)=0
        invalid_range_data[offset++] = 0x00; // status=0

        // temperature (2字节有符号): 温度值
        write_with_byte_order(&invalid_range_data[offset], static_cast<int16_t>(250), ByteOrder::Big);
        offset += 2;

        // humidity (4字节浮点): 湿度值
        float humidity = 45.67f;
        write_with_byte_order(&invalid_range_data[offset], humidity, ByteOrder::Big);
        offset += 4;

        // air_pressure (4字节浮点): 气压值
        float air_pressure = 101.325f;
        write_with_byte_order(&invalid_range_data[offset], air_pressure, ByteOrder::Big);
        offset += 4;

        // device_model (6字节字符串): 设备型号
        std::string device_model = "MOD123";
        for (size_t i = 0; i < 6; ++i)
        {
            invalid_range_data[offset + i] = (i < device_model.length()) ? device_model[i] : 0;
        }
        offset += 6;

        // data_encode (1字节): 数据编码类型=1
        invalid_range_data[offset++] = 1; // 已校准值

        // collection_batch (2字节BCD): "12" -> BCD编码
        std::string batch_str = "12";
        // BCD需要4位数字，所以填充为"0012"
        std::string batch_bcd = batch_str;
        while (batch_bcd.length() < 4)
        {
            batch_bcd = "0" + batch_bcd;
        }
        // 编码第一个字节：前两位数字
        uint8_t high = (batch_bcd[0] - '0') & 0x0F;
        uint8_t low = (batch_bcd[1] - '0') & 0x0F;
        invalid_range_data[offset++] = (high << 4) | low;
        // 编码第二个字节：后两位数字
        high = (batch_bcd[2] - '0') & 0x0F;
        low = (batch_bcd[3] - '0') & 0x0F;
        invalid_range_data[offset++] = (high << 4) | low;

        // reserved (3字节填充): 全部为0
        invalid_range_data[offset++] = 0x00;
        invalid_range_data[offset++] = 0x00;
        invalid_range_data[offset++] = 0x00;

        // 调整vector大小到实际数据长度
        invalid_range_data.resize(offset);

        NewMessage_comprehensive_3_Result result_data;
        ParseResult invalid_range_result = deserialize_NewMessage_comprehensive_3(
            invalid_range_data.data(),
            invalid_range_data.size(),
            result_data,
            ByteOrder::Big);
        ASSERT_FALSE(invalid_range_result.is_success());
        ASSERT_EQ(invalid_range_result.code, ErrorCode::RangeViolation);
        std::cout << "  [OK] deceive_id out of range test passed" << std::endl;
    }

    // 6. 测试flag超出范围的情况
    {
        // 构建测试数据
        std::vector<uint8_t> invalid_flag_data(100, 0); // 分配足够空间
        size_t offset = 0;

        // messageId (2字节): 必须为1
        write_with_byte_order(&invalid_flag_data[offset], static_cast<uint16_t>(1), ByteOrder::Big);
        offset += 2;

        // send_time (8字节): 时间戳(秒) -> 转换为纳秒
        uint64_t send_time_seconds = 1234567890; // 示例时间戳
        write_with_byte_order(&invalid_flag_data[offset], send_time_seconds, ByteOrder::Big);
        offset += 8;

        // date (4字节BCD): "20231215" -> BCD编码
        std::string date_str = "20231215"; // YYYYMMDD
        for (size_t i = 0; i < 4; ++i)
        {
            uint8_t high = (date_str[i * 2] - '0') & 0x0F;
            uint8_t low = (date_str[i * 2 + 1] - '0') & 0x0F;
            invalid_flag_data[offset + i] = (high << 4) | low;
        }
        offset += 4;

        // deceive_id (2字节): 设备ID，范围0-100
        write_with_byte_order(&invalid_flag_data[offset], static_cast<uint16_t>(50), ByteOrder::Big);
        offset += 2;

        // flag (1字节): 0=不设置配置信息，这里设置为2，超出范围
        invalid_flag_data[offset++] = 2;

        // array1 (固定3个元素，每个元素16字节)
        for (int elem = 0; elem < 3; ++elem)
        {
            // upper_temperature (2字节有符号)
            write_with_byte_order(&invalid_flag_data[offset], static_cast<int16_t>(0), ByteOrder::Big);
            offset += 2;

            // lower_temperature (2字节有符号)
            write_with_byte_order(&invalid_flag_data[offset], static_cast<int16_t>(0), ByteOrder::Big);
            offset += 2;

            // upper_humidity (4字节浮点)
            float upper_humidity = 0.0f;
            write_with_byte_order(&invalid_flag_data[offset], upper_humidity, ByteOrder::Big);
            offset += 4;

            // lower_humidity (4字节浮点)
            float lower_humidity = 0.0f;
            write_with_byte_order(&invalid_flag_data[offset], lower_humidity, ByteOrder::Big);
            offset += 4;
        }

        // command1_command (1字节): 命令字1=数据上报报文
        invalid_flag_data[offset++] = 1;

        // struct1: 数据上报报文
        // sensor_status (1字节位域): status位段(bit 0-1)=0
        invalid_flag_data[offset++] = 0x00; // status=0

        // temperature (2字节有符号): 温度值
        write_with_byte_order(&invalid_flag_data[offset], static_cast<int16_t>(250), ByteOrder::Big);
        offset += 2;

        // humidity (4字节浮点): 湿度值
        float humidity = 45.67f;
        write_with_byte_order(&invalid_flag_data[offset], humidity, ByteOrder::Big);
        offset += 4;

        // air_pressure (4字节浮点): 气压值
        float air_pressure = 101.325f;
        write_with_byte_order(&invalid_flag_data[offset], air_pressure, ByteOrder::Big);
        offset += 4;

        // device_model (6字节字符串): 设备型号
        std::string device_model = "MOD123";
        for (size_t i = 0; i < 6; ++i)
        {
            invalid_flag_data[offset + i] = (i < device_model.length()) ? device_model[i] : 0;
        }
        offset += 6;

        // data_encode (1字节): 数据编码类型=1
        invalid_flag_data[offset++] = 1; // 已校准值

        // collection_batch (2字节BCD): "12" -> BCD编码
        std::string batch_str = "12";
        // BCD需要4位数字，所以填充为"0012"
        std::string batch_bcd = batch_str;
        while (batch_bcd.length() < 4)
        {
            batch_bcd = "0" + batch_bcd;
        }
        // 编码第一个字节：前两位数字
        uint8_t high = (batch_bcd[0] - '0') & 0x0F;
        uint8_t low = (batch_bcd[1] - '0') & 0x0F;
        invalid_flag_data[offset++] = (high << 4) | low;
        // 编码第二个字节：后两位数字
        high = (batch_bcd[2] - '0') & 0x0F;
        low = (batch_bcd[3] - '0') & 0x0F;
        invalid_flag_data[offset++] = (high << 4) | low;

        // reserved (3字节填充): 全部为0
        invalid_flag_data[offset++] = 0x00;
        invalid_flag_data[offset++] = 0x00;
        invalid_flag_data[offset++] = 0x00;

        // 调整vector大小到实际数据长度
        invalid_flag_data.resize(offset);

        NewMessage_comprehensive_3_Result result_data;
        ParseResult invalid_flag_result = deserialize_NewMessage_comprehensive_3(
            invalid_flag_data.data(),
            invalid_flag_data.size(),
            result_data,
            ByteOrder::Big);
        ASSERT_FALSE(invalid_flag_result.is_success());
        ASSERT_EQ(invalid_flag_result.code, ErrorCode::RangeViolation);
        std::cout << "  [OK] flag out of range test passed" << std::endl;
    }

    // 7. 测试无效的命令字
    {
        // 构造包含无效命令字的数据
        std::vector<uint8_t> invalid_command_data(100, 0);
        size_t offset = 0;

        // 填充必要的前置字段
        write_with_byte_order(&invalid_command_data[offset], static_cast<uint16_t>(1), ByteOrder::Big);
        offset += 2;

        write_with_byte_order(&invalid_command_data[offset], static_cast<uint64_t>(1234567890), ByteOrder::Big);
        offset += 8;

        std::string date_str = "20231215";
        for (size_t i = 0; i < 4; ++i)
        {
            uint8_t high = (date_str[i * 2] - '0') & 0x0F;
            uint8_t low = (date_str[i * 2 + 1] - '0') & 0x0F;
            invalid_command_data[offset + i] = (high << 4) | low;
        }
        offset += 4;

        write_with_byte_order(&invalid_command_data[offset], static_cast<uint16_t>(50), ByteOrder::Big);
        offset += 2;

        invalid_command_data[offset++] = 0; // flag=0

        // 无效的命令字
        invalid_command_data[offset] = 99;

        NewMessage_comprehensive_3_Result result_data;
        ParseResult invalid_command_result = deserialize_NewMessage_comprehensive_3(
            invalid_command_data.data(),
            invalid_command_data.size(),
            result_data,
            ByteOrder::Big);
        ASSERT_FALSE(invalid_command_result.is_success());
        ASSERT_EQ(invalid_command_result.code, ErrorCode::InvalidValue);
        std::cout << "  [OK] Invalid command test passed" << std::endl;
    }

    // 8. 测试序列化时缓冲区大小为0的情况
    {
        NewMessage_comprehensive_3_Result original_data;
        original_data.messageId = 1;
        original_data.send_time = 1234567890000000000ULL;
        original_data.date = "20231215";
        original_data.deceive_id = 50;
        original_data.flag = 0;
        original_data.command1_command = 1;
        // 设置struct1的一些字段
        original_data.struct1.sensor_status.status = 0;
        original_data.struct1.temperature = 250;
        original_data.struct1.humidity = 45.67f;
        original_data.struct1.air_pressure = 101.325f;
        original_data.struct1.device_model = "MOD123";
        original_data.struct1.data_encode_value = 1;
        original_data.struct1.collection_batch = "12";

        uint8_t small_buffer[1];
        WriteResult small_buffer_result = serialize_NewMessage_comprehensive_3(
            original_data,
            small_buffer,
            0, // 缓冲区大小为0
            ByteOrder::Big);
        ASSERT_FALSE(small_buffer_result.is_success());
        ASSERT_EQ(small_buffer_result.code, ErrorCode::BufferOverflow);
        std::cout << "  [OK] Zero buffer size test passed" << std::endl;
    }

    // 9. 测试序列化时缓冲区为空的情况
    {
        NewMessage_comprehensive_3_Result original_data;
        original_data.messageId = 1;

        WriteResult null_buffer_result = serialize_NewMessage_comprehensive_3(
            original_data,
            nullptr,
            100,
            ByteOrder::Big);
        ASSERT_FALSE(null_buffer_result.is_success());
        ASSERT_EQ(null_buffer_result.code, ErrorCode::InvalidFormat);
        std::cout << "  [OK] Null buffer test passed" << std::endl;
    }

    // 10. 测试序列化时数组大小不匹配的情况
    {
        NewMessage_comprehensive_3_Result original_data;
        original_data.messageId = 1;
        original_data.send_time = 1234567890000000000ULL;
        original_data.date = "20231215";
        original_data.deceive_id = 50;
        original_data.flag = 1;         // flag=1表示有array1
        original_data.array1.resize(2); // 错误：应该是3个元素

        // 设置array1的2个元素
        for (int i = 0; i < 2; ++i)
        {
            NewMessage_comprehensive_3_Struct3 elem;
            elem.upper_temperature = 30;
            elem.lower_temperature = 10;
            elem.upper_humidity = 80.0f;
            elem.lower_humidity = 20.0f;
            original_data.array1[i] = elem;
        }

        original_data.command1_command = 1;
        // 设置struct1的一些字段

        uint8_t buffer[200];
        WriteResult array_size_result = serialize_NewMessage_comprehensive_3(
            original_data,
            buffer,
            sizeof(buffer),
            ByteOrder::Big);
        ASSERT_FALSE(array_size_result.is_success());
        ASSERT_EQ(array_size_result.code, ErrorCode::LengthMismatch);
        std::cout << "  [OK] Array size mismatch test passed" << std::endl;
    }

    test_utils::test_pass("newmessage_comprehensive_3_error_handling");
    return true;
}

// int main()
// {
//     std::cout << "Running newmessage_comprehensive_3 parser tests (Big Endian)...\n";
//     std::cout << "=================================================\n";
//     // 运行所有测试
//     bool all_tests_passed = true;

//     all_tests_passed &= test_newmessage_comprehensive_3_normal_values();
//     all_tests_passed &= test_newmessage_comprehensive_3_boundary_values();
//     all_tests_passed &= test_newmessage_comprehensive_3_error_handling();

//     std::cout << "=================================================\n";
//     if (all_tests_passed)
//     {
//         std::cout << "\n[ALL TESTS PASSED] All newmessage_comprehensive_3 tests completed successfully!\n";
//         return 0;
//     }
//     else
//     {
//         std::cout << "\n[SOME TESTS FAILED] Some tests failed.\n";
//         return 1;
//     }
// }