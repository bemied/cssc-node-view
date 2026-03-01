#include <iostream>
#include <vector>
#include <string>
#include <functional>  // 用于 std::function
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>       // 用于浮点数比较中的 std::abs
#include <limits>      // 用于 std::numeric_limits
#include <sstream>     // 用于字符串流
#include <iomanip>     // 用于格式化输出
#include <stdexcept>   // 用于异常处理
#include <memory>      // 用于智能指针
// 包含各个模块的测试函数声明

// test_protocol_common.cpp 所有测试的函数声明
bool test_DeserializeResult();
bool test_DeserializeResult_param();
bool test_DeserializeResult_success_factory();
bool test_DeserializeContext_default_and_remaining();
bool test_DeserializeContext_has_bytes_behavior();
bool test_DeserializeContext_advance_and_bits();
bool test_SerializeResult();
bool test_SerializeResult_param();
bool test_SerializeResult_is_success();
bool test_SerializeContext_default_and_remaining();
bool test_SerializeContext_has_space_behavior();
bool test_SerializeContext_advance_and_bits();
bool test_is_system_little_endian();
bool test_reverse_bytes_integer_types();
bool test_reverse_bytes_float_types();
bool test_read_with_byte_order();
bool test_write_with_byte_order();
bool test_read_write_with_byte_order();
bool test_get_error_message();
bool test_deserialize_unsigned_int_generic();
bool test_deserialize_signed_int_generic();
bool test_deserialize_float_generic();
bool test_deserialize_bcd_generic();
bool test_deserialize_string_generic_little_endian();
bool test_deserialize_string_generic_big_endian();
bool test_skip_padding_generic();
bool test_skip_bits_generic();
bool test_validate_range_single();
bool test_validate_multi_range();
bool test_serialize_unsigned_int_generic();
bool test_serialize_signed_int_generic();
bool test_serialize_float_generic();
bool test_serialize_bcd_generic();
bool test_serialize_string_generic();
bool test_write_padding_generic();
bool test_write_padding_bits_generic();

// test_protocol_checksum.cpp 所有测试的函数声明
bool test_Checksum_Sum();
bool test_Checksum_XOR();
bool test_Checksum_CRC();
bool test_Checksum_CRC16_Modbus();

// test_protocol_timestamp.cpp 所有测试的函数声明
bool test_seconds_to_nanos();
bool test_millis_to_nanos();
bool test_micros_to_nanos();
bool test_nanos_to_nanos_parse();
bool test_nanos_to_nanos_serialize();
bool test_day_millis_to_nanos();
bool test_day_0_1_millis_to_nanos();
bool test_nanos_to_seconds();
bool test_nanos_to_millis();
bool test_nanos_to_micros();
bool test_nanos_to_day_millis();
bool test_nanos_to_day_0_1_millis();

// 测试管理器类
class TestManager {
public:
    struct TestModule {
        std::string name;
        std::vector<std::pair<std::string, std::function<bool()>>> tests;
    };

