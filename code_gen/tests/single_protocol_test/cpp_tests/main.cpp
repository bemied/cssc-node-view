// main.cpp (更新部分)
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

// 数组字段array 所有测试的函数声明
bool test_newmessage_array_1_normal_values();
bool test_newmessage_array_1_boundary_values();
bool test_newmessage_array_1_error_handling();

// test_newmessage_array_2_codec.cpp 中的函数
bool test_newmessage_array_2_normal_values();
bool test_newmessage_array_2_boundary_values();
bool test_newmessage_array_2_error_handling();

// test_newmessage_array_3_codec.cpp 中的函数
bool test_newmessage_array_3_normal_values();
bool test_newmessage_array_3_boundary_values();
bool test_newmessage_array_3_error_handling();

// test_newmessage_array_4_codec.cpp 中的函数
bool test_newmessage_array_4_normal_values();
bool test_newmessage_array_4_boundary_values();
bool test_newmessage_array_4_error_handling();

// test_newmessage_array_5_codec.cpp 中的函数
bool test_newmessage_array_5_normal_values();
bool test_newmessage_array_5_boundary_values();
bool test_newmessage_array_5_error_handling();

// test_newmessage_array_6_codec.cpp 中的函数
bool test_newmessage_array_6_normal_values();
bool test_newmessage_array_6_boundary_values();
bool test_newmessage_array_6_error_handling();

// test_newmessage_array_7_codec.cpp 中的函数
bool test_newmessage_array_7_1byte_equals_1();
bool test_newmessage_array_7_1byte_equals_2();
bool test_newmessage_array_7_1byte_equals_3();
bool test_newmessage_array_7_1byte_other_value();
bool test_newmessage_array_7_error_handling();

// test_newmessage_array_8_codec.cpp 中的函数
bool test_newmessage_array_8_1byte_equals_1();
bool test_newmessage_array_8_1byte_equals_2();
bool test_newmessage_array_8_1byte_equals_3();
bool test_newmessage_array_8_1byte_other_value();
bool test_newmessage_array_8_error_handling();

// test_newmessage_array_9_codec.cpp 中的函数
bool test_newmessage_array_9_normal_values();
bool test_newmessage_array_9_boundary_values();
bool test_newmessage_array_9_error_handling();

// test_newmessage_array_10_codec.cpp 中的函数
bool test_newmessage_array_10_normal_values();
bool test_newmessage_array_10_boundary_values();
bool test_newmessage_array_10_error_handling();

// test_newmessage_array_11_codec.cpp 中的函数
bool test_newmessage_array_11_1byte_equals_0();
bool test_newmessage_array_11_1byte_equals_1();
bool test_newmessage_array_11_1byte_equals_3();
bool test_newmessage_array_11_boundary_values();
bool test_newmessage_array_11_error_handling();

// test_newmessage_array_12_codec.cpp 中的函数
bool test_newmessage_array_12_1byte_equals_0();
bool test_newmessage_array_12_1byte_equals_1();
bool test_newmessage_array_12_1byte_equals_3();
bool test_newmessage_array_12_boundary_values();
bool test_newmessage_array_12_error_handling();

// test_newmessage_array_13_codec.cpp 中的函数
bool test_newmessage_array_13_1byte_equals_1();
bool test_newmessage_array_13_1byte_equals_4();
bool test_newmessage_array_13_1byte_other_value();
bool test_newmessage_array_13_string_padding();
bool test_newmessage_array_13_error_handling();

// test_newmessage_array_14_codec.cpp 中的函数（小端序条件数组）
bool test_newmessage_array_14_1byte_equals_1();
bool test_newmessage_array_14_1byte_equals_4();
bool test_newmessage_array_14_1byte_other_value();
bool test_newmessage_array_14_string_padding();
bool test_newmessage_array_14_error_handling();

// test_newmessage_array_15_codec.cpp 中的函数（大端序复杂数组）
bool test_newmessage_array_15_basic();
bool test_newmessage_array_15_timestamp_boundary();
bool test_newmessage_array_15_bitfield_enum_combinations();
bool test_newmessage_array_15_boundary_values();
bool test_newmessage_array_15_error_handling();

// test_newmessage_array_16_codec.cpp 中的函数（小端序复杂数组）
bool test_newmessage_array_16_basic();
bool test_newmessage_array_16_timestamp_boundary();
bool test_newmessage_array_16_bitfield_enum_combinations();
bool test_newmessage_array_16_boundary_values();
bool test_newmessage_array_16_error_handling();

// test_newmessage_array_19_codec.cpp 中的函数
bool test_newmessage_array_19_normal_values();
bool test_newmessage_array_19_error_handling();

// test_newmessage_array_20_codec.cpp 中的函数
bool test_newmessage_array_20_normal_values();
bool test_newmessage_array_20_error_handling();

// test_newmessage_array_21_codec.cpp 中的函数
bool test_newmessage_array_21_normal_values();
bool test_newmessage_array_21_boundary_values();
bool test_newmessage_array_21_error_handling();

// test_newmessage_array_22_codec.cpp 中的函数
bool test_newmessage_array_22_normal_values();
bool test_newmessage_array_22_boundary_values();
bool test_newmessage_array_22_error_handling();

// bcd字段 所有测试的函数声明
// test_newmessage_bcd_1_codec.cpp 中的函数
bool test_newmessage_bcd_1_normal();
bool test_newmessage_bcd_1_with_leading_zeros();
bool test_newmessage_bcd_1_max_values();
bool test_newmessage_bcd_1_invalid_bcd();
bool test_newmessage_bcd_1_insufficient_data();
bool test_newmessage_bcd_1_string_too_long();
bool test_newmessage_bcd_1_error_handling();
bool test_newmessage_bcd_1_empty_string();

// test_newmessage_bcd_2_codec.cpp 中的函数
bool test_newmessage_bcd_2_normal();
bool test_newmessage_bcd_2_with_leading_zeros();
bool test_newmessage_bcd_2_max_values();
bool test_newmessage_bcd_2_invalid_bcd();
bool test_newmessage_bcd_2_insufficient_data();
bool test_newmessage_bcd_2_string_too_long();
bool test_newmessage_bcd_2_error_handling();
bool test_newmessage_bcd_2_empty_string();

// test_newmessage_bcd_3_codec.cpp 中的函数
bool test_newmessage_bcd_3_normal_values();
bool test_newmessage_bcd_3_boundary_values();
bool test_newmessage_bcd_3_out_of_range_values();
bool test_newmessage_bcd_3_error_handling();

// test_newmessage_bcd_4_codec.cpp 中的函数
bool test_newmessage_bcd_4_normal_values();
bool test_newmessage_bcd_4_boundary_values();
bool test_newmessage_bcd_4_out_of_range_values();
bool test_newmessage_bcd_4_error_handling();
bool test_newmessage_bcd_4_byte_order_behavior();

// test_newmessage_bcd_5_codec.cpp 中的函数
bool test_newmessage_bcd_5_4byte_equals_1();
bool test_newmessage_bcd_5_4byte_equals_2();
bool test_newmessage_bcd_5_4byte_equals_4();
bool test_newmessage_bcd_5_4byte_equals_8();
bool test_newmessage_bcd_5_4byte_other_value();
bool test_newmessage_bcd_5_bcd_validation();
bool test_newmessage_bcd_5_error_handling();

// test_newmessage_bcd_6_codec.cpp 中的函数
bool test_newmessage_bcd_6_4byte_equals_1();
bool test_newmessage_bcd_6_4byte_equals_2();
bool test_newmessage_bcd_6_4byte_equals_4();
bool test_newmessage_bcd_6_4byte_equals_8();
bool test_newmessage_bcd_6_4byte_other_value();
bool test_newmessage_bcd_6_bcd_validation();
bool test_newmessage_bcd_6_error_handling();
bool test_newmessage_bcd_6_default_byte_order();

// test_newmessage_bcd_7_codec.cpp 中的函数
bool test_newmessage_bcd_7_4byte_equals_1();
bool test_newmessage_bcd_7_4byte_equals_2();
bool test_newmessage_bcd_7_4byte_equals_4();
bool test_newmessage_bcd_7_4byte_equals_8();
bool test_newmessage_bcd_7_4byte_other_value();
bool test_newmessage_bcd_7_out_of_range_values();
bool test_newmessage_bcd_7_boundary_values();
bool test_newmessage_bcd_7_error_handling();

// test_newmessage_bcd_8_codec.cpp 中的函数
bool test_newmessage_bcd_8_4byte_equals_1();
bool test_newmessage_bcd_8_4byte_equals_2();
bool test_newmessage_bcd_8_4byte_equals_4();
bool test_newmessage_bcd_8_4byte_equals_8();
bool test_newmessage_bcd_8_4byte_other_value();
bool test_newmessage_bcd_8_out_of_range_values();
bool test_newmessage_bcd_8_boundary_values();
bool test_newmessage_bcd_8_error_handling();

// 位域字段bitfield 所有测试的函数声明
// test_newmessage_bitfield_1_codec.cpp 中的函数
bool test_newmessage_bitfield_1_normal_values();
bool test_newmessage_bitfield_1_boundary_values();
bool test_newmessage_bitfield_1_reserved_bits();
bool test_newmessage_bitfield_1_error_handling();

// test_newmessage_bitfield_2_codec.cpp 中的函数
bool test_newmessage_bitfield_2_normal_values();
bool test_newmessage_bitfield_2_boundary_values();
bool test_newmessage_bitfield_2_reserved_bits();
bool test_newmessage_bitfield_2_value_mapping();
bool test_newmessage_bitfield_2_error_handling();

// test_newmessage_bitfield_3_codec.cpp 中的函数
bool test_newmessage_bitfield_3_1byte_equals_1();
bool test_newmessage_bitfield_3_1byte_equals_2();
bool test_newmessage_bitfield_3_1byte_other_value();
bool test_newmessage_bitfield_3_bitfield_1byte_variations();
bool test_newmessage_bitfield_3_bitfield_2byte_variations();
bool test_newmessage_bitfield_3_error_handling();

// test_newmessage_bitfield_4_codec.cpp 中的函数
bool test_newmessage_bitfield_4_1byte_equals_1();
bool test_newmessage_bitfield_4_1byte_equals_2();
bool test_newmessage_bitfield_4_1byte_other_value();
bool test_newmessage_bitfield_4_bitfield_1byte_variations();
bool test_newmessage_bitfield_4_bitfield_2byte_variations();
bool test_newmessage_bitfield_4_error_handling();

// test_newmessage_bitfield_5_codec.cpp 中的函数
bool test_newmessage_bitfield_5_normal_values();
bool test_newmessage_bitfield_5_boundary_values();
bool test_newmessage_bitfield_5_reserved_bits();
bool test_newmessage_bitfield_5_error_handling();

// test_newmessage_bitfield_6_codec.cpp 中的函数
bool test_newmessage_bitfield_6_normal_values();
bool test_newmessage_bitfield_6_boundary_values();
bool test_newmessage_bitfield_6_reserved_bits();
bool test_newmessage_bitfield_6_error_handling();
bool test_newmessage_bitfield_6_byte_order();

// 命令字字段commandword 所有测试的函数声明
// test_newmessage_command_1_codec.cpp 中的函数
bool test_newmessage_command_1_normal_values();
bool test_newmessage_command_1_boundary_values();
bool test_newmessage_command_1_error_handling();
bool test_newmessage_command_1_all_combinations();

// test_newmessage_command_2_codec.cpp 中的函数
bool test_newmessage_command_2_normal_values();
bool test_newmessage_command_2_boundary_values();
bool test_newmessage_command_2_error_handling();
bool test_newmessage_command_2_all_combinations();

// test_newmessage_command_3_codec.cpp 中的函数
bool test_newmessage_command_3_normal_values();
bool test_newmessage_command_3_boundary_values();
bool test_newmessage_command_3_error_handling();
bool test_newmessage_command_3_all_combinations();

// test_newmessage_command_4_codec.cpp 中的函数
bool test_newmessage_command_4_normal_values();
bool test_newmessage_command_4_boundary_values();
bool test_newmessage_command_4_error_handling();
bool test_newmessage_command_4_all_combinations();

// test_newmessage_command_5_codec.cpp 中的函数
bool test_newmessage_command_5_case1();
bool test_newmessage_command_5_case2();
bool test_newmessage_command_5_case3();
bool test_newmessage_command_5_case4();
bool test_newmessage_command_5_case5();
bool test_newmessage_command_5_case6();
bool test_newmessage_command_5_error_handling();
bool test_newmessage_command_5_size_calculation();

// test_newmessage_command_6_codec.cpp 中的函数
bool test_newmessage_command_6_case1();
bool test_newmessage_command_6_case2();
bool test_newmessage_command_6_case3();
bool test_newmessage_command_6_case4();
bool test_newmessage_command_6_case5();
bool test_newmessage_command_6_case6();
bool test_newmessage_command_6_error_handling();
bool test_newmessage_command_6_size_calculation();

// test_newmessage_command_7_codec.cpp 中的函数
bool test_newmessage_command_7_case1();
bool test_newmessage_command_7_case2();
bool test_newmessage_command_7_case3();
bool test_newmessage_command_7_case4();
bool test_newmessage_command_7_case5();
bool test_newmessage_command_7_case6();
bool test_newmessage_command_7_error_handling();
bool test_newmessage_command_7_size_calculation();

// test_newmessage_command_8_codec.cpp 中的函数
bool test_newmessage_command_8_case1();
bool test_newmessage_command_8_case2();
bool test_newmessage_command_8_case3();
bool test_newmessage_command_8_case4();
bool test_newmessage_command_8_case5();
bool test_newmessage_command_8_case6();
bool test_newmessage_command_8_error_handling();
bool test_newmessage_command_8_size_calculation();

// test_newmessage_command_9_codec.cpp 中的函数
bool test_newmessage_command_9_normal_values();
bool test_newmessage_command_9_boundary_values();
bool test_newmessage_command_9_error_handling();
bool test_newmessage_command_9_all_combinations();

// test_newmessage_command_10_codec.cpp 中的函数
bool test_newmessage_command_10_normal_values();
bool test_newmessage_command_10_boundary_values();
bool test_newmessage_command_10_error_handling();
bool test_newmessage_command_10_all_combinations();

// test_newmessage_command_11_codec.cpp 中的函数
bool test_newmessage_command_11_normal_values();
bool test_newmessage_command_11_boundary_values();
bool test_newmessage_command_11_error_handling();
bool test_newmessage_command_11_all_combinations();

// test_newmessage_command_12_codec.cpp 中的函数
bool test_newmessage_command_12_normal_values();
bool test_newmessage_command_12_boundary_values();
bool test_newmessage_command_12_error_handling();
bool test_newmessage_command_12_all_combinations();

// test_newmessage_command_13_codec.cpp 中的函数
bool test_newmessage_command_13_normal_values();
bool test_newmessage_command_13_boundary_values();
bool test_newmessage_command_13_error_handling();
bool test_newmessage_command_13_all_combinations();

// test_newmessage_command_14_codec.cpp 中的函数
bool test_newmessage_command_14_normal_values();
bool test_newmessage_command_14_boundary_values();
bool test_newmessage_command_14_error_handling();
bool test_newmessage_command_14_all_combinations();

