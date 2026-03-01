cmake_minimum_required(VERSION 3.10)
project(ProtocolParserTests)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含目录
include_directories(
    ../../protocol_parser_framework
    .
)

# 源文件
set(SOURCES
    test_protocol_common.cpp
    test_protocol_checksum.cpp
    test_protocol_timestamp.cpp
    main.cpp
)

# 头文件
set(HEADERS
    test_framework.h
    ../../protocol_parser_framework/protocol_common.h
    ../../protocol_parser_framework/protocol_checksum.h
    ../../protocol_parser_framework/protocol_timestamp.h
)

# 创建可执行文件
add_executable(protocol_tests ${SOURCES} ${HEADERS})

# 设置输出目录
set_target_properties(protocol_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)