    TestManager() {
        // 注册协议通用模块测试
        TestModule common_tests = {
            "protocol_common",
            {
                // DeserializeResult 测试
                {"test_DeserializeResult", test_DeserializeResult},
                {"test_DeserializeResult_param", test_DeserializeResult_param},
                {"test_DeserializeResult_success_factory", test_DeserializeResult_success_factory},
                
                // DeserializeContext 测试
                {"test_DeserializeContext_default_and_remaining", test_DeserializeContext_default_and_remaining},
                {"test_DeserializeContext_has_bytes_behavior", test_DeserializeContext_has_bytes_behavior},
                {"test_DeserializeContext_advance_and_bits", test_DeserializeContext_advance_and_bits},
                
                // SerializeResult 测试
                {"test_SerializeResult", test_SerializeResult},
                {"test_SerializeResult_param", test_SerializeResult_param},
                {"test_SerializeResult_is_success", test_SerializeResult_is_success},
                
                // SerializeContext 测试
                {"test_SerializeContext_default_and_remaining", test_SerializeContext_default_and_remaining},
                {"test_SerializeContext_has_space_behavior", test_SerializeContext_has_space_behavior},
                {"test_SerializeContext_advance_and_bits", test_SerializeContext_advance_and_bits},
                
                // 字节序转换测试
                {"test_is_system_little_endian", test_is_system_little_endian},
                {"test_reverse_bytes_integer_types", test_reverse_bytes_integer_types},
                {"test_reverse_bytes_float_types", test_reverse_bytes_float_types},
                {"test_read_with_byte_order", test_read_with_byte_order},
                {"test_write_with_byte_order", test_write_with_byte_order},
                {"test_read_write_with_byte_order", test_read_write_with_byte_order},
                
                // 错误消息测试
                {"test_get_error_message", test_get_error_message},
                
                // 反序列化函数测试
                {"test_deserialize_unsigned_int_generic", test_deserialize_unsigned_int_generic},
                {"test_deserialize_signed_int_generic", test_deserialize_signed_int_generic},
                {"test_deserialize_float_generic", test_deserialize_float_generic},
                {"test_deserialize_bcd_generic", test_deserialize_bcd_generic},
                {"test_deserialize_string_generic_little_endian", test_deserialize_string_generic_little_endian},
                {"test_deserialize_string_generic_big_endian", test_deserialize_string_generic_big_endian},
                {"test_skip_padding_generic", test_skip_padding_generic},
                {"test_skip_bits_generic", test_skip_bits_generic},
                {"test_validate_range_single", test_validate_range_single},
                {"test_validate_multi_range", test_validate_multi_range},
                
                // 序列化函数测试
                {"test_serialize_unsigned_int_generic", test_serialize_unsigned_int_generic},
                {"test_serialize_signed_int_generic", test_serialize_signed_int_generic},
                {"test_serialize_float_generic", test_serialize_float_generic},
                {"test_serialize_bcd_generic", test_serialize_bcd_generic},
                {"test_serialize_string_generic", test_serialize_string_generic},
                {"test_write_padding_generic", test_write_padding_generic},
                {"test_write_padding_bits_generic", test_write_padding_bits_generic},
            }
        };
        modules_.push_back(common_tests);

        // 注册校验和模块测试
        TestModule checksum_tests = {
            "protocol_checksum",
            {
                {"test_Checksum_Sum", test_Checksum_Sum},
                {"test_Checksum_XOR", test_Checksum_XOR},
                {"test_Checksum_CRC", test_Checksum_CRC},
                {"test_Checksum_CRC16_Modbus", test_Checksum_CRC16_Modbus},
            }
        };
        modules_.push_back(checksum_tests);

        // 注册时间戳模块测试
        TestModule timestamp_tests = {
            "protocol_timestamp",
            {
                // 从协议单位到纳秒解析函数测试
                {"test_seconds_to_nanos", test_seconds_to_nanos},
                {"test_millis_to_nanos", test_millis_to_nanos},
                {"test_micros_to_nanos", test_micros_to_nanos},
                {"test_nanos_to_nanos_parse", test_nanos_to_nanos_parse},
                {"test_nanos_to_nanos_serialize", test_nanos_to_nanos_serialize},
                {"test_day_millis_to_nanos", test_day_millis_to_nanos},
                {"test_day_0_1_millis_to_nanos", test_day_0_1_millis_to_nanos},
                
                // 从纳秒到协议单位序列化函数测试
                {"test_nanos_to_seconds", test_nanos_to_seconds},
                {"test_nanos_to_millis", test_nanos_to_millis},
                {"test_nanos_to_micros", test_nanos_to_micros},
                {"test_nanos_to_day_millis", test_nanos_to_day_millis},
                {"test_nanos_to_day_0_1_millis", test_nanos_to_day_0_1_millis},
            }
        };
        modules_.push_back(timestamp_tests);
    }

    // 运行所有模块测试
    int run_all_tests() {
        std::cout << "========================================\n";
        std::cout << "Protocol Parser Framework - 完整测试套件\n";
        std::cout << "========================================\n\n";

        int total_fail_count = 0;
        int total_tests = 0;
        int total_passed = 0;

        for (const auto& module : modules_) {
            std::cout << "\n模块测试: " << module.name << "\n";
            std::cout << "========================================\n";

            int module_fail_count = 0;
            int module_tests = module.tests.size();

            for (const auto& test : module.tests) {
                std::cout << "运行: " << test.first << "\n";
                
                try {
                    if (test.second()) {
                        std::cout << "[PASS] " << test.first << "\n";
                        total_passed++;
                    } else {
                        std::cout << "[FAIL] " << test.first << "\n";
                        module_fail_count++;
                        total_fail_count++;
                    }
                } catch (const std::exception& e) {
                    std::cerr << "[EXCEPTION] " << test.first 
                             << " - " << e.what() << "\n";
                    module_fail_count++;
                    total_fail_count++;
                }
                
                total_tests++;
            }

            std::cout << "----------------------------------------\n";
            std::cout << module.name << " 模块结果: \n";
            std::cout << "  测试总数: " << module_tests << "\n";
            std::cout << "  失败: " << module_fail_count << "\n";
            std::cout << "  成功率: " 
                     << (module_tests > 0 ? 
                         ((module_tests - module_fail_count) * 100.0 / module_tests) : 0.0)
                     << "%\n";
            std::cout << "========================================\n";
        }

        // 打印总体结果
        std::cout << "\n========================================\n";
        std::cout << "测试套件总体结果:\n";
        std::cout << "========================================\n";
        std::cout << "总测试用例: " << total_tests << "\n";
        std::cout << "通过: " << total_passed << "\n";
        std::cout << "失败: " << total_fail_count << "\n";
        std::cout << "成功率: " << (total_tests > 0 ? 
            (total_passed * 100.0 / total_tests) : 0.0) << "%\n";
        std::cout << "========================================\n\n";

        if (total_fail_count == 0) {
            std::cout << "🎉 恭喜！所有测试用例全部通过！\n";
        } else {
            std::cout << "⚠️  有 " << total_fail_count << " 个测试用例失败，请检查相关问题。\n";
        }

        return total_fail_count;
    }