// test_newmessage_command_15_codec.cpp 中的函数
bool test_newmessage_command_15_normal_values();
bool test_newmessage_command_15_boundary_values();
bool test_newmessage_command_15_error_handling();
bool test_newmessage_command_15_all_combinations();
bool test_newmessage_command_15_various_lengths();

// test_newmessage_command_16_codec.cpp 中的函数
bool test_newmessage_command_16_normal_values();
bool test_newmessage_command_16_boundary_values();
bool test_newmessage_command_16_error_handling();
bool test_newmessage_command_16_all_combinations();
bool test_newmessage_command_16_various_lengths();

// test_newmessage_command_17_codec.cpp 中的函数
bool test_newmessage_command_17_normal_values();
bool test_newmessage_command_17_boundary_values();
bool test_newmessage_command_17_error_handling();
bool test_newmessage_command_17_all_combinations();
bool test_newmessage_command_17_timestamp_conversion();

// test_newmessage_command_18_codec.cpp 中的函数
bool test_newmessage_command_18_normal_values();
bool test_newmessage_command_18_boundary_values();
bool test_newmessage_command_18_error_handling();
bool test_newmessage_command_18_all_combinations();
bool test_newmessage_command_18_timestamp_conversion();

// 编码字段encoding 所有测试的函数声明
// test_newmessage_encode_1_codec.cpp 中的函数
bool test_newmessage_encode_1_normal_values();
bool test_newmessage_encode_1_boundary_values();
bool test_newmessage_encode_1_unknown_values();
bool test_newmessage_encode_1_error_handling();

// test_newmessage_encode_2_codec.cpp 中的函数
bool test_newmessage_encode_2_normal_values();
bool test_newmessage_encode_2_boundary_values();
bool test_newmessage_encode_2_unknown_values();
bool test_newmessage_encode_2_error_handling();

// test_newmessage_encode_3_codec.cpp 中的函数
bool test_newmessage_encode_3_normal_values();
bool test_newmessage_encode_3_boundary_values();
bool test_newmessage_encode_3_unknown_values();
bool test_newmessage_encode_3_error_handling();

// test_newmessage_encode_4_codec.cpp 中的函数
bool test_newmessage_encode_4_normal_values();
bool test_newmessage_encode_4_boundary_values();
bool test_newmessage_encode_4_unknown_values();
bool test_newmessage_encode_4_error_handling();

// test_newmessage_encode_5_codec.cpp 中的函数
bool test_newmessage_encode_5_condition_equals_1();
bool test_newmessage_encode_5_condition_equals_2();
bool test_newmessage_encode_5_condition_equals_4();
bool test_newmessage_encode_5_condition_equals_8();
bool test_newmessage_encode_5_condition_other_value();
bool test_newmessage_encode_5_error_handling();

// test_newmessage_encode_6_codec.cpp 中的函数
bool test_newmessage_encode_6_condition_equals_1();
bool test_newmessage_encode_6_condition_equals_2();
bool test_newmessage_encode_6_condition_equals_4();
bool test_newmessage_encode_6_condition_equals_8();
bool test_newmessage_encode_6_condition_other_value();
bool test_newmessage_encode_6_error_handling();

// 浮点数字段float 所有测试的函数声明
// test_newmessage_float_1_codec.cpp 中的函数
bool test_newmessage_float_1_normal_values();
bool test_newmessage_float_1_boundary_values();
bool test_newmessage_float_1_error_handling();

// test_newmessage_float_2_codec.cpp 中的函数
bool test_newmessage_float_2_normal_values();
bool test_newmessage_float_2_boundary_values();
bool test_newmessage_float_2_error_handling();

// test_newmessage_float_3_codec.cpp 中的函数
bool test_newmessage_float_3_normal_values();
bool test_newmessage_float_3_boundary_values();
bool test_newmessage_float_3_out_of_range_values();
bool test_newmessage_float_3_error_handling();

// test_newmessage_float_4_codec.cpp 中的函数
bool test_newmessage_float_4_normal_values();
bool test_newmessage_float_4_boundary_values();
bool test_newmessage_float_4_out_of_range_values();
bool test_newmessage_float_4_error_handling();

// test_newmessage_float_5_codec.cpp 中的函数
bool test_newmessage_float_5_float_4byte_equals_8();
bool test_newmessage_float_5_float_4byte_not_equals_8();
bool test_newmessage_float_5_float_4byte_zero();
bool test_newmessage_float_5_insufficient_data();
bool test_newmessage_float_5_error_handling();
bool test_newmessage_float_5_fractional_values();
bool test_newmessage_float_5_boundary_values();

// test_newmessage_float_6_codec.cpp 中的函数
bool test_newmessage_float_6_float_4byte_equals_8();
bool test_newmessage_float_6_float_4byte_not_equals_8();
bool test_newmessage_float_6_float_4byte_zero();
bool test_newmessage_float_6_insufficient_data();
bool test_newmessage_float_6_error_handling();
bool test_newmessage_float_6_fractional_values();
bool test_newmessage_float_6_boundary_values();

// test_newmessage_float_7_codec.cpp 中的函数
bool test_newmessage_float_7_float_4byte_equals_8_in_range();
bool test_newmessage_float_7_float_4byte_in_range_not_8();
bool test_newmessage_float_7_float_4byte_in_second_range();
bool test_newmessage_float_7_float_4byte_lower_boundary();
bool test_newmessage_float_7_float_4byte_upper_boundary_first_range();
bool test_newmessage_float_7_float_4byte_lower_boundary_second_range();
bool test_newmessage_float_7_float_4byte_upper_boundary_second_range();
bool test_newmessage_float_7_out_of_range_values();
bool test_newmessage_float_7_error_handling();

// test_newmessage_float_8_codec.cpp 中的函数
bool test_newmessage_float_8_float_4byte_equals_8_in_range();
bool test_newmessage_float_8_float_4byte_in_range_not_8();
bool test_newmessage_float_8_float_4byte_in_second_range();
bool test_newmessage_float_8_float_4byte_lower_boundary();
bool test_newmessage_float_8_float_4byte_upper_boundary_first_range();
bool test_newmessage_float_8_float_4byte_lower_boundary_second_range();
bool test_newmessage_float_8_float_4byte_upper_boundary_second_range();
bool test_newmessage_float_8_out_of_range_values();
bool test_newmessage_float_8_error_handling();

// 信息标识字段messageid 所有测试的函数声明
// test_newmessage_messageId_1_codec.cpp 中的函数
bool test_newmessage_messageId_1_normal_values();
bool test_newmessage_messageId_1_field_mismatch();
bool test_newmessage_messageId_1_boundary_values();
bool test_newmessage_messageId_1_serialization();
bool test_newmessage_messageId_1_error_handling();

// test_newmessage_messageId_2_codec.cpp 中的函数
bool test_newmessage_messageId_2_normal_values();
bool test_newmessage_messageId_2_field_mismatch();
bool test_newmessage_messageId_2_boundary_values();
bool test_newmessage_messageId_2_serialization();
bool test_newmessage_messageId_2_error_handling();

// test_newmessage_messageId_3_codec.cpp 中的函数
bool test_newmessage_messageId_3_normal_values();
bool test_newmessage_messageId_3_field_mismatch();
bool test_newmessage_messageId_3_boundary_values();
bool test_newmessage_messageId_3_serialization();
bool test_newmessage_messageId_3_error_handling();

// test_newmessage_messageId_4_codec.cpp 中的函数
bool test_newmessage_messageId_4_normal_values();
bool test_newmessage_messageId_4_field_mismatch();
bool test_newmessage_messageId_4_boundary_values();
bool test_newmessage_messageId_4_serialization();
bool test_newmessage_messageId_4_error_handling();

// 填充和保留字段padding_reserved 所有测试的函数声明
// test_newmessage_padding_reserved_1_codec.cpp 中的函数
bool test_newmessage_padding_reserved_1_normal_values();
bool test_newmessage_padding_reserved_1_boundary_values();
bool test_newmessage_padding_reserved_1_error_handling();
bool test_newmessage_padding_reserved_1_roundtrip();
bool test_newmessage_padding_reserved_1_padding_independence();

// test_newmessage_padding_reserved_2_codec.cpp 中的函数
bool test_newmessage_padding_reserved_2_normal_values();
bool test_newmessage_padding_reserved_2_boundary_values();
bool test_newmessage_padding_reserved_2_error_handling();
bool test_newmessage_padding_reserved_2_roundtrip();
bool test_newmessage_padding_reserved_2_byte_order_conversion();

// 有符号整数字段signedint 所有测试的函数声明
// test_newmessage_signedint_1_codec.cpp 中的函数
bool test_newmessage_signedint_1_normal_values();
bool test_newmessage_signedint_1_boundary_values();
bool test_newmessage_signedint_1_error_handling();

// test_newmessage_signedint_2_codec.cpp 中的函数
bool test_newmessage_signedint_2_normal_values();
bool test_newmessage_signedint_2_boundary_values();
bool test_newmessage_signedint_2_error_handling();
bool test_newmessage_signedint_2_round_trip();

// test_newmessage_signedint_3_codec.cpp 中的函数（大端序取值范围测试）
bool test_newmessage_signedint_3_normal_values();
bool test_newmessage_signedint_3_boundary_values();
bool test_newmessage_signedint_3_out_of_range_values();
bool test_newmessage_signedint_3_error_handling();

// test_newmessage_signedint_4_codec.cpp 中的函数（小端序取值范围测试）
bool test_newmessage_signedint_4_normal_values();
bool test_newmessage_signedint_4_boundary_values();
bool test_newmessage_signedint_4_out_of_range_values();
bool test_newmessage_signedint_4_error_handling();

// test_newmessage_signedint_5_codec.cpp 中的函数（大端序条件设置测试）
bool test_newmessage_signedint_5_1byte_equals_2();
bool test_newmessage_signedint_5_1byte_equals_4();
bool test_newmessage_signedint_5_1byte_equals_8();
bool test_newmessage_signedint_5_1byte_other_value();
bool test_newmessage_signedint_5_1byte_zero();
bool test_newmessage_signedint_5_negative_values();
bool test_newmessage_signedint_5_insufficient_data();
bool test_newmessage_signedint_5_error_handling();

// test_newmessage_signedint_6_codec.cpp 中的函数（小端序条件设置测试）
bool test_newmessage_signedint_6_1byte_equals_2();
bool test_newmessage_signedint_6_1byte_equals_4();
bool test_newmessage_signedint_6_1byte_equals_8();
bool test_newmessage_signedint_6_1byte_other_value();
bool test_newmessage_signedint_6_1byte_zero();
bool test_newmessage_signedint_6_negative_values();
bool test_newmessage_signedint_6_insufficient_data();
bool test_newmessage_signedint_6_error_handling();

// test_newmessage_signedint_7_codec.cpp 中的函数（大端序条件设置和取值范围测试）
bool test_newmessage_signedint_7_1byte_equals_2_in_range();
bool test_newmessage_signedint_7_1byte_equals_4_in_range();
bool test_newmessage_signedint_7_1byte_equals_8_in_range();
bool test_newmessage_signedint_7_1byte_in_range_other_value();
bool test_newmessage_signedint_7_out_of_range_values();
bool test_newmessage_signedint_7_error_handling();

// test_newmessage_signedint_8_codec.cpp 中的函数（小端序条件设置和取值范围测试）
bool test_newmessage_signedint_8_1byte_equals_2_in_range();
bool test_newmessage_signedint_8_1byte_equals_4_in_range();
bool test_newmessage_signedint_8_1byte_equals_8_in_range();
bool test_newmessage_signedint_8_1byte_in_range_other_value();
bool test_newmessage_signedint_8_out_of_range_values();
bool test_newmessage_signedint_8_error_handling();

// 字符串字段string 所有测试的函数声明
// test_newmessage_string_1_codec.cpp 中的函数
bool test_newmessage_string_1_normal_values();
bool test_newmessage_string_1_boundary_values();
bool test_newmessage_string_1_error_handling();
bool test_newmessage_string_1_truncation();

// test_newmessage_string_2_codec.cpp 中的函数
bool test_newmessage_string_2_normal_values();
bool test_newmessage_string_2_boundary_values();
bool test_newmessage_string_2_error_handling();
bool test_newmessage_string_2_truncation();

// test_newmessage_string_3_codec.cpp 中的函数
bool test_newmessage_string_3_normal_values();
bool test_newmessage_string_3_boundary_values();
bool test_newmessage_string_3_error_handling();
bool test_newmessage_string_3_mixed_lengths();

// test_newmessage_string_4_codec.cpp 中的函数
bool test_newmessage_string_4_normal_values();
bool test_newmessage_string_4_boundary_values();
bool test_newmessage_string_4_error_handling();
bool test_newmessage_string_4_mixed_lengths();

// test_newmessage_string_5_codec.cpp 中的函数
bool test_newmessage_string_5_4byte_equals_4();
bool test_newmessage_string_5_4byte_equals_10();
bool test_newmessage_string_5_4byte_equals_15();
bool test_newmessage_string_5_4byte_equals_20();
bool test_newmessage_string_5_4byte_other_value();
bool test_newmessage_string_5_error_handling();

// test_newmessage_string_6_codec.cpp 中的函数
bool test_newmessage_string_6_4byte_equals_4();
bool test_newmessage_string_6_4byte_equals_10();
bool test_newmessage_string_6_4byte_equals_15();
bool test_newmessage_string_6_4byte_equals_20();
bool test_newmessage_string_6_4byte_other_value();
bool test_newmessage_string_6_error_handling();

// test_newmessage_string_7_codec.cpp 中的函数
bool test_newmessage_string_7_uint_equals_4();
bool test_newmessage_string_7_uint_equals_10();
bool test_newmessage_string_7_uint_equals_15();
bool test_newmessage_string_7_uint_equals_20();
bool test_newmessage_string_7_uint_equals_0();
bool test_newmessage_string_7_empty_string();
bool test_newmessage_string_7_missing_terminator();
bool test_newmessage_string_7_error_handling();

// test_newmessage_string_8_codec.cpp 中的函数
bool test_newmessage_string_8_uint_equals_4();
bool test_newmessage_string_8_uint_equals_10();
bool test_newmessage_string_8_uint_equals_15();
bool test_newmessage_string_8_uint_equals_20();
bool test_newmessage_string_8_uint_equals_0();
bool test_newmessage_string_8_empty_string();
bool test_newmessage_string_8_missing_terminator();
bool test_newmessage_string_8_error_handling();

// 结构体字段struct 所有测试的函数声明
// test_newmessage_struct_1_codec.cpp 中的函数
bool test_newmessage_struct_1_normal_values();
bool test_newmessage_struct_1_boundary_values();
bool test_newmessage_struct_1_error_handling();
bool test_newmessage_struct_1_roundtrip();

// test_newmessage_struct_2_codec.cpp 中的函数
bool test_newmessage_struct_2_normal_values();
bool test_newmessage_struct_2_boundary_values();
bool test_newmessage_struct_2_error_handling();
bool test_newmessage_struct_2_roundtrip();

// test_newmessage_struct_3_codec.cpp 中的函数
bool test_newmessage_struct_3_condition_equals_1();
bool test_newmessage_struct_3_condition_not_equals_1();
bool test_newmessage_struct_3_condition_true_insufficient_data();
bool test_newmessage_struct_3_condition_true_partial_data();
bool test_newmessage_struct_3_condition_true_invalid_bcd();
bool test_newmessage_struct_3_error_handling();

