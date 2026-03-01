cmake_minimum_required(VERSION 3.14)
project(SingleProtocolGTest)

# ============================================================================
# C++ 标准设置
# ============================================================================
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================================================
# GoogleTest 源码引入（1.12.1，最后一个支持 C++11 的版本）
# ============================================================================

# Windows 兼容：防止覆盖父项目的编译器/链接器设置
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

# 源码方式引入 GoogleTest
add_subdirectory(
    ${CMAKE_CURRENT_SOURCE_DIR}/../third_party/googletest-1.12.1
    ${CMAKE_CURRENT_BINARY_DIR}/googletest_build
    EXCLUDE_FROM_ALL
)

enable_testing()
include(GoogleTest)

# ============================================================================
# 收集 generated 子目录（每个子目录对应一个协议）
# ============================================================================
set(GENERATED_DIR ${CMAKE_CURRENT_SOURCE_DIR}/generated)
set(TEST_DIR ${CMAKE_CURRENT_SOURCE_DIR}/cpp_tests)

# ============================================================================
# 为每个 test_*_codec.cpp 创建独立可执行目标
# ============================================================================
file(GLOB TEST_FILES ${TEST_DIR}/test_*_codec.cpp)

foreach(test_file ${TEST_FILES})
    # 提取文件名（不含路径和扩展名）作为目标名
    get_filename_component(test_name ${test_file} NAME_WE)


    # ====================================================================
    # 从 test_name 推导 generated 子目录名（多候选策略）
    #
    # 注意：CMake 的 REGEX REPLACE 会反复替换 ^test_ 导致双前缀被完全剥离，
    # 因此使用 MATCHES + CMAKE_MATCH_1 进行精确的单次前缀提取。
    #
    # 候选优先级：
    #   1. test_newmessage_{X}_codec → X（NewMessage_* 类配置）
    #   2. test_{Y}_codec → Y（其他配置，如 heartbeat, test_array）
    #   3. 完整 base_name 兜底
    # ====================================================================
    set(_candidates "")

    # 候选1：匹配 test_newmessage_ 前缀
    if("${test_name}" MATCHES "^test_newmessage_(.+)_codec$")
        list(APPEND _candidates "${CMAKE_MATCH_1}")
    endif()

    # 候选2：匹配 test_ 前缀（单次提取，不会重复剥离）
    if("${test_name}" MATCHES "^test_(.+)_codec$")
        set(_cand2 "${CMAKE_MATCH_1}")
        if(NOT "${_cand2}" IN_LIST _candidates)
            list(APPEND _candidates "${_cand2}")
        endif()
    endif()

    # 候选3：去掉 _codec 后缀，保留完整前缀（如 test_direction_send）
    if("${test_name}" MATCHES "^(.+)_codec$")
        set(_cand3 "${CMAKE_MATCH_1}")
        if(NOT "${_cand3}" IN_LIST _candidates)
            list(APPEND _candidates "${_cand3}")
        endif()
    endif()

    # 逐个候选目录尝试，使用第一个存在的
    set(GEN_SUBDIR_PATH "")
    foreach(_cand IN LISTS _candidates)
        if(IS_DIRECTORY "${GENERATED_DIR}/${_cand}")
            set(gen_subdir "${_cand}")
            set(GEN_SUBDIR_PATH "${GENERATED_DIR}/${_cand}")
            break()
        endif()
    endforeach()

    if("${GEN_SUBDIR_PATH}" STREQUAL "")
        list(GET _candidates 0 _fallback)
        set(gen_subdir "${_fallback}")
        set(GEN_SUBDIR_PATH "${GENERATED_DIR}/${_fallback}")
        message(WARNING "Generated directory not found for ${test_name}: tried ${_candidates}")
    endif()

    # 收集该子目录下的所有生成的 .cpp 源文件
    file(GLOB GEN_SOURCES ${GEN_SUBDIR_PATH}/*.cpp)
    if(NOT GEN_SOURCES)
        set(GEN_SOURCES "")
    endif()

    # 创建可执行目标
    add_executable(${test_name} ${test_file} ${GEN_SOURCES})

    # 设置 include 路径：
    # 1. 对应的 generated 子目录（协议头文件）
    # 2. cpp_tests 目录（gtest_helpers.h）
    target_include_directories(${test_name} PRIVATE
        ${GEN_SUBDIR_PATH}
        ${TEST_DIR}
    )

    # 链接 GoogleTest（gtest_main 提供 main() 函数）
    target_link_libraries(${test_name} gtest_main)

    # 注册到 CTest（自动发现 TEST 宏定义的测试用例）
    # DISCOVERY_MODE PRE_TEST：延迟到测试运行时发现，避免构建阶段执行二进制文件
    gtest_discover_tests(${test_name}
        PROPERTIES TIMEOUT 30
        DISCOVERY_MODE PRE_TEST
    )
endforeach()

message(STATUS "Configured ${CMAKE_CURRENT_LIST_FILE}")
message(STATUS "  Test files: ${TEST_DIR}/test_*_codec.cpp")
message(STATUS "  Generated code: ${GENERATED_DIR}/")
message(STATUS "  GoogleTest: ${CMAKE_CURRENT_SOURCE_DIR}/../third_party/googletest-1.12.1")