    // 运行特定模块测试
    int run_module(const std::string& module_name) {
        for (const auto& module : modules_) {
            if (module.name == module_name) {
                std::cout << "\n运行模块测试: " << module.name << "\n";
                std::cout << "========================================\n";

                int fail_count = 0;
                int total_tests = module.tests.size();

                for (const auto& test : module.tests) {
                    std::cout << "运行: " << test.first << "\n";
                    
                    try {
                        if (test.second()) {
                            std::cout << "[PASS] " << test.first << "\n";
                        } else {
                            std::cout << "[FAIL] " << test.first << "\n";
                            fail_count++;
                        }
                    } catch (const std::exception& e) {
                        std::cerr << "[EXCEPTION] " << test.first 
                                 << " - " << e.what() << "\n";
                        fail_count++;
                    }
                }

                std::cout << "========================================\n";
                std::cout << "模块 " << module.name << " 测试完成:\n";
                std::cout << "总测试: " << total_tests << "\n";
                std::cout << "失败: " << fail_count << "\n";
                std::cout << "成功率: " << (total_tests > 0 ? 
                    ((total_tests - fail_count) * 100.0 / total_tests) : 0.0) << "%\n";
                std::cout << "========================================\n\n";

                return fail_count;
            }
        }

        std::cerr << "错误: 未找到模块 '" << module_name << "'\n";
        return -1;
    }

    // 列出所有可用模块
    void list_modules() {
        std::cout << "可用的测试模块:\n";
        std::cout << "----------------------------------------\n";
        for (const auto& module : modules_) {
            std::cout << "- " << module.name 
                     << " (" << module.tests.size() << " 个测试用例)\n";
        }
        std::cout << "----------------------------------------\n";
    }

private:
    std::vector<TestModule> modules_;
};

// 帮助信息
void print_usage(const char* program_name) {
    std::cout << "用法: " << program_name << " [选项]\n\n";
    std::cout << "选项:\n";
    std::cout << "  --all          运行所有测试（默认）\n";
    std::cout << "  --common       只运行 protocol_common 模块测试\n";
    std::cout << "  --checksum     只运行 protocol_checksum 模块测试\n";
    std::cout << "  --timestamp    只运行 protocol_timestamp 模块测试\n";
    std::cout << "  --list         列出所有可用测试模块\n";
    std::cout << "  --help         显示此帮助信息\n\n";
    std::cout << "示例:\n";
    std::cout << "  " << program_name << " --all\n";
    std::cout << "  " << program_name << " --common\n";
    std::cout << "  " << program_name << " --checksum --timestamp\n";
}

int main(int argc, char* argv[]) {
    TestManager test_manager;

    // 解析命令行参数
    bool run_all = false;
    bool run_common = false;
    bool run_checksum = false;
    bool run_timestamp = false;
    bool list_modules = false;
    bool show_help = false;

    if (argc == 1) {
        // 没有参数时默认运行所有测试
        run_all = true;
    } else {
        for (int i = 1; i < argc; i++) {
            std::string arg = argv[i];
            
            if (arg == "--all") {
                run_all = true;
            } else if (arg == "--common") {
                run_common = true;
            } else if (arg == "--checksum") {
                run_checksum = true;
            } else if (arg == "--timestamp") {
                run_timestamp = true;
            } else if (arg == "--list") {
                list_modules = true;
            } else if (arg == "--help" || arg == "-h") {
                show_help = true;
            } else {
                std::cerr << "错误: 未知参数 '" << arg << "'\n";
                print_usage(argv[0]);
                return 1;
            }
        }
    }

    if (show_help) {
        print_usage(argv[0]);
        return 0;
    }

    if (list_modules) {
        test_manager.list_modules();
        return 0;
    }

    int fail_count = 0;

    if (run_all) {
        fail_count = test_manager.run_all_tests();
    } else {
        if (run_common) {
            fail_count += test_manager.run_module("protocol_common");
        }
        if (run_checksum) {
            fail_count += test_manager.run_module("protocol_checksum");
        }
        if (run_timestamp) {
            fail_count += test_manager.run_module("protocol_timestamp");
        }
        
        // 如果没有指定任何模块，默认运行所有
        if (!run_common && !run_checksum && !run_timestamp) {
            fail_count = test_manager.run_all_tests();
        }
    }

    return fail_count > 0 ? 1 : 0;
}