// test_newmessage_struct_4_codec.cpp 中的函数
bool test_newmessage_struct_4_condition_equals_1();
bool test_newmessage_struct_4_condition_not_equals_1();
bool test_newmessage_struct_4_condition_true_insufficient_data();
bool test_newmessage_struct_4_condition_true_partial_data();
bool test_newmessage_struct_4_condition_true_invalid_bcd();
bool test_newmessage_struct_4_error_handling();
bool test_newmessage_struct_4_bitfield_values();
bool test_newmessage_struct_4_encode_values();

// test_newmessage_struct_5_codec.cpp 中的函数
bool test_newmessage_struct_5_normal_values();
bool test_newmessage_struct_5_boundary_values();
bool test_newmessage_struct_5_error_handling();

// test_newmessage_struct_6_codec.cpp 中的函数
bool test_newmessage_struct_6_normal_values();
bool test_newmessage_struct_6_boundary_values();
bool test_newmessage_struct_6_error_handling();

// test_newmessage_struct_7_codec.cpp 中的函数
bool test_newmessage_struct_7_condition_equals_1();
bool test_newmessage_struct_7_condition_equals_2();
bool test_newmessage_struct_7_condition_equals_3();
bool test_newmessage_struct_7_condition_equals_0();
bool test_newmessage_struct_7_invalid_messageId();
bool test_newmessage_struct_7_error_handling();

// test_newmessage_struct_8_codec.cpp 中的函数
bool test_newmessage_struct_8_condition_equals_1();
bool test_newmessage_struct_8_condition_equals_2();
bool test_newmessage_struct_8_condition_equals_3();
bool test_newmessage_struct_8_condition_equals_0();
bool test_newmessage_struct_8_invalid_messageId();
bool test_newmessage_struct_8_error_handling();

// test_newmessage_struct_9_codec.cpp 中的函数
bool test_newmessage_struct_9_normal_values();
bool test_newmessage_struct_9_boundary_values();
bool test_newmessage_struct_9_error_handling();

// test_newmessage_struct_10_codec.cpp 中的函数
bool test_newmessage_struct_10_normal_values();
bool test_newmessage_struct_10_boundary_values();
bool test_newmessage_struct_10_error_handling();

// test_newmessage_struct_11_codec.cpp 中的函数
bool test_newmessage_struct_11_normal_values();
bool test_newmessage_struct_11_boundary_values();
bool test_newmessage_struct_11_error_handling();
bool test_newmessage_struct_11_string_encoding();
bool test_newmessage_struct_11_array_fields();

// test_newmessage_struct_12_codec.cpp 中的函数
bool test_newmessage_struct_12_normal_values();
bool test_newmessage_struct_12_boundary_values();
bool test_newmessage_struct_12_error_handling();
bool test_newmessage_struct_12_string_encoding();
bool test_newmessage_struct_12_array_fields();

// test_newmessage_struct_13_codec.cpp 中的函数
bool test_newmessage_struct_13_normal_values();
bool test_newmessage_struct_13_boundary_values();
bool test_newmessage_struct_13_error_handling();
bool test_newmessage_struct_13_string_encoding();
bool test_newmessage_struct_13_array_fields();

// test_newmessage_struct_14_codec.cpp 中的函数
bool test_newmessage_struct_14_normal_values();
bool test_newmessage_struct_14_boundary_values();
bool test_newmessage_struct_14_error_handling();
bool test_newmessage_struct_14_string_encoding();
bool test_newmessage_struct_14_array_fields();

// test_newmessage_struct_15_codec.cpp 中的函数
bool test_newmessage_struct_15_no_conditions_met();
bool test_newmessage_struct_15_condition_1_met_only();
bool test_newmessage_struct_15_condition_1_and_2_met();
bool test_newmessage_struct_15_all_conditions_met();
bool test_newmessage_struct_15_struct2_condition_partial();
bool test_newmessage_struct_15_error_handling();

// test_newmessage_struct_16_codec.cpp 中的函数
bool test_newmessage_struct_16_no_conditions_met();
bool test_newmessage_struct_16_condition_1_met_only();
bool test_newmessage_struct_16_condition_1_and_2_met();
bool test_newmessage_struct_16_all_conditions_met();
bool test_newmessage_struct_16_struct2_condition_partial();
bool test_newmessage_struct_16_error_handling();

// 时间戳字段timestamp 所有测试的函数声明
// test_newmessage_timestamp_1_codec.cpp 中的函数（大端序）
bool test_newmessage_timestamp_1_normal_values();
bool test_newmessage_timestamp_1_boundary_values();
bool test_newmessage_timestamp_1_unit_conversion();
bool test_newmessage_timestamp_1_error_handling();

// test_newmessage_timestamp_2_codec.cpp 中的函数（小端序）
bool test_newmessage_timestamp_2_normal_values();
bool test_newmessage_timestamp_2_boundary_values();
bool test_newmessage_timestamp_2_unit_conversion();
bool test_newmessage_timestamp_2_error_handling();

// test_newmessage_timestamp_3_codec.cpp 中的函数（大端序）
bool test_newmessage_timestamp_3_normal_values();
bool test_newmessage_timestamp_3_boundary_values();
bool test_newmessage_timestamp_3_unit_conversion();
bool test_newmessage_timestamp_3_error_handling();

// test_newmessage_timestamp_4_codec.cpp 中的函数（小端序）
bool test_newmessage_timestamp_4_normal_values();
bool test_newmessage_timestamp_4_boundary_values();
bool test_newmessage_timestamp_4_unit_conversion();
bool test_newmessage_timestamp_4_error_handling();

// 无符号整数字段unsignedint 所有测试的函数声明
// test_newmessage_unsignedint_1_codec.cpp 中的函数
bool test_newmessage_unsignedint_1_normal_values();
bool test_newmessage_unsignedint_1_boundary_values();
bool test_newmessage_unsignedint_1_error_handling();

// test_newmessage_unsignedint_2_codec.cpp 中的函数
bool test_newmessage_unsignedint_2_normal_values();
bool test_newmessage_unsignedint_2_boundary_values();
bool test_newmessage_unsignedint_2_error_handling();

// test_newmessage_unsignedint_3_codec.cpp 中的函数
bool test_newmessage_unsignedint_3_normal_values();
bool test_newmessage_unsignedint_3_boundary_values();
bool test_newmessage_unsignedint_3_out_of_range_values();
bool test_newmessage_unsignedint_3_error_handling();

// test_newmessage_unsignedint_4_codec.cpp 中的函数
bool test_newmessage_unsignedint_4_normal_values();
bool test_newmessage_unsignedint_4_boundary_values();
bool test_newmessage_unsignedint_4_out_of_range_values();
bool test_newmessage_unsignedint_4_error_handling();

// test_newmessage_unsignedint_5_codec.cpp 中的函数
bool test_newmessage_unsignedint_5_1byte_equals_2();
bool test_newmessage_unsignedint_5_1byte_equals_4();
bool test_newmessage_unsignedint_5_1byte_equals_8();
bool test_newmessage_unsignedint_5_1byte_other_value();
bool test_newmessage_unsignedint_5_error_handling();

// test_newmessage_unsignedint_6_codec.cpp 中的函数
bool test_newmessage_unsignedint_6_1byte_equals_2();
bool test_newmessage_unsignedint_6_1byte_equals_4();
bool test_newmessage_unsignedint_6_1byte_equals_8();
bool test_newmessage_unsignedint_6_1byte_other_value();
bool test_newmessage_unsignedint_6_error_handling();

// test_newmessage_unsignedint_7_codec.cpp 中的函数
bool test_newmessage_unsignedint_7_normal_values();
bool test_newmessage_unsignedint_7_error_handling();

// test_newmessage_unsignedint_8_codec.cpp 中的函数
bool test_newmessage_unsignedint_8_1byte_equals_2_in_range();
bool test_newmessage_unsignedint_8_1byte_equals_4_in_range();
bool test_newmessage_unsignedint_8_1byte_equals_8_in_range();
bool test_newmessage_unsignedint_8_1byte_in_range_other_value();
bool test_newmessage_unsignedint_8_out_of_range_values();
bool test_newmessage_unsignedint_8_error_handling();

// test_newmessage_unsignedint_9_codec.cpp 中的函数
bool test_newmessage_unsignedint_9_1byte_equals_2_in_range();
bool test_newmessage_unsignedint_9_1byte_equals_4_in_range();
bool test_newmessage_unsignedint_9_1byte_equals_8_in_range();
bool test_newmessage_unsignedint_9_1byte_in_range_other_value();
bool test_newmessage_unsignedint_9_out_of_range_values();
bool test_newmessage_unsignedint_9_error_handling();

// 综合测试 所有测试的函数声明
// test_newmessage_comprehensive_1_codec.cpp 中的函数（大端序-设备状态监控协议）
bool test_newmessage_comprehensive_1_normal_values();
bool test_newmessage_comprehensive_1_boundary_values();
bool test_newmessage_comprehensive_1_error_handling();
bool test_newmessage_comprehensive_1_all_combinations();
bool test_newmessage_comprehensive_1_timestamp_conversion();

// test_newmessage_comprehensive_2_codec.cpp 中的函数（小端序-设备状态监控协议）
bool test_newmessage_comprehensive_2_normal_values();
bool test_newmessage_comprehensive_2_boundary_values();
bool test_newmessage_comprehensive_2_error_handling();

// test_newmessage_comprehensive_3_codec.cpp 中的函数（大端序-环境监测协议）
bool test_newmessage_comprehensive_3_normal_values();
bool test_newmessage_comprehensive_3_boundary_values();
bool test_newmessage_comprehensive_3_error_handling();

// test_newmessage_comprehensive_4_codec.cpp 中的函数（小端序-环境监测协议）
bool test_newmessage_comprehensive_4_normal_values();
bool test_newmessage_comprehensive_4_boundary_values();
bool test_newmessage_comprehensive_4_error_handling();

// test_newmessage_comprehensive_5_codec.cpp 中的函数（大端序-车辆状态监控协议-实时状态报文）
bool test_newmessage_comprehensive_5_normal_values();
bool test_newmessage_comprehensive_5_boundary_values();
bool test_newmessage_comprehensive_5_error_handling();

// test_newmessage_comprehensive_6_codec.cpp 测试函数声明（小端序-车辆状态监控协议-实时状态报文）
bool test_newmessage_comprehensive_6_normal_values();
bool test_newmessage_comprehensive_6_boundary_values();
bool test_newmessage_comprehensive_6_error_handling();

// test_newmessage_comprehensive_7_codec.cpp 测试函数声明（大端序-车辆状态监控协议-故障上报协议）
bool test_newmessage_comprehensive_7_normal_values();
bool test_newmessage_comprehensive_7_boundary_values();
bool test_newmessage_comprehensive_7_error_handling();

// test_newmessage_comprehensive_8_codec.cpp 测试函数声明（小端序-车辆状态监控协议-故障上报协议）
bool test_newmessage_comprehensive_8_normal_values();
bool test_newmessage_comprehensive_8_boundary_values();
bool test_newmessage_comprehensive_8_error_handling();

// test_newmessage_comprehensive_9_codec.cpp 测试函数声明（大端序-新能源充电桩协议-实时状态上报和充电过程数据上报）
bool test_newmessage_comprehensive_9_normal_values();
bool test_newmessage_comprehensive_9_boundary_values();
bool test_newmessage_comprehensive_9_error_handling();

// test_newmessage_comprehensive_10_codec.cpp 测试函数声明（小端序-新能源充电桩协议-实时状态上报和充电过程数据上报）
bool test_newmessage_comprehensive_10_normal_values();
bool test_newmessage_comprehensive_10_boundary_values();
bool test_newmessage_comprehensive_10_error_handling();

// test_newmessage_comprehensive_11_codec.cpp 测试函数声明（大端序-新能源充电桩协议-充电启停控制指令和执行结果应答协议）
bool test_newmessage_comprehensive_11_normal_values();
bool test_newmessage_comprehensive_11_boundary_values();
bool test_newmessage_comprehensive_11_error_handling();

// test_newmessage_comprehensive_12_codec.cpp 测试函数声明（小端序-新能源充电桩协议-充电启停控制指令和执行结果应答协议）
bool test_newmessage_comprehensive_12_normal_values();
bool test_newmessage_comprehensive_12_boundary_values();
bool test_newmessage_comprehensive_12_error_handling();

// 测试管理器类
class TestManager {
public:
    struct TestModule {
        std::string name;
        std::vector<std::pair<std::string, std::function<bool()>>> tests;
    };

