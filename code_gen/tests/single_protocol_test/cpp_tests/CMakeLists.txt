cmake_minimum_required(VERSION 3.10)
project(SingleProtocolTests)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 生成代码目录（与 cpp_tests/ 同级）
set(GENERATED_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../generated")

# 收集所有生成代码子目录作为 include 路径
file(GLOB GENERATED_SUBDIRS "${GENERATED_DIR}/*/")
include_directories(
    .
    ${GENERATED_SUBDIRS}
)

# 收集测试源文件
file(GLOB TEST_SOURCES test*.cpp main.cpp)

# 收集所有生成代码的 .cpp 文件
file(GLOB_RECURSE GENERATED_SOURCES "${GENERATED_DIR}/*/*.cpp")

# 创建可执行文件
add_executable(single_protocol_tests ${TEST_SOURCES} ${GENERATED_SOURCES})

# 设置输出目录
set_target_properties(single_protocol_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
