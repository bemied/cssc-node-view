cmake_minimum_required(VERSION 3.10)
project(ProtocolConvert LANGUAGES CXX)

# ── C++ 标准 ──
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── 非 MSVC 下，隐藏所有符号，仅导出显式标记的 ──
if(NOT MSVC)
    set(CMAKE_CXX_VISIBILITY_PRESET hidden)
    set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)
endif()

# ── 动态库源文件 ──
set(LIB_SOURCES
    MessageService.cpp
    protocol/newmessage_unsignedint_9_raw.cpp
    protocol/newmessage_unsignedint_9_domain_convert.cpp
    protocol/newmessage_unsignedint_9_codec.cpp
    protocol/newmessage_float_1_raw.cpp
    protocol/newmessage_float_1_domain_convert.cpp
    protocol/newmessage_float_1_codec.cpp
    protocol/newmessage_float_4_raw.cpp
    protocol/newmessage_float_4_domain_convert.cpp
    protocol/newmessage_float_4_codec.cpp
)

# ── 动态库目标 ──
add_library(protocol_convert SHARED ${LIB_SOURCES})

target_include_directories(protocol_convert
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}       # export.h, MessageService.h, MessageIDs.h
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/protocol
)

# 编译时定义，用于 export.h 中区分导出/导入
target_compile_definitions(protocol_convert
    PRIVATE PROTOCOL_CONVERT_BUILDING
)

# ── 示例可执行文件 ──
add_executable(example_app main.cpp)
target_link_libraries(example_app PRIVATE protocol_convert)