    TestManager() {
        // 注册数组字段array模块测试
        TestModule array_tests = {
            "array_tests",
            {
                // array_1 测试
                {"test_newmessage_array_1_normal_values", test_newmessage_array_1_normal_values},
                {"test_newmessage_array_1_boundary_values", test_newmessage_array_1_boundary_values},
                {"test_newmessage_array_1_error_handling", test_newmessage_array_1_error_handling},
                
                // array_2 测试
                {"test_newmessage_array_2_normal_values", test_newmessage_array_2_normal_values},
                {"test_newmessage_array_2_boundary_values", test_newmessage_array_2_boundary_values},
                {"test_newmessage_array_2_error_handling", test_newmessage_array_2_error_handling},
                
                // array_3 测试
                {"test_newmessage_array_3_normal_values", test_newmessage_array_3_normal_values},
                {"test_newmessage_array_3_boundary_values", test_newmessage_array_3_boundary_values},
                {"test_newmessage_array_3_error_handling", test_newmessage_array_3_error_handling},
                
                // array_4 测试
                {"test_newmessage_array_4_normal_values", test_newmessage_array_4_normal_values},
                {"test_newmessage_array_4_boundary_values", test_newmessage_array_4_boundary_values},
                {"test_newmessage_array_4_error_handling", test_newmessage_array_4_error_handling},
                
                // array_5 测试
                {"test_newmessage_array_5_normal_values", test_newmessage_array_5_normal_values},
                {"test_newmessage_array_5_boundary_values", test_newmessage_array_5_boundary_values},
                {"test_newmessage_array_5_error_handling", test_newmessage_array_5_error_handling},
                
                // array_6 测试
                {"test_newmessage_array_6_normal_values", test_newmessage_array_6_normal_values},
                {"test_newmessage_array_6_boundary_values", test_newmessage_array_6_boundary_values},
                {"test_newmessage_array_6_error_handling", test_newmessage_array_6_error_handling},
                
                // array_7 测试
                {"test_newmessage_array_7_1byte_equals_1", test_newmessage_array_7_1byte_equals_1},
                {"test_newmessage_array_7_1byte_equals_2", test_newmessage_array_7_1byte_equals_2},
                {"test_newmessage_array_7_1byte_equals_3", test_newmessage_array_7_1byte_equals_3},
                {"test_newmessage_array_7_1byte_other_value", test_newmessage_array_7_1byte_other_value},
                {"test_newmessage_array_7_error_handling", test_newmessage_array_7_error_handling},
                
                // array_8 测试
                {"test_newmessage_array_8_1byte_equals_1", test_newmessage_array_8_1byte_equals_1},
                {"test_newmessage_array_8_1byte_equals_2", test_newmessage_array_8_1byte_equals_2},
                {"test_newmessage_array_8_1byte_equals_3", test_newmessage_array_8_1byte_equals_3},
                {"test_newmessage_array_8_1byte_other_value", test_newmessage_array_8_1byte_other_value},
                {"test_newmessage_array_8_error_handling", test_newmessage_array_8_error_handling},

                // array_9 测试（大端序固定数组）
                {"test_newmessage_array_9_normal_values", test_newmessage_array_9_normal_values},
                {"test_newmessage_array_9_boundary_values", test_newmessage_array_9_boundary_values},
                {"test_newmessage_array_9_error_handling", test_newmessage_array_9_error_handling},
                
                // array_10 测试（小端序固定数组）
                {"test_newmessage_array_10_normal_values", test_newmessage_array_10_normal_values},
                {"test_newmessage_array_10_boundary_values", test_newmessage_array_10_boundary_values},
                {"test_newmessage_array_10_error_handling", test_newmessage_array_10_error_handling},
                
                // array_11 测试（大端序动态数组）
                {"test_newmessage_array_11_1byte_equals_0", test_newmessage_array_11_1byte_equals_0},
                {"test_newmessage_array_11_1byte_equals_1", test_newmessage_array_11_1byte_equals_1},
                {"test_newmessage_array_11_1byte_equals_3", test_newmessage_array_11_1byte_equals_3},
                {"test_newmessage_array_11_boundary_values", test_newmessage_array_11_boundary_values},
                {"test_newmessage_array_11_error_handling", test_newmessage_array_11_error_handling},
                
                // array_12 测试（小端序动态数组）
                {"test_newmessage_array_12_1byte_equals_0", test_newmessage_array_12_1byte_equals_0},
                {"test_newmessage_array_12_1byte_equals_1", test_newmessage_array_12_1byte_equals_1},
                {"test_newmessage_array_12_1byte_equals_3", test_newmessage_array_12_1byte_equals_3},
                {"test_newmessage_array_12_boundary_values", test_newmessage_array_12_boundary_values},
                {"test_newmessage_array_12_error_handling", test_newmessage_array_12_error_handling},
                
                // array_13 测试（大端序条件数组）
                {"test_newmessage_array_13_1byte_equals_1", test_newmessage_array_13_1byte_equals_1},
                {"test_newmessage_array_13_1byte_equals_4", test_newmessage_array_13_1byte_equals_4},
                {"test_newmessage_array_13_1byte_other_value", test_newmessage_array_13_1byte_other_value},
                {"test_newmessage_array_13_string_padding", test_newmessage_array_13_string_padding},
                {"test_newmessage_array_13_error_handling", test_newmessage_array_13_error_handling},

                 // array_14 测试（小端序条件数组）
                {"test_newmessage_array_14_1byte_equals_1", test_newmessage_array_14_1byte_equals_1},
                {"test_newmessage_array_14_1byte_equals_4", test_newmessage_array_14_1byte_equals_4},
                {"test_newmessage_array_14_1byte_other_value", test_newmessage_array_14_1byte_other_value},
                {"test_newmessage_array_14_string_padding", test_newmessage_array_14_string_padding},
                {"test_newmessage_array_14_error_handling", test_newmessage_array_14_error_handling},
                
                // array_15 测试（大端序复杂数组：时间戳、结构体、位域、编码）
                {"test_newmessage_array_15_basic", test_newmessage_array_15_basic},
                {"test_newmessage_array_15_timestamp_boundary", test_newmessage_array_15_timestamp_boundary},
                {"test_newmessage_array_15_bitfield_enum_combinations", test_newmessage_array_15_bitfield_enum_combinations},
                {"test_newmessage_array_15_boundary_values", test_newmessage_array_15_boundary_values},
                {"test_newmessage_array_15_error_handling", test_newmessage_array_15_error_handling},
                
                // array_16 测试（小端序复杂数组：时间戳、结构体、位域、编码）
                {"test_newmessage_array_16_basic", test_newmessage_array_16_basic},
                {"test_newmessage_array_16_timestamp_boundary", test_newmessage_array_16_timestamp_boundary},
                {"test_newmessage_array_16_bitfield_enum_combinations", test_newmessage_array_16_bitfield_enum_combinations},
                {"test_newmessage_array_16_boundary_values", test_newmessage_array_16_boundary_values},
                {"test_newmessage_array_16_error_handling", test_newmessage_array_16_error_handling},
                
                // array_19 测试（大端序时间戳、结构体、位域、编码数组）
                {"test_newmessage_array_19_normal_values", test_newmessage_array_19_normal_values},
                {"test_newmessage_array_19_error_handling", test_newmessage_array_19_error_handling},

                // array_20 测试（小端序时间戳、结构体、位域、编码数组）
                {"test_newmessage_array_20_normal_values", test_newmessage_array_20_normal_values},
                {"test_newmessage_array_20_error_handling", test_newmessage_array_20_error_handling},

                // array_21 测试（大端序字符串数组，贪婪读取模式）
                {"test_newmessage_array_21_normal_values", test_newmessage_array_21_normal_values},
                {"test_newmessage_array_21_boundary_values", test_newmessage_array_21_boundary_values},
                {"test_newmessage_array_21_error_handling", test_newmessage_array_21_error_handling},

                // array_22 测试（小端序字符串数组，贪婪读取模式）
                {"test_newmessage_array_22_normal_values", test_newmessage_array_22_normal_values},
                {"test_newmessage_array_22_boundary_values", test_newmessage_array_22_boundary_values},
                {"test_newmessage_array_22_error_handling", test_newmessage_array_22_error_handling},
                // 其他数组测试函数注册在此处
            }
        };
        modules_.push_back(array_tests);

        // 注册bcd字段模块测试
        TestModule bcd_tests = {
            "bcd_tests",
            {
                // bcd_1 测试
                {"test_newmessage_bcd_1_normal", test_newmessage_bcd_1_normal},
                {"test_newmessage_bcd_1_with_leading_zeros", test_newmessage_bcd_1_with_leading_zeros},
                {"test_newmessage_bcd_1_max_values", test_newmessage_bcd_1_max_values},
                {"test_newmessage_bcd_1_invalid_bcd", test_newmessage_bcd_1_invalid_bcd},
                {"test_newmessage_bcd_1_insufficient_data", test_newmessage_bcd_1_insufficient_data},
                {"test_newmessage_bcd_1_string_too_long", test_newmessage_bcd_1_string_too_long},
                {"test_newmessage_bcd_1_error_handling", test_newmessage_bcd_1_error_handling},
                {"test_newmessage_bcd_1_empty_string", test_newmessage_bcd_1_empty_string},
                
                // bcd_2 测试
                {"test_newmessage_bcd_2_normal", test_newmessage_bcd_2_normal},
                {"test_newmessage_bcd_2_with_leading_zeros", test_newmessage_bcd_2_with_leading_zeros},
                {"test_newmessage_bcd_2_max_values", test_newmessage_bcd_2_max_values},
                {"test_newmessage_bcd_2_invalid_bcd", test_newmessage_bcd_2_invalid_bcd},
                {"test_newmessage_bcd_2_insufficient_data", test_newmessage_bcd_2_insufficient_data},
                {"test_newmessage_bcd_2_string_too_long", test_newmessage_bcd_2_string_too_long},
                {"test_newmessage_bcd_2_error_handling", test_newmessage_bcd_2_error_handling},
                {"test_newmessage_bcd_2_empty_string", test_newmessage_bcd_2_empty_string},

                // bcd_3 测试
                {"test_newmessage_bcd_3_normal_values", test_newmessage_bcd_3_normal_values},
                {"test_newmessage_bcd_3_boundary_values", test_newmessage_bcd_3_boundary_values},
                {"test_newmessage_bcd_3_out_of_range_values", test_newmessage_bcd_3_out_of_range_values},
                {"test_newmessage_bcd_3_error_handling", test_newmessage_bcd_3_error_handling},

                // bcd_4 测试
                {"test_newmessage_bcd_4_normal_values", test_newmessage_bcd_4_normal_values},
                {"test_newmessage_bcd_4_boundary_values", test_newmessage_bcd_4_boundary_values},
                {"test_newmessage_bcd_4_out_of_range_values", test_newmessage_bcd_4_out_of_range_values},
                {"test_newmessage_bcd_4_error_handling", test_newmessage_bcd_4_error_handling},
                {"test_newmessage_bcd_4_byte_order_behavior", test_newmessage_bcd_4_byte_order_behavior},
                
                // bcd_5 测试
                {"test_newmessage_bcd_5_4byte_equals_1", test_newmessage_bcd_5_4byte_equals_1},
                {"test_newmessage_bcd_5_4byte_equals_2", test_newmessage_bcd_5_4byte_equals_2},
                {"test_newmessage_bcd_5_4byte_equals_4", test_newmessage_bcd_5_4byte_equals_4},
                {"test_newmessage_bcd_5_4byte_equals_8", test_newmessage_bcd_5_4byte_equals_8},
                {"test_newmessage_bcd_5_4byte_other_value", test_newmessage_bcd_5_4byte_other_value},
                {"test_newmessage_bcd_5_bcd_validation", test_newmessage_bcd_5_bcd_validation},
                {"test_newmessage_bcd_5_error_handling", test_newmessage_bcd_5_error_handling},

                // bcd_6 测试
                {"newmessage_bcd_6_4byte_equals_1", test_newmessage_bcd_6_4byte_equals_1},
                {"newmessage_bcd_6_4byte_equals_2", test_newmessage_bcd_6_4byte_equals_2},
                {"newmessage_bcd_6_4byte_equals_4", test_newmessage_bcd_6_4byte_equals_4},
                {"newmessage_bcd_6_4byte_equals_8", test_newmessage_bcd_6_4byte_equals_8},
                {"newmessage_bcd_6_4byte_other_value", test_newmessage_bcd_6_4byte_other_value},
                {"newmessage_bcd_6_bcd_validation", test_newmessage_bcd_6_bcd_validation},
                {"newmessage_bcd_6_error_handling", test_newmessage_bcd_6_error_handling},
                {"newmessage_bcd_6_default_byte_order", test_newmessage_bcd_6_default_byte_order},

                // bcd_7 测试
                {"newmessage_bcd_7_4byte_equals_1", test_newmessage_bcd_7_4byte_equals_1},
                {"newmessage_bcd_7_4byte_equals_2", test_newmessage_bcd_7_4byte_equals_2},
                {"newmessage_bcd_7_4byte_equals_4", test_newmessage_bcd_7_4byte_equals_4},
                {"newmessage_bcd_7_4byte_equals_8", test_newmessage_bcd_7_4byte_equals_8},
                {"newmessage_bcd_7_4byte_other_value", test_newmessage_bcd_7_4byte_other_value},
                {"newmessage_bcd_7_out_of_range_values", test_newmessage_bcd_7_out_of_range_values},
                {"newmessage_bcd_7_boundary_values", test_newmessage_bcd_7_boundary_values},
                {"newmessage_bcd_7_error_handling", test_newmessage_bcd_7_error_handling},

                // bcd_8 测试
                {"newmessage_bcd_8_4byte_equals_1", test_newmessage_bcd_8_4byte_equals_1},
                {"newmessage_bcd_8_4byte_equals_2", test_newmessage_bcd_8_4byte_equals_2},
                {"newmessage_bcd_8_4byte_equals_4", test_newmessage_bcd_8_4byte_equals_4},
                {"newmessage_bcd_8_4byte_equals_8", test_newmessage_bcd_8_4byte_equals_8},
                {"newmessage_bcd_8_4byte_other_value", test_newmessage_bcd_8_4byte_other_value},
                {"newmessage_bcd_8_out_of_range_values", test_newmessage_bcd_8_out_of_range_values},
                {"newmessage_bcd_8_boundary_values", test_newmessage_bcd_8_boundary_values},
                {"newmessage_bcd_8_error_handling", test_newmessage_bcd_8_error_handling},
                // 其他bcd测试函数注册在此处
            }
        };
        modules_.push_back(bcd_tests);

        // 注册位域字段bitfield模块测试
        TestModule bitfield_tests = {
            "bitfield_tests",
            {
                // bitfield_1 测试（大端序）
                {"test_newmessage_bitfield_1_normal_values", test_newmessage_bitfield_1_normal_values},
                {"test_newmessage_bitfield_1_boundary_values", test_newmessage_bitfield_1_boundary_values},
                {"test_newmessage_bitfield_1_reserved_bits", test_newmessage_bitfield_1_reserved_bits},
                {"test_newmessage_bitfield_1_error_handling", test_newmessage_bitfield_1_error_handling},
                
                // bitfield_2 测试（小端序）
                {"test_newmessage_bitfield_2_normal_values", test_newmessage_bitfield_2_normal_values},
                {"test_newmessage_bitfield_2_boundary_values", test_newmessage_bitfield_2_boundary_values},
                {"test_newmessage_bitfield_2_reserved_bits", test_newmessage_bitfield_2_reserved_bits},
                {"test_newmessage_bitfield_2_value_mapping", test_newmessage_bitfield_2_value_mapping},
                {"test_newmessage_bitfield_2_error_handling", test_newmessage_bitfield_2_error_handling},
                
                // bitfield_3 测试（大端序，条件有效性）
                {"test_newmessage_bitfield_3_1byte_equals_1", test_newmessage_bitfield_3_1byte_equals_1},
                {"test_newmessage_bitfield_3_1byte_equals_2", test_newmessage_bitfield_3_1byte_equals_2},
                {"test_newmessage_bitfield_3_1byte_other_value", test_newmessage_bitfield_3_1byte_other_value},
                {"test_newmessage_bitfield_3_bitfield_1byte_variations", test_newmessage_bitfield_3_bitfield_1byte_variations},
                {"test_newmessage_bitfield_3_bitfield_2byte_variations", test_newmessage_bitfield_3_bitfield_2byte_variations},
                {"test_newmessage_bitfield_3_error_handling", test_newmessage_bitfield_3_error_handling},
                
                // bitfield_4 测试（小端序，条件有效性）
                {"test_newmessage_bitfield_4_1byte_equals_1", test_newmessage_bitfield_4_1byte_equals_1},
                {"test_newmessage_bitfield_4_1byte_equals_2", test_newmessage_bitfield_4_1byte_equals_2},
                {"test_newmessage_bitfield_4_1byte_other_value", test_newmessage_bitfield_4_1byte_other_value},
                {"test_newmessage_bitfield_4_bitfield_1byte_variations", test_newmessage_bitfield_4_bitfield_1byte_variations},
                {"test_newmessage_bitfield_4_bitfield_2byte_variations", test_newmessage_bitfield_4_bitfield_2byte_variations},
                {"test_newmessage_bitfield_4_error_handling", test_newmessage_bitfield_4_error_handling},
                
                // bitfield_5 测试（大端序）
                {"test_newmessage_bitfield_5_normal_values", test_newmessage_bitfield_5_normal_values},
                {"test_newmessage_bitfield_5_boundary_values", test_newmessage_bitfield_5_boundary_values},
                {"test_newmessage_bitfield_5_reserved_bits", test_newmessage_bitfield_5_reserved_bits},
                {"test_newmessage_bitfield_5_error_handling", test_newmessage_bitfield_5_error_handling},

                // bitfield_6 测试（小端序）
                {"test_newmessage_bitfield_6_normal_values", test_newmessage_bitfield_6_normal_values},
                {"test_newmessage_bitfield_6_boundary_values", test_newmessage_bitfield_6_boundary_values},
                {"test_newmessage_bitfield_6_reserved_bits", test_newmessage_bitfield_6_reserved_bits},
                {"test_newmessage_bitfield_6_error_handling", test_newmessage_bitfield_6_error_handling},
                {"test_newmessage_bitfield_6_byte_order", test_newmessage_bitfield_6_byte_order},
                // 其他位域测试函数注册在此处
            }
        };
        modules_.push_back(bitfield_tests);

        // 注册命令字字段command模块测试
        TestModule command_tests = {
            "command_tests",
            {
                // command_1 测试（大端序1字节和2字节命令字）
                {"test_newmessage_command_1_normal_values", test_newmessage_command_1_normal_values},
                {"test_newmessage_command_1_boundary_values", test_newmessage_command_1_boundary_values},
                {"test_newmessage_command_1_error_handling", test_newmessage_command_1_error_handling},
                {"test_newmessage_command_1_all_combinations", test_newmessage_command_1_all_combinations},
                
                // command_2 测试（小端序1字节和2字节命令字）
                {"test_newmessage_command_2_normal_values", test_newmessage_command_2_normal_values},
                {"test_newmessage_command_2_boundary_values", test_newmessage_command_2_boundary_values},
                {"test_newmessage_command_2_error_handling", test_newmessage_command_2_error_handling},
                {"test_newmessage_command_2_all_combinations", test_newmessage_command_2_all_combinations},
                
                // command_3 测试（大端序4字节和8字节命令字）
                {"test_newmessage_command_3_normal_values", test_newmessage_command_3_normal_values},
                {"test_newmessage_command_3_boundary_values", test_newmessage_command_3_boundary_values},
                {"test_newmessage_command_3_error_handling", test_newmessage_command_3_error_handling},
                {"test_newmessage_command_3_all_combinations", test_newmessage_command_3_all_combinations},

                // command_4 测试（小端序4字节和8字节命令字）
                {"test_newmessage_command_4_normal_values", test_newmessage_command_4_normal_values},
                {"test_newmessage_command_4_boundary_values", test_newmessage_command_4_boundary_values},
                {"test_newmessage_command_4_error_handling", test_newmessage_command_4_error_handling},
                {"test_newmessage_command_4_all_combinations", test_newmessage_command_4_all_combinations},
                
                // command_5 测试（大端序1字节、2字节命令字条件有效性）
                {"test_newmessage_command_5_case1", test_newmessage_command_5_case1},
                {"test_newmessage_command_5_case2", test_newmessage_command_5_case2},
                {"test_newmessage_command_5_case3", test_newmessage_command_5_case3},
                {"test_newmessage_command_5_case4", test_newmessage_command_5_case4},
                {"test_newmessage_command_5_case5", test_newmessage_command_5_case5},
                {"test_newmessage_command_5_case6", test_newmessage_command_5_case6},
                {"test_newmessage_command_5_error_handling", test_newmessage_command_5_error_handling},
                {"test_newmessage_command_5_size_calculation", test_newmessage_command_5_size_calculation},

                // command_6 测试（小端序1字节、2字节命令字条件有效性）
                {"test_newmessage_command_6_case1", test_newmessage_command_6_case1},
                {"test_newmessage_command_6_case2", test_newmessage_command_6_case2},
                {"test_newmessage_command_6_case3", test_newmessage_command_6_case3},
                {"test_newmessage_command_6_case4", test_newmessage_command_6_case4},
                {"test_newmessage_command_6_case5", test_newmessage_command_6_case5},
                {"test_newmessage_command_6_case6", test_newmessage_command_6_case6},
                {"test_newmessage_command_6_error_handling", test_newmessage_command_6_error_handling},
                {"test_newmessage_command_6_size_calculation", test_newmessage_command_6_size_calculation},

                // command_7 测试（大端序4字节、8字节命令字条件有效性）
                {"test_newmessage_command_7_case1", test_newmessage_command_7_case1},
                {"test_newmessage_command_7_case2", test_newmessage_command_7_case2},
                {"test_newmessage_command_7_case3", test_newmessage_command_7_case3},
                {"test_newmessage_command_7_case4", test_newmessage_command_7_case4},
                {"test_newmessage_command_7_case5", test_newmessage_command_7_case5},
                {"test_newmessage_command_7_case6", test_newmessage_command_7_case6},
                {"test_newmessage_command_7_error_handling", test_newmessage_command_7_error_handling},
                {"test_newmessage_command_7_size_calculation", test_newmessage_command_7_size_calculation},

                // command_8 测试（小端序4字节、8字节命令字条件有效性）
                {"test_newmessage_command_8_case1", test_newmessage_command_8_case1},
                {"test_newmessage_command_8_case2", test_newmessage_command_8_case2},
                {"test_newmessage_command_8_case3", test_newmessage_command_8_case3},
                {"test_newmessage_command_8_case4", test_newmessage_command_8_case4},
                {"test_newmessage_command_8_case5", test_newmessage_command_8_case5},
                {"test_newmessage_command_8_case6", test_newmessage_command_8_case6},
                {"test_newmessage_command_8_error_handling", test_newmessage_command_8_error_handling},
                {"test_newmessage_command_8_size_calculation", test_newmessage_command_8_size_calculation},

                // command_9 测试（大端序1字节、2字节命令字）
                {"test_newmessage_command_9_normal_values", test_newmessage_command_9_normal_values},
                {"test_newmessage_command_9_boundary_values", test_newmessage_command_9_boundary_values},
                {"test_newmessage_command_9_error_handling", test_newmessage_command_9_error_handling},
                {"test_newmessage_command_9_all_combinations", test_newmessage_command_9_all_combinations},
                
                // command_10 测试（小端序1字节、2字节命令字）
                {"test_newmessage_command_10_normal_values", test_newmessage_command_10_normal_values},
                {"test_newmessage_command_10_boundary_values", test_newmessage_command_10_boundary_values},
                {"test_newmessage_command_10_error_handling", test_newmessage_command_10_error_handling},
                {"test_newmessage_command_10_all_combinations", test_newmessage_command_10_all_combinations},
                
                // command_11 测试（大端序4字节、8字节命令字）
                {"test_newmessage_command_11_normal_values", test_newmessage_command_11_normal_values},
                {"test_newmessage_command_11_boundary_values", test_newmessage_command_11_boundary_values},
                {"test_newmessage_command_11_error_handling", test_newmessage_command_11_error_handling},
                {"test_newmessage_command_11_all_combinations", test_newmessage_command_11_all_combinations},
                
                // command_12 测试（小端序4字节、8字节命令字，数组作为分支）
                {"test_newmessage_command_12_normal_values", test_newmessage_command_12_normal_values},
                {"test_newmessage_command_12_boundary_values", test_newmessage_command_12_boundary_values},
                {"test_newmessage_command_12_error_handling", test_newmessage_command_12_error_handling},
                {"test_newmessage_command_12_all_combinations", test_newmessage_command_12_all_combinations},

                // command_13 测试（大端序1字节命令字，数组字段作为分支）
                {"test_newmessage_command_13_normal_values", test_newmessage_command_13_normal_values},
                {"test_newmessage_command_13_boundary_values", test_newmessage_command_13_boundary_values},
                {"test_newmessage_command_13_error_handling", test_newmessage_command_13_error_handling},
                {"test_newmessage_command_13_all_combinations", test_newmessage_command_13_all_combinations},

                // command_14 测试（小端序1字节命令字，数组字段作为分支）
                {"test_newmessage_command_14_normal_values", test_newmessage_command_14_normal_values},
                {"test_newmessage_command_14_boundary_values", test_newmessage_command_14_boundary_values},
                {"test_newmessage_command_14_error_handling", test_newmessage_command_14_error_handling},
                {"test_newmessage_command_14_all_combinations", test_newmessage_command_14_all_combinations},
                
                // command_15 测试（大端序数组作为分支）
                {"test_newmessage_command_15_normal_values", test_newmessage_command_15_normal_values},
                {"test_newmessage_command_15_boundary_values", test_newmessage_command_15_boundary_values},
                {"test_newmessage_command_15_error_handling", test_newmessage_command_15_error_handling},
                {"test_newmessage_command_15_all_combinations", test_newmessage_command_15_all_combinations},
                {"test_newmessage_command_15_various_lengths", test_newmessage_command_15_various_lengths},

                // command_16 测试（小端序数组作为分支）
                {"test_newmessage_command_16_normal_values", test_newmessage_command_16_normal_values},
                {"test_newmessage_command_16_boundary_values", test_newmessage_command_16_boundary_values},
                {"test_newmessage_command_16_error_handling", test_newmessage_command_16_error_handling},
                {"test_newmessage_command_16_all_combinations", test_newmessage_command_16_all_combinations},
                {"test_newmessage_command_16_various_lengths", test_newmessage_command_16_various_lengths},

                // command_17 测试（大端序结构体作为分支）
                {"test_newmessage_command_17_normal_values", test_newmessage_command_17_normal_values},
                {"test_newmessage_command_17_boundary_values", test_newmessage_command_17_boundary_values},
                {"test_newmessage_command_17_error_handling", test_newmessage_command_17_error_handling},
                {"test_newmessage_command_17_all_combinations", test_newmessage_command_17_all_combinations},
                {"test_newmessage_command_17_timestamp_conversion", test_newmessage_command_17_timestamp_conversion},
                
                // command_18 测试（小端序结构体作为分支，嵌套其他字段）
                {"test_newmessage_command_18_normal_values", test_newmessage_command_18_normal_values},
                {"test_newmessage_command_18_boundary_values", test_newmessage_command_18_boundary_values},
                {"test_newmessage_command_18_error_handling", test_newmessage_command_18_error_handling},
                {"test_newmessage_command_18_all_combinations", test_newmessage_command_18_all_combinations},
                {"test_newmessage_command_18_timestamp_conversion", test_newmessage_command_18_timestamp_conversion},
                // 其他命令字字段测试函数注册在此处
            }
        };
        modules_.push_back(command_tests);

        // 注册编码字段encode模块测试
        TestModule encode_tests = {
            "encode_tests",
            {
                // encode_1 测试（大端序）
                {"test_newmessage_encode_1_normal_values", test_newmessage_encode_1_normal_values},
                {"test_newmessage_encode_1_boundary_values", test_newmessage_encode_1_boundary_values},
                {"test_newmessage_encode_1_unknown_values", test_newmessage_encode_1_unknown_values},
                {"test_newmessage_encode_1_error_handling", test_newmessage_encode_1_error_handling},

                // encode_2 测试（小端序）
                {"test_newmessage_encode_2_normal_values", test_newmessage_encode_2_normal_values},
                {"test_newmessage_encode_2_boundary_values", test_newmessage_encode_2_boundary_values},
                {"test_newmessage_encode_2_unknown_values", test_newmessage_encode_2_unknown_values},
                {"test_newmessage_encode_2_error_handling", test_newmessage_encode_2_error_handling},

                // encode_3 测试（大端序，有符号整数）
                {"test_newmessage_encode_3_normal_values", test_newmessage_encode_3_normal_values},
                {"test_newmessage_encode_3_boundary_values", test_newmessage_encode_3_boundary_values},
                {"test_newmessage_encode_3_unknown_values", test_newmessage_encode_3_unknown_values},
                {"test_newmessage_encode_3_error_handling", test_newmessage_encode_3_error_handling},

                 // encode_4 测试（小端序，编码值映射）
                {"test_newmessage_encode_4_normal_values", test_newmessage_encode_4_normal_values},
                {"test_newmessage_encode_4_boundary_values", test_newmessage_encode_4_boundary_values},
                {"test_newmessage_encode_4_unknown_values", test_newmessage_encode_4_unknown_values},
                {"test_newmessage_encode_4_error_handling", test_newmessage_encode_4_error_handling},

                // encode_5 测试（大端序，条件有效性）
                {"test_newmessage_encode_5_condition_equals_1", test_newmessage_encode_5_condition_equals_1},
                {"test_newmessage_encode_5_condition_equals_2", test_newmessage_encode_5_condition_equals_2},
                {"test_newmessage_encode_5_condition_equals_4", test_newmessage_encode_5_condition_equals_4},
                {"test_newmessage_encode_5_condition_equals_8", test_newmessage_encode_5_condition_equals_8},
                {"test_newmessage_encode_5_condition_other_value", test_newmessage_encode_5_condition_other_value},
                {"test_newmessage_encode_5_error_handling", test_newmessage_encode_5_error_handling},

                // encode_6 测试（小端序，条件有效性）
                {"test_newmessage_encode_6_condition_equals_1", test_newmessage_encode_6_condition_equals_1},
                {"test_newmessage_encode_6_condition_equals_2", test_newmessage_encode_6_condition_equals_2},
                {"test_newmessage_encode_6_condition_equals_4", test_newmessage_encode_6_condition_equals_4},
                {"test_newmessage_encode_6_condition_equals_8", test_newmessage_encode_6_condition_equals_8},
                {"test_newmessage_encode_6_condition_other_value", test_newmessage_encode_6_condition_other_value},
                {"test_newmessage_encode_6_error_handling", test_newmessage_encode_6_error_handling},
                // 其他编码字段测试函数注册在此处
            }
        };
        modules_.push_back(encode_tests);

        // 注册浮点数字段float模块测试
        TestModule float_tests = {
            "float_tests",
            {
                // float_1 测试（大端序，基础浮点数）
                {"test_newmessage_float_1_normal_values", test_newmessage_float_1_normal_values},
                {"test_newmessage_float_1_boundary_values", test_newmessage_float_1_boundary_values},
                {"test_newmessage_float_1_error_handling", test_newmessage_float_1_error_handling},

                // float_2 测试（小端序，基础浮点数）
                {"test_newmessage_float_2_normal_values", test_newmessage_float_2_normal_values},
                {"test_newmessage_float_2_boundary_values", test_newmessage_float_2_boundary_values},
                {"test_newmessage_float_2_error_handling", test_newmessage_float_2_error_handling},

                // float_3 测试（大端序，浮点数取值范围）
                {"test_newmessage_float_3_normal_values", test_newmessage_float_3_normal_values},
                {"test_newmessage_float_3_boundary_values", test_newmessage_float_3_boundary_values},
                {"test_newmessage_float_3_out_of_range_values", test_newmessage_float_3_out_of_range_values},
                {"test_newmessage_float_3_error_handling", test_newmessage_float_3_error_handling},

                // float_4 测试（小端序，浮点数取值范围）
                {"test_newmessage_float_4_normal_values", test_newmessage_float_4_normal_values},
                {"test_newmessage_float_4_boundary_values", test_newmessage_float_4_boundary_values},
                {"test_newmessage_float_4_out_of_range_values", test_newmessage_float_4_out_of_range_values},
                {"test_newmessage_float_4_error_handling", test_newmessage_float_4_error_handling},

                // float_5 测试（大端序，条件解析）
                {"test_newmessage_float_5_float_4byte_equals_8", test_newmessage_float_5_float_4byte_equals_8},
                {"test_newmessage_float_5_float_4byte_not_equals_8", test_newmessage_float_5_float_4byte_not_equals_8},
                {"test_newmessage_float_5_float_4byte_zero", test_newmessage_float_5_float_4byte_zero},
                {"test_newmessage_float_5_insufficient_data", test_newmessage_float_5_insufficient_data},
                {"test_newmessage_float_5_error_handling", test_newmessage_float_5_error_handling},
                {"test_newmessage_float_5_fractional_values", test_newmessage_float_5_fractional_values},
                {"test_newmessage_float_5_boundary_values", test_newmessage_float_5_boundary_values},
                
                // float_6 测试（小端序，条件解析）
                {"test_newmessage_float_6_float_4byte_equals_8", test_newmessage_float_6_float_4byte_equals_8},
                {"test_newmessage_float_6_float_4byte_not_equals_8", test_newmessage_float_6_float_4byte_not_equals_8},
                {"test_newmessage_float_6_float_4byte_zero", test_newmessage_float_6_float_4byte_zero},
                {"test_newmessage_float_6_insufficient_data", test_newmessage_float_6_insufficient_data},
                {"test_newmessage_float_6_error_handling", test_newmessage_float_6_error_handling},
                {"test_newmessage_float_6_fractional_values", test_newmessage_float_6_fractional_values},
                {"test_newmessage_float_6_boundary_values", test_newmessage_float_6_boundary_values},
                
                // float_7 测试（大端序，条件设置和取值范围）
                {"test_newmessage_float_7_float_4byte_equals_8_in_range", test_newmessage_float_7_float_4byte_equals_8_in_range},
                {"test_newmessage_float_7_float_4byte_in_range_not_8", test_newmessage_float_7_float_4byte_in_range_not_8},
                {"test_newmessage_float_7_float_4byte_in_second_range", test_newmessage_float_7_float_4byte_in_second_range},
                {"test_newmessage_float_7_float_4byte_lower_boundary", test_newmessage_float_7_float_4byte_lower_boundary},
                {"test_newmessage_float_7_float_4byte_upper_boundary_first_range", test_newmessage_float_7_float_4byte_upper_boundary_first_range},
                {"test_newmessage_float_7_float_4byte_lower_boundary_second_range", test_newmessage_float_7_float_4byte_lower_boundary_second_range},
                {"test_newmessage_float_7_float_4byte_upper_boundary_second_range", test_newmessage_float_7_float_4byte_upper_boundary_second_range},
                {"test_newmessage_float_7_out_of_range_values", test_newmessage_float_7_out_of_range_values},
                {"test_newmessage_float_7_error_handling", test_newmessage_float_7_error_handling},
                
                // float_8 测试（小端序，条件设置和取值范围）
                {"test_newmessage_float_8_float_4byte_equals_8_in_range", test_newmessage_float_8_float_4byte_equals_8_in_range},
                {"test_newmessage_float_8_float_4byte_in_range_not_8", test_newmessage_float_8_float_4byte_in_range_not_8},
                {"test_newmessage_float_8_float_4byte_in_second_range", test_newmessage_float_8_float_4byte_in_second_range},
                {"test_newmessage_float_8_float_4byte_lower_boundary", test_newmessage_float_8_float_4byte_lower_boundary},
                {"test_newmessage_float_8_float_4byte_upper_boundary_first_range", test_newmessage_float_8_float_4byte_upper_boundary_first_range},
                {"test_newmessage_float_8_float_4byte_lower_boundary_second_range", test_newmessage_float_8_float_4byte_lower_boundary_second_range},
                {"test_newmessage_float_8_float_4byte_upper_boundary_second_range", test_newmessage_float_8_float_4byte_upper_boundary_second_range},
                {"test_newmessage_float_8_out_of_range_values", test_newmessage_float_8_out_of_range_values},
                {"test_newmessage_float_8_error_handling", test_newmessage_float_8_error_handling},
                // 其他浮点数字段测试函数注册在此处
            }
        };
        modules_.push_back(float_tests);

        // 注册报文标识字段messageld模块测试
        TestModule messageld_tests = {
            "messageld_tests",
            {
                // messageId_1 测试（大端序，无符号整数）
                {"test_newmessage_messageId_1_normal_values", test_newmessage_messageId_1_normal_values},
                {"test_newmessage_messageId_1_field_mismatch", test_newmessage_messageId_1_field_mismatch},
                {"test_newmessage_messageId_1_boundary_values", test_newmessage_messageId_1_boundary_values},
                {"test_newmessage_messageId_1_serialization", test_newmessage_messageId_1_serialization},
                {"test_newmessage_messageId_1_error_handling", test_newmessage_messageId_1_error_handling},
                
                // messageId_2 测试（大端序，有符号整数）
                {"test_newmessage_messageId_2_normal_values", test_newmessage_messageId_2_normal_values},
                {"test_newmessage_messageId_2_field_mismatch", test_newmessage_messageId_2_field_mismatch},
                {"test_newmessage_messageId_2_boundary_values", test_newmessage_messageId_2_boundary_values},
                {"test_newmessage_messageId_2_serialization", test_newmessage_messageId_2_serialization},
                {"test_newmessage_messageId_2_error_handling", test_newmessage_messageId_2_error_handling},
                
                // messageId_3 测试（小端序，无符号整数）
                {"test_newmessage_messageId_3_normal_values", test_newmessage_messageId_3_normal_values},
                {"test_newmessage_messageId_3_field_mismatch", test_newmessage_messageId_3_field_mismatch},
                {"test_newmessage_messageId_3_boundary_values", test_newmessage_messageId_3_boundary_values},
                {"test_newmessage_messageId_3_serialization", test_newmessage_messageId_3_serialization},
                {"test_newmessage_messageId_3_error_handling", test_newmessage_messageId_3_error_handling},
                
                // messageId_4 测试（小端序，有符号整数）
                {"test_newmessage_messageId_4_normal_values", test_newmessage_messageId_4_normal_values},
                {"test_newmessage_messageId_4_field_mismatch", test_newmessage_messageId_4_field_mismatch},
                {"test_newmessage_messageId_4_boundary_values", test_newmessage_messageId_4_boundary_values},
                {"test_newmessage_messageId_4_serialization", test_newmessage_messageId_4_serialization},
                {"test_newmessage_messageId_4_error_handling", test_newmessage_messageId_4_error_handling},               
                // 其他报文标识字段测试函数注册在此处
            }
        };
        modules_.push_back(messageld_tests);

        // 注册填充和保留字字段padding_reserved模块测试
        TestModule pad_res_tests = {
            "pad_res_tests",
            {
                // padding_reserved_1 测试（大端序，结构体中的填充字段）
                {"test_newmessage_padding_reserved_1_normal_values", test_newmessage_padding_reserved_1_normal_values},
                {"test_newmessage_padding_reserved_1_boundary_values", test_newmessage_padding_reserved_1_boundary_values},
                {"test_newmessage_padding_reserved_1_error_handling", test_newmessage_padding_reserved_1_error_handling},
                {"test_newmessage_padding_reserved_1_roundtrip", test_newmessage_padding_reserved_1_roundtrip},
                {"test_newmessage_padding_reserved_1_padding_independence", test_newmessage_padding_reserved_1_padding_independence},

                // padding_reserved_2 测试（小端序，结构体中的填充字段）
                {"test_newmessage_padding_reserved_2_normal_values", test_newmessage_padding_reserved_2_normal_values},
                {"test_newmessage_padding_reserved_2_boundary_values", test_newmessage_padding_reserved_2_boundary_values},
                {"test_newmessage_padding_reserved_2_error_handling", test_newmessage_padding_reserved_2_error_handling},
                {"test_newmessage_padding_reserved_2_roundtrip", test_newmessage_padding_reserved_2_roundtrip},
                {"test_newmessage_padding_reserved_2_byte_order_conversion", test_newmessage_padding_reserved_2_byte_order_conversion},
                // 其他填充和保留字字段测试函数注册在此处
            }
        };
        modules_.push_back(pad_res_tests);

        // 注册有符号整数字段signedint模块测试
        TestModule signedint_tests = {
            "signedint_tests",
            {
                // signedint_1 测试（大端序，有符号整数1、2、4、8字节）
                {"test_newmessage_signedint_1_normal_values", test_newmessage_signedint_1_normal_values},
                {"test_newmessage_signedint_1_boundary_values", test_newmessage_signedint_1_boundary_values},
                {"test_newmessage_signedint_1_error_handling", test_newmessage_signedint_1_error_handling},

                // signedint_2 测试（小端序，有符号整数1、2、4、8字节）
                {"test_newmessage_signedint_2_normal_values", test_newmessage_signedint_2_normal_values},
                {"test_newmessage_signedint_2_boundary_values", test_newmessage_signedint_2_boundary_values},
                {"test_newmessage_signedint_2_error_handling", test_newmessage_signedint_2_error_handling},
                {"test_newmessage_signedint_2_round_trip", test_newmessage_signedint_2_round_trip},

                // signedint_3 测试（大端序，有符号整数取值范围测试）
                {"test_newmessage_signedint_3_normal_values", test_newmessage_signedint_3_normal_values},
                {"test_newmessage_signedint_3_boundary_values", test_newmessage_signedint_3_boundary_values},
                {"test_newmessage_signedint_3_out_of_range_values", test_newmessage_signedint_3_out_of_range_values},
                {"test_newmessage_signedint_3_error_handling", test_newmessage_signedint_3_error_handling},

                // signedint_4 测试（小端序，有符号整数取值范围测试）
                {"test_newmessage_signedint_4_normal_values", test_newmessage_signedint_4_normal_values},
                {"test_newmessage_signedint_4_boundary_values", test_newmessage_signedint_4_boundary_values},
                {"test_newmessage_signedint_4_out_of_range_values", test_newmessage_signedint_4_out_of_range_values},
                {"test_newmessage_signedint_4_error_handling", test_newmessage_signedint_4_error_handling},

                // signedint_5 测试（大端序，有符号整数条件设置测试）
                {"test_newmessage_signedint_5_1byte_equals_2", test_newmessage_signedint_5_1byte_equals_2},
                {"test_newmessage_signedint_5_1byte_equals_4", test_newmessage_signedint_5_1byte_equals_4},
                {"test_newmessage_signedint_5_1byte_equals_8", test_newmessage_signedint_5_1byte_equals_8},
                {"test_newmessage_signedint_5_1byte_other_value", test_newmessage_signedint_5_1byte_other_value},
                {"test_newmessage_signedint_5_1byte_zero", test_newmessage_signedint_5_1byte_zero},
                {"test_newmessage_signedint_5_negative_values", test_newmessage_signedint_5_negative_values},
                {"test_newmessage_signedint_5_insufficient_data", test_newmessage_signedint_5_insufficient_data},
                {"test_newmessage_signedint_5_error_handling", test_newmessage_signedint_5_error_handling},

                // signedint_6 测试（小端序，有符号整数条件设置测试）
                {"test_newmessage_signedint_6_1byte_equals_2", test_newmessage_signedint_6_1byte_equals_2},
                {"test_newmessage_signedint_6_1byte_equals_4", test_newmessage_signedint_6_1byte_equals_4},
                {"test_newmessage_signedint_6_1byte_equals_8", test_newmessage_signedint_6_1byte_equals_8},
                {"test_newmessage_signedint_6_1byte_other_value", test_newmessage_signedint_6_1byte_other_value},
                {"test_newmessage_signedint_6_1byte_zero", test_newmessage_signedint_6_1byte_zero},
                {"test_newmessage_signedint_6_negative_values", test_newmessage_signedint_6_negative_values},
                {"test_newmessage_signedint_6_insufficient_data", test_newmessage_signedint_6_insufficient_data},
                {"test_newmessage_signedint_6_error_handling", test_newmessage_signedint_6_error_handling},

                // signedint_7 测试（大端序，有符号整数条件设置和取值范围测试）
                {"test_newmessage_signedint_7_1byte_equals_2_in_range", test_newmessage_signedint_7_1byte_equals_2_in_range},
                {"test_newmessage_signedint_7_1byte_equals_4_in_range", test_newmessage_signedint_7_1byte_equals_4_in_range},
                {"test_newmessage_signedint_7_1byte_equals_8_in_range", test_newmessage_signedint_7_1byte_equals_8_in_range},
                {"test_newmessage_signedint_7_1byte_in_range_other_value", test_newmessage_signedint_7_1byte_in_range_other_value},
                {"test_newmessage_signedint_7_out_of_range_values", test_newmessage_signedint_7_out_of_range_values},
                {"test_newmessage_signedint_7_error_handling", test_newmessage_signedint_7_error_handling},

                // signedint_8 测试（小端序，有符号整数条件设置和取值范围测试）
                {"test_newmessage_signedint_8_1byte_equals_2_in_range", test_newmessage_signedint_8_1byte_equals_2_in_range},
                {"test_newmessage_signedint_8_1byte_equals_4_in_range", test_newmessage_signedint_8_1byte_equals_4_in_range},
                {"test_newmessage_signedint_8_1byte_equals_8_in_range", test_newmessage_signedint_8_1byte_equals_8_in_range},
                {"test_newmessage_signedint_8_1byte_in_range_other_value", test_newmessage_signedint_8_1byte_in_range_other_value},
                {"test_newmessage_signedint_8_out_of_range_values", test_newmessage_signedint_8_out_of_range_values},
                {"test_newmessage_signedint_8_error_handling", test_newmessage_signedint_8_error_handling},
                // 其他有符号整数字段测试函数注册在此处
            }
        };
        modules_.push_back(signedint_tests);

        // 注册字符串字段string模块测试
        TestModule string_tests = {
            "string_tests",
            {
                // string_1 测试（大端序，定长字符串）
                {"test_newmessage_string_1_normal_values", test_newmessage_string_1_normal_values},
                {"test_newmessage_string_1_boundary_values", test_newmessage_string_1_boundary_values},
                {"test_newmessage_string_1_error_handling", test_newmessage_string_1_error_handling},
                {"test_newmessage_string_1_truncation", test_newmessage_string_1_truncation},
                
                // string_2 测试（小端序，定长字符串）
                {"test_newmessage_string_2_normal_values", test_newmessage_string_2_normal_values},
                {"test_newmessage_string_2_boundary_values", test_newmessage_string_2_boundary_values},
                {"test_newmessage_string_2_error_handling", test_newmessage_string_2_error_handling},
                {"test_newmessage_string_2_truncation", test_newmessage_string_2_truncation},
                
                // string_3 测试（大端序，变长字符串）
                {"test_newmessage_string_3_normal_values", test_newmessage_string_3_normal_values},
                {"test_newmessage_string_3_boundary_values", test_newmessage_string_3_boundary_values},
                {"test_newmessage_string_3_error_handling", test_newmessage_string_3_error_handling},
                {"test_newmessage_string_3_mixed_lengths", test_newmessage_string_3_mixed_lengths},
                
                // string_4 测试（小端序，变长字符串）
                {"test_newmessage_string_4_normal_values", test_newmessage_string_4_normal_values},
                {"test_newmessage_string_4_boundary_values", test_newmessage_string_4_boundary_values},
                {"test_newmessage_string_4_error_handling", test_newmessage_string_4_error_handling},
                {"test_newmessage_string_4_mixed_lengths", test_newmessage_string_4_mixed_lengths},
                
                // string_5 测试（大端序，定长字符串条件有效性）
                {"test_newmessage_string_5_4byte_equals_4", test_newmessage_string_5_4byte_equals_4},
                {"test_newmessage_string_5_4byte_equals_10", test_newmessage_string_5_4byte_equals_10},
                {"test_newmessage_string_5_4byte_equals_15", test_newmessage_string_5_4byte_equals_15},
                {"test_newmessage_string_5_4byte_equals_20", test_newmessage_string_5_4byte_equals_20},
                {"test_newmessage_string_5_4byte_other_value", test_newmessage_string_5_4byte_other_value},
                {"test_newmessage_string_5_error_handling", test_newmessage_string_5_error_handling},
                
                // string_6 测试（小端序，定长字符串条件有效性）
                {"test_newmessage_string_6_4byte_equals_4", test_newmessage_string_6_4byte_equals_4},
                {"test_newmessage_string_6_4byte_equals_10", test_newmessage_string_6_4byte_equals_10},
                {"test_newmessage_string_6_4byte_equals_15", test_newmessage_string_6_4byte_equals_15},
                {"test_newmessage_string_6_4byte_equals_20", test_newmessage_string_6_4byte_equals_20},
                {"test_newmessage_string_6_4byte_other_value", test_newmessage_string_6_4byte_other_value},
                {"test_newmessage_string_6_error_handling", test_newmessage_string_6_error_handling},

                // string_7 测试（大端序，变长字符串条件有效性）
                {"test_newmessage_string_7_uint_equals_4", test_newmessage_string_7_uint_equals_4},
                {"test_newmessage_string_7_uint_equals_10", test_newmessage_string_7_uint_equals_10},
                {"test_newmessage_string_7_uint_equals_15", test_newmessage_string_7_uint_equals_15},
                {"test_newmessage_string_7_uint_equals_20", test_newmessage_string_7_uint_equals_20},
                {"test_newmessage_string_7_uint_equals_0", test_newmessage_string_7_uint_equals_0},
                {"test_newmessage_string_7_empty_string", test_newmessage_string_7_empty_string},
                {"test_newmessage_string_7_missing_terminator", test_newmessage_string_7_missing_terminator},
                {"test_newmessage_string_7_error_handling", test_newmessage_string_7_error_handling},

                // string_8 测试（小端序，变长字符串条件有效性）
                {"test_newmessage_string_8_uint_equals_4", test_newmessage_string_8_uint_equals_4},
                {"test_newmessage_string_8_uint_equals_10", test_newmessage_string_8_uint_equals_10},
                {"test_newmessage_string_8_uint_equals_15", test_newmessage_string_8_uint_equals_15},
                {"test_newmessage_string_8_uint_equals_20", test_newmessage_string_8_uint_equals_20},
                {"test_newmessage_string_8_uint_equals_0", test_newmessage_string_8_uint_equals_0},
                {"test_newmessage_string_8_empty_string", test_newmessage_string_8_empty_string},
                {"test_newmessage_string_8_missing_terminator", test_newmessage_string_8_missing_terminator},
                {"test_newmessage_string_8_error_handling", test_newmessage_string_8_error_handling},
                // 其他字符串字段测试函数注册在此处
            }
        };
        modules_.push_back(string_tests);

        // 注册结构体字段struct模块测试
        TestModule struct_tests = {
            "struct_tests",
            {
                // struct_1 测试（大端序基础结构体）
                {"test_newmessage_struct_1_normal_values", test_newmessage_struct_1_normal_values},
                {"test_newmessage_struct_1_boundary_values", test_newmessage_struct_1_boundary_values},
                {"test_newmessage_struct_1_error_handling", test_newmessage_struct_1_error_handling},
                {"test_newmessage_struct_1_roundtrip", test_newmessage_struct_1_roundtrip},
                
                // struct_2 测试（小端序基础结构体）
                {"test_newmessage_struct_2_normal_values", test_newmessage_struct_2_normal_values},
                {"test_newmessage_struct_2_boundary_values", test_newmessage_struct_2_boundary_values},
                {"test_newmessage_struct_2_error_handling", test_newmessage_struct_2_error_handling},
                {"test_newmessage_struct_2_roundtrip", test_newmessage_struct_2_roundtrip},
                
                // struct_3 测试（大端序条件结构体）
                {"test_newmessage_struct_3_condition_equals_1", test_newmessage_struct_3_condition_equals_1},
                {"test_newmessage_struct_3_condition_not_equals_1", test_newmessage_struct_3_condition_not_equals_1},
                {"test_newmessage_struct_3_condition_true_insufficient_data", test_newmessage_struct_3_condition_true_insufficient_data},
                {"test_newmessage_struct_3_condition_true_partial_data", test_newmessage_struct_3_condition_true_partial_data},
                {"test_newmessage_struct_3_condition_true_invalid_bcd", test_newmessage_struct_3_condition_true_invalid_bcd},
                {"test_newmessage_struct_3_error_handling", test_newmessage_struct_3_error_handling},

                // struct_4 测试（小端序条件结构体）
                {"test_newmessage_struct_4_condition_equals_1", test_newmessage_struct_4_condition_equals_1},
                {"test_newmessage_struct_4_condition_not_equals_1", test_newmessage_struct_4_condition_not_equals_1},
                {"test_newmessage_struct_4_condition_true_insufficient_data", test_newmessage_struct_4_condition_true_insufficient_data},
                {"test_newmessage_struct_4_condition_true_partial_data", test_newmessage_struct_4_condition_true_partial_data},
                {"test_newmessage_struct_4_condition_true_invalid_bcd", test_newmessage_struct_4_condition_true_invalid_bcd},
                {"test_newmessage_struct_4_error_handling", test_newmessage_struct_4_error_handling},
                {"test_newmessage_struct_4_bitfield_values", test_newmessage_struct_4_bitfield_values},
                {"test_newmessage_struct_4_encode_values", test_newmessage_struct_4_encode_values},
                
                // struct_5 测试（大端序结构体）
                {"test_newmessage_struct_5_normal_values", test_newmessage_struct_5_normal_values},
                {"test_newmessage_struct_5_boundary_values", test_newmessage_struct_5_boundary_values},
                {"test_newmessage_struct_5_error_handling", test_newmessage_struct_5_error_handling},

                // struct_6 测试（小端序结构体）
                {"test_newmessage_struct_6_normal_values", test_newmessage_struct_6_normal_values},
                {"test_newmessage_struct_6_boundary_values", test_newmessage_struct_6_boundary_values},
                {"test_newmessage_struct_6_error_handling", test_newmessage_struct_6_error_handling},

                // struct_7 测试（大端序条件结构体）
                {"test_newmessage_struct_7_condition_equals_1", test_newmessage_struct_7_condition_equals_1},
                {"test_newmessage_struct_7_condition_equals_2", test_newmessage_struct_7_condition_equals_2},
                {"test_newmessage_struct_7_condition_equals_3", test_newmessage_struct_7_condition_equals_3},
                {"test_newmessage_struct_7_condition_equals_0", test_newmessage_struct_7_condition_equals_0},
                {"test_newmessage_struct_7_invalid_messageId", test_newmessage_struct_7_invalid_messageId},
                {"test_newmessage_struct_7_error_handling", test_newmessage_struct_7_error_handling},

                // struct_8 测试（小端序条件结构体）
                {"test_newmessage_struct_8_condition_equals_1", test_newmessage_struct_8_condition_equals_1},
                {"test_newmessage_struct_8_condition_equals_2", test_newmessage_struct_8_condition_equals_2},
                {"test_newmessage_struct_8_condition_equals_3", test_newmessage_struct_8_condition_equals_3},
                {"test_newmessage_struct_8_condition_equals_0", test_newmessage_struct_8_condition_equals_0},
                {"test_newmessage_struct_8_invalid_messageId", test_newmessage_struct_8_invalid_messageId},
                {"test_newmessage_struct_8_error_handling", test_newmessage_struct_8_error_handling},
                
                // struct_9 测试（大端序多层嵌套结构体）
                {"test_newmessage_struct_9_normal_values", test_newmessage_struct_9_normal_values},
                {"test_newmessage_struct_9_boundary_values", test_newmessage_struct_9_boundary_values},
                {"test_newmessage_struct_9_error_handling", test_newmessage_struct_9_error_handling},

                // struct_10 测试（小端序多层嵌套结构体）
                {"test_newmessage_struct_10_normal_values", test_newmessage_struct_10_normal_values},
                {"test_newmessage_struct_10_boundary_values", test_newmessage_struct_10_boundary_values},
                {"test_newmessage_struct_10_error_handling", test_newmessage_struct_10_error_handling},

                // struct_11 测试（大端序嵌套结构体包含数组）
                {"test_newmessage_struct_11_normal_values", test_newmessage_struct_11_normal_values},
                {"test_newmessage_struct_11_boundary_values", test_newmessage_struct_11_boundary_values},
                {"test_newmessage_struct_11_error_handling", test_newmessage_struct_11_error_handling},
                {"test_newmessage_struct_11_string_encoding", test_newmessage_struct_11_string_encoding},
                {"test_newmessage_struct_11_array_fields", test_newmessage_struct_11_array_fields},

                // struct_12 测试（小端序嵌套结构体包含数组）
                {"test_newmessage_struct_12_normal_values", test_newmessage_struct_12_normal_values},
                {"test_newmessage_struct_12_boundary_values", test_newmessage_struct_12_boundary_values},
                {"test_newmessage_struct_12_error_handling", test_newmessage_struct_12_error_handling},
                {"test_newmessage_struct_12_string_encoding", test_newmessage_struct_12_string_encoding},
                {"test_newmessage_struct_12_array_fields", test_newmessage_struct_12_array_fields},
                
                // struct_13 测试（大端序结构体数组）
                {"test_newmessage_struct_13_normal_values", test_newmessage_struct_13_normal_values},
                {"test_newmessage_struct_13_boundary_values", test_newmessage_struct_13_boundary_values},
                {"test_newmessage_struct_13_error_handling", test_newmessage_struct_13_error_handling},
                {"test_newmessage_struct_13_string_encoding", test_newmessage_struct_13_string_encoding},
                {"test_newmessage_struct_13_array_fields", test_newmessage_struct_13_array_fields},

                // struct_14 测试（小端序结构体数组）
                {"test_newmessage_struct_14_normal_values", test_newmessage_struct_14_normal_values},
                {"test_newmessage_struct_14_boundary_values", test_newmessage_struct_14_boundary_values},
                {"test_newmessage_struct_14_error_handling", test_newmessage_struct_14_error_handling},
                {"test_newmessage_struct_14_string_encoding", test_newmessage_struct_14_string_encoding},
                {"test_newmessage_struct_14_array_fields", test_newmessage_struct_14_array_fields},

                // struct_15 测试（大端序嵌套条件结构体）
                {"test_newmessage_struct_15_no_conditions_met", test_newmessage_struct_15_no_conditions_met},
                {"test_newmessage_struct_15_condition_1_met_only", test_newmessage_struct_15_condition_1_met_only},
                {"test_newmessage_struct_15_condition_1_and_2_met", test_newmessage_struct_15_condition_1_and_2_met},
                {"test_newmessage_struct_15_all_conditions_met", test_newmessage_struct_15_all_conditions_met},
                {"test_newmessage_struct_15_struct2_condition_partial", test_newmessage_struct_15_struct2_condition_partial},
                {"test_newmessage_struct_15_error_handling", test_newmessage_struct_15_error_handling},
                
                // struct_16 测试（小端序嵌套条件结构体）
                {"test_newmessage_struct_16_no_conditions_met", test_newmessage_struct_16_no_conditions_met},
                {"test_newmessage_struct_16_condition_1_met_only", test_newmessage_struct_16_condition_1_met_only},
                {"test_newmessage_struct_16_condition_1_and_2_met", test_newmessage_struct_16_condition_1_and_2_met},
                {"test_newmessage_struct_16_all_conditions_met", test_newmessage_struct_16_all_conditions_met},
                {"test_newmessage_struct_16_struct2_condition_partial", test_newmessage_struct_16_struct2_condition_partial},
                {"test_newmessage_struct_16_error_handling", test_newmessage_struct_16_error_handling},
                // 其他结构体字段测试函数注册在此处
            }
        };
        modules_.push_back(struct_tests);

        // 注册时间戳字段timestamp模块测试
        TestModule timestamp_tests = {
            "timestamp_tests",
            {
                // timestamp_1 测试（大端序，毫秒、秒、微秒）
                {"test_newmessage_timestamp_1_normal_values", test_newmessage_timestamp_1_normal_values},
                {"test_newmessage_timestamp_1_boundary_values", test_newmessage_timestamp_1_boundary_values},
                {"test_newmessage_timestamp_1_unit_conversion", test_newmessage_timestamp_1_unit_conversion},
                {"test_newmessage_timestamp_1_error_handling", test_newmessage_timestamp_1_error_handling},

                // timestamp_2 测试（小端序，毫秒、秒、微秒）
                {"test_newmessage_timestamp_2_normal_values", test_newmessage_timestamp_2_normal_values},
                {"test_newmessage_timestamp_2_boundary_values", test_newmessage_timestamp_2_boundary_values},
                {"test_newmessage_timestamp_2_unit_conversion", test_newmessage_timestamp_2_unit_conversion},
                {"test_newmessage_timestamp_2_error_handling", test_newmessage_timestamp_2_error_handling},

                // timestamp_3 测试（大端序，天毫秒、纳秒、天0.1毫秒）
                {"test_newmessage_timestamp_3_normal_values", test_newmessage_timestamp_3_normal_values},
                {"test_newmessage_timestamp_3_boundary_values", test_newmessage_timestamp_3_boundary_values},
                {"test_newmessage_timestamp_3_unit_conversion", test_newmessage_timestamp_3_unit_conversion},
                {"test_newmessage_timestamp_3_error_handling", test_newmessage_timestamp_3_error_handling},

                // timestamp_4 测试（小端序，天毫秒、纳秒、天0.1毫秒）
                {"test_newmessage_timestamp_4_normal_values", test_newmessage_timestamp_4_normal_values},
                {"test_newmessage_timestamp_4_boundary_values", test_newmessage_timestamp_4_boundary_values},
                {"test_newmessage_timestamp_4_unit_conversion", test_newmessage_timestamp_4_unit_conversion},
                {"test_newmessage_timestamp_4_error_handling", test_newmessage_timestamp_4_error_handling},
                // 其他时间戳字段测试函数注册在此处
            }
        };
        modules_.push_back(timestamp_tests);

        // 注册无符号整数字段unsignedint模块测试
        TestModule unsignedint_tests = {
            "unsignedint_tests",
            {
                // unsignedint_1 测试（大端序，基础无符号整数）
                {"test_newmessage_unsignedint_1_normal_values", test_newmessage_unsignedint_1_normal_values},
                {"test_newmessage_unsignedint_1_boundary_values", test_newmessage_unsignedint_1_boundary_values},
                {"test_newmessage_unsignedint_1_error_handling", test_newmessage_unsignedint_1_error_handling},
                
                // unsignedint_2 测试（小端序，基础无符号整数）
                {"test_newmessage_unsignedint_2_normal_values", test_newmessage_unsignedint_2_normal_values},
                {"test_newmessage_unsignedint_2_boundary_values", test_newmessage_unsignedint_2_boundary_values},
                {"test_newmessage_unsignedint_2_error_handling", test_newmessage_unsignedint_2_error_handling},
                
                // unsignedint_3 测试（大端序，无符号整数取值范围）
                {"test_newmessage_unsignedint_3_normal_values", test_newmessage_unsignedint_3_normal_values},
                {"test_newmessage_unsignedint_3_boundary_values", test_newmessage_unsignedint_3_boundary_values},
                {"test_newmessage_unsignedint_3_out_of_range_values", test_newmessage_unsignedint_3_out_of_range_values},
                {"test_newmessage_unsignedint_3_error_handling", test_newmessage_unsignedint_3_error_handling},
                
                // unsignedint_4 测试（小端序，无符号整数取值范围）
                {"test_newmessage_unsignedint_4_normal_values", test_newmessage_unsignedint_4_normal_values},
                {"test_newmessage_unsignedint_4_boundary_values", test_newmessage_unsignedint_4_boundary_values},
                {"test_newmessage_unsignedint_4_out_of_range_values", test_newmessage_unsignedint_4_out_of_range_values},
                {"test_newmessage_unsignedint_4_error_handling", test_newmessage_unsignedint_4_error_handling},
                
                // unsignedint_5 测试（大端序，无符号整数条件有效性）
                {"test_newmessage_unsignedint_5_1byte_equals_2", test_newmessage_unsignedint_5_1byte_equals_2},
                {"test_newmessage_unsignedint_5_1byte_equals_4", test_newmessage_unsignedint_5_1byte_equals_4},
                {"test_newmessage_unsignedint_5_1byte_equals_8", test_newmessage_unsignedint_5_1byte_equals_8},
                {"test_newmessage_unsignedint_5_1byte_other_value", test_newmessage_unsignedint_5_1byte_other_value},
                {"test_newmessage_unsignedint_5_error_handling", test_newmessage_unsignedint_5_error_handling},
                
                // unsignedint_6 测试（小端序，无符号整数条件有效性）
                {"test_newmessage_unsignedint_6_1byte_equals_2", test_newmessage_unsignedint_6_1byte_equals_2},
                {"test_newmessage_unsignedint_6_1byte_equals_4", test_newmessage_unsignedint_6_1byte_equals_4},
                {"test_newmessage_unsignedint_6_1byte_equals_8", test_newmessage_unsignedint_6_1byte_equals_8},
                {"test_newmessage_unsignedint_6_1byte_other_value", test_newmessage_unsignedint_6_1byte_other_value},
                {"test_newmessage_unsignedint_6_error_handling", test_newmessage_unsignedint_6_error_handling},
                
                // unsignedint_7 测试（大端序，1字节对齐）
                {"test_newmessage_unsignedint_7_normal_values", test_newmessage_unsignedint_7_normal_values},
                {"test_newmessage_unsignedint_7_error_handling", test_newmessage_unsignedint_7_error_handling},
                
                // unsignedint_8 测试（大端序，条件设置和取值范围）
                {"test_newmessage_unsignedint_8_1byte_equals_2_in_range", test_newmessage_unsignedint_8_1byte_equals_2_in_range},
                {"test_newmessage_unsignedint_8_1byte_equals_4_in_range", test_newmessage_unsignedint_8_1byte_equals_4_in_range},
                {"test_newmessage_unsignedint_8_1byte_equals_8_in_range", test_newmessage_unsignedint_8_1byte_equals_8_in_range},
                {"test_newmessage_unsignedint_8_1byte_in_range_other_value", test_newmessage_unsignedint_8_1byte_in_range_other_value},
                {"test_newmessage_unsignedint_8_out_of_range_values", test_newmessage_unsignedint_8_out_of_range_values},
                {"test_newmessage_unsignedint_8_error_handling", test_newmessage_unsignedint_8_error_handling},
                
                // unsignedint_9 测试（小端序，条件设置和取值范围）
                {"test_newmessage_unsignedint_9_1byte_equals_2_in_range", test_newmessage_unsignedint_9_1byte_equals_2_in_range},
                {"test_newmessage_unsignedint_9_1byte_equals_4_in_range", test_newmessage_unsignedint_9_1byte_equals_4_in_range},
                {"test_newmessage_unsignedint_9_1byte_equals_8_in_range", test_newmessage_unsignedint_9_1byte_equals_8_in_range},
                {"test_newmessage_unsignedint_9_1byte_in_range_other_value", test_newmessage_unsignedint_9_1byte_in_range_other_value},
                {"test_newmessage_unsignedint_9_out_of_range_values", test_newmessage_unsignedint_9_out_of_range_values},
                {"test_newmessage_unsignedint_9_error_handling", test_newmessage_unsignedint_9_error_handling},
                // 其他无符号整数字段测试函数注册在此处
            }
        };
        modules_.push_back(unsignedint_tests);

        // 注册组合测试comprehensive模块测试
        TestModule comprehensive_tests = {
            "comprehensive_tests",
            {
                // comprehensive_1 测试（大端序-设备状态监控协议）
                {"test_newmessage_comprehensive_1_normal_values", test_newmessage_comprehensive_1_normal_values},
                {"test_newmessage_comprehensive_1_boundary_values", test_newmessage_comprehensive_1_boundary_values},
                {"test_newmessage_comprehensive_1_error_handling", test_newmessage_comprehensive_1_error_handling},
                {"test_newmessage_comprehensive_1_all_combinations", test_newmessage_comprehensive_1_all_combinations},
                {"test_newmessage_comprehensive_1_timestamp_conversion", test_newmessage_comprehensive_1_timestamp_conversion},
                
                // comprehensive_2 测试（小端序-设备状态监控协议）
                {"test_newmessage_comprehensive_2_normal_values", test_newmessage_comprehensive_2_normal_values},
                {"test_newmessage_comprehensive_2_boundary_values", test_newmessage_comprehensive_2_boundary_values},
                {"test_newmessage_comprehensive_2_error_handling", test_newmessage_comprehensive_2_error_handling},
                
                // comprehensive_3 测试（大端序-环境监测协议）
                {"test_newmessage_comprehensive_3_normal_values", test_newmessage_comprehensive_3_normal_values},
                {"test_newmessage_comprehensive_3_boundary_values", test_newmessage_comprehensive_3_boundary_values},
                {"test_newmessage_comprehensive_3_error_handling", test_newmessage_comprehensive_3_error_handling},
                
                // comprehensive_4 测试（小端序-环境监测协议）
                {"test_newmessage_comprehensive_4_normal_values", test_newmessage_comprehensive_4_normal_values},
                {"test_newmessage_comprehensive_4_boundary_values", test_newmessage_comprehensive_4_boundary_values},
                {"test_newmessage_comprehensive_4_error_handling", test_newmessage_comprehensive_4_error_handling},
                
                // comprehensive_5 测试（大端序-车辆状态监控协议-实时状态报文）
                {"test_newmessage_comprehensive_5_normal_values", test_newmessage_comprehensive_5_normal_values},
                {"test_newmessage_comprehensive_5_boundary_values", test_newmessage_comprehensive_5_boundary_values},
                {"test_newmessage_comprehensive_5_error_handling", test_newmessage_comprehensive_5_error_handling},
                
                // comprehensive_6 测试（小端序-车辆状态监控协议-实时状态报文）
                {"test_newmessage_comprehensive_6_normal_values", test_newmessage_comprehensive_6_normal_values},
                {"test_newmessage_comprehensive_6_boundary_values", test_newmessage_comprehensive_6_boundary_values},
                {"test_newmessage_comprehensive_6_error_handling", test_newmessage_comprehensive_6_error_handling},
                
                // comprehensive_7 测试（大端序-车辆状态监控协议-故障上报协议）
                {"test_newmessage_comprehensive_7_normal_values", test_newmessage_comprehensive_7_normal_values},
                {"test_newmessage_comprehensive_7_boundary_values", test_newmessage_comprehensive_7_boundary_values},
                {"test_newmessage_comprehensive_7_error_handling", test_newmessage_comprehensive_7_error_handling},
                
                // comprehensive_8 测试模块（小端序-车辆状态监控协议-故障上报协议）
                {"test_newmessage_comprehensive_8_normal_values", test_newmessage_comprehensive_8_normal_values},
                {"test_newmessage_comprehensive_8_boundary_values", test_newmessage_comprehensive_8_boundary_values},
                {"test_newmessage_comprehensive_8_error_handling", test_newmessage_comprehensive_8_error_handling},
                
                // comprehensive_9 测试（大端序-新能源充电桩协议-实时状态上报和充电过程数据上报）
                {"test_newmessage_comprehensive_9_normal_values", test_newmessage_comprehensive_9_normal_values},
                {"test_newmessage_comprehensive_9_boundary_values", test_newmessage_comprehensive_9_boundary_values},
                {"test_newmessage_comprehensive_9_error_handling", test_newmessage_comprehensive_9_error_handling},

                // comprehensive_10 测试（小端序-新能源充电桩协议-实时状态上报和充电过程数据上报）
                {"test_newmessage_comprehensive_10_normal_values", test_newmessage_comprehensive_10_normal_values},
                {"test_newmessage_comprehensive_10_boundary_values", test_newmessage_comprehensive_10_boundary_values},
                {"test_newmessage_comprehensive_10_error_handling", test_newmessage_comprehensive_10_error_handling},

                // comprehensive_11 测试（大端序-新能源充电桩协议-充电启停控制指令和执行结果应答协议）
                {"test_newmessage_comprehensive_11_normal_values", test_newmessage_comprehensive_11_normal_values},
                {"test_newmessage_comprehensive_11_boundary_values", test_newmessage_comprehensive_11_boundary_values},
                {"test_newmessage_comprehensive_11_error_handling", test_newmessage_comprehensive_11_error_handling},

                // comprehensive_12 测试（小端序-新能源充电桩协议-充电启停控制指令和执行结果应答协议）
                {"test_newmessage_comprehensive_12_normal_values", test_newmessage_comprehensive_12_normal_values},
                {"test_newmessage_comprehensive_12_boundary_values", test_newmessage_comprehensive_12_boundary_values},
                {"test_newmessage_comprehensive_12_error_handling", test_newmessage_comprehensive_12_error_handling},
                // 其他综合测试函数注册在此处
            }
        };
        modules_.push_back(comprehensive_tests);
    }

    // 运行所有模块测试
    int run_all_tests() {
        std::cout << "========================================\n";
        std::cout << "Generated Code Test Framework - 完整测试\n";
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
    std::cout << "  --all            运行所有测试（默认）\n";
    std::cout << "  --array          只运行 数组字段 模块测试\n";
    std::cout << "  --bcd            只运行 bcd字段 模块测试\n";
    std::cout << "  --bitfield       只运行 位域字段 模块测试\n";
    std::cout << "  --command        只运行 命令字字段 模块测试\n";
    std::cout << "  --encode         只运行 编码字段 模块测试\n";
    std::cout << "  --float          只运行 浮点数字段 模块测试\n";
    std::cout << "  --messageld      只运行 报文标识字段 模块测试\n";
    std::cout << "  --pad_res        只运行 填充和保留字字段 模块测试\n";
    std::cout << "  --signedint      只运行 有符号整数字段 模块测试\n";
    std::cout << "  --string         只运行 字符串字段 模块测试\n";
    std::cout << "  --struct         只运行 结构体字段 模块测试\n";
    std::cout << "  --timestamp      只运行 时间戳字段 模块测试\n";
    std::cout << "  --unsignedint    只运行 无符号整数字段 模块测试\n";
    std::cout << "  --comprehensive  只运行 综合测试 模块测试\n";   
    std::cout << "  --list           列出所有可用测试模块\n";
    std::cout << "  --help           显示此帮助信息\n\n";
    std::cout << "示例:\n";
    std::cout << "  " << program_name << " --all\n";
    std::cout << "  " << program_name << " --array\n";
    std::cout << "  " << program_name << " --bcd\n";
    std::cout << "  " << program_name << " --bitfield\n";
    std::cout << "  " << program_name << " --command\n";
    std::cout << "  " << program_name << " --encode\n";
    std::cout << "  " << program_name << " --float\n";
    std::cout << "  " << program_name << " --messageld\n";
    std::cout << "  " << program_name << " --pad_res\n";
    std::cout << "  " << program_name << " --signedint\n";
    std::cout << "  " << program_name << " --string\n";
    std::cout << "  " << program_name << " --struct\n";
    std::cout << "  " << program_name << " --timestamp\n";
    std::cout << "  " << program_name << " --unsignedint\n";
    std::cout << "  " << program_name << " --comprehensive\n";  
}

int main(int argc, char* argv[]) {
    TestManager test_manager;

    // 解析命令行参数
    bool run_all = false;
    bool run_array = false;
    bool run_bcd = false;
    bool run_bitfield = false;
    bool run_command = false;
    bool run_encode = false;
    bool run_float = false;
    bool run_messageld = false;
    bool run_pad_res = false;
    bool run_signedint = false;
    bool run_string = false;
    bool run_struct = false;
    bool run_timestamp = false;
    bool run_unsignedint = false;
    bool run_comprehensive = false;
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
            } else if (arg == "--array") {
                run_array = true;
            } else if (arg == "--bcd") {
                run_bcd = true;
            } else if (arg == "--bitfield") {
                run_bitfield = true;
            } else if (arg == "--command") {
                run_command = true;
            } else if (arg == "--encode") {
                run_encode = true;
            } else if (arg == "--float") {
                run_float = true;
            } else if (arg == "--messageld") {
                run_messageld = true;
            } else if (arg == "--pad_res") {
                run_pad_res = true;
            } else if (arg == "--signedint") {
                run_signedint = true;
            } else if (arg == "--string") {
                run_string = true;
            } else if (arg == "--struct") {
                run_struct = true;
            } else if (arg == "--timestamp") {
                run_timestamp = true;
            } else if (arg == "--unsignedint") {
                run_unsignedint = true;
            } else if(arg == "--comprehensive"){
                run_comprehensive = true;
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
        if (run_array) {
            fail_count += test_manager.run_module("array_tests");
        }
        if (run_bcd) {
            fail_count += test_manager.run_module("bcd_tests");
        }
        if (run_bitfield) {
            fail_count += test_manager.run_module("bitfield_tests");
        }
        if (run_command) {
            fail_count += test_manager.run_module("command_tests");
        }
        if (run_encode) {
            fail_count += test_manager.run_module("encode_tests");
        }
        if (run_float) {
            fail_count += test_manager.run_module("float_tests");
        }
        if (run_messageld) {
            fail_count += test_manager.run_module("messageld_tests");
        }
        if (run_pad_res) {
            fail_count += test_manager.run_module("pad_res_tests");
        }
        if (run_signedint) {
            fail_count += test_manager.run_module("signedint_tests");
        }
        if (run_string) {
            fail_count += test_manager.run_module("string_tests");
        }
        if (run_struct) {
            fail_count += test_manager.run_module("struct_tests");
        }
        if (run_timestamp) {
            fail_count += test_manager.run_module("timestamp_tests");
        }
        if (run_unsignedint) {
            fail_count += test_manager.run_module("unsignedint_tests");
        }
        if (run_comprehensive) {
            fail_count += test_manager.run_module("comprehensive_tests");
        }
        // 如果没有指定任何模块，默认运行所有
        if (!run_array && !run_bcd && !run_bitfield && !run_command 
            && !run_encode && !run_float && !run_messageld && !run_pad_res 
            && !run_signedint && !run_string && !run_struct && !run_timestamp 
            && !run_unsignedint) {
            fail_count = test_manager.run_all_tests();
        }
    }

    return fail_count > 0 ? 1 : 0;
}