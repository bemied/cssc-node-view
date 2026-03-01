#!/bin/bash

# ====================================
# 单协议 C++ 代码生成 + 编译测试 + 运行测试 一体化脚本
#
# 功能：
#   1. 从 JSON 配置批量生成 C++ 代码（configs/ → generated/）
#   2. 使用 g++ 编译每个单元测试（cpp_tests/ + generated/ → output/）
#   3. 运行所有编译成功的测试，汇总结果
#
# 目录结构：
#   tests/single_protocol_test/
#   ├── configs/       JSON 配置文件
#   ├── generated/     生成的 C++ 代码（按子目录，如 array_1/）
#   ├── cpp_tests/     C++ 单元测试代码
#   └── output/        编译后的可执行文件
#
# 用法：
#   ./tests/run_tests.sh              # 处理所有类型
#   ./tests/run_tests.sh struct       # 只处理 struct 类型
#   ./tests/run_tests.sh unsignedInt  # 只处理 unsignedInt 类型
#   ./tests/run_tests.sh -h           # 显示帮助
#
# 注意：本脚本应在项目根目录下运行
# ====================================

set -euo pipefail

# ============================================================================
# 配置变量
# ============================================================================

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"

SINGLE_TEST_DIR="${PROJECT_ROOT}/tests/single_protocol_test"
INPUT_DIR="${SINGLE_TEST_DIR}/configs"
GENERATED_DIR="${SINGLE_TEST_DIR}/generated"
TEST_DIR="${SINGLE_TEST_DIR}/cpp_tests"
BUILD_DIR="${SINGLE_TEST_DIR}/output"
MAIN_WRAPPER_DIR="${BUILD_DIR}/main_wrappers"

PREFIX="NewMessage_"
CXX="${CXX:-g++}"
CXXFLAGS="${CXXFLAGS:--std=c++11 -Wall -Wextra -Wno-unused-parameter -Wno-sign-compare}"

# 颜色输出
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
CYAN='\033[0;36m'
BLUE='\033[0;34m'
BOLD='\033[1m'
NC='\033[0m'

# ============================================================================
# 帮助信息
# ============================================================================

show_help() {
    echo "用法: $0 [选项] [类型]"
    echo ""
    echo "一体化脚本：生成代码 → 编译测试 → 运行测试"
    echo ""
    echo "目录结构:"
    echo "  tests/single_protocol_test/"
    echo "  ├── configs/       JSON 配置文件"
    echo "  ├── generated/     生成的 C++ 代码"
    echo "  ├── cpp_tests/     C++ 单元测试代码"
    echo "  └── output/        编译后的可执行文件"
    echo ""
    echo "参数:"
    echo "  无参数      处理所有 JSON 文件"
    echo "  <类型>      只处理指定类型 (如 struct, array, unsignedInt 等)"
    echo ""
    echo "选项:"
    echo "  -h, --help          显示帮助信息"
    echo "  --skip-generate     跳过代码生成步骤（使用已有的 generated/）"
    echo "  --skip-compile      跳过编译步骤（使用已有的 output/）"
    echo "  --clean             清理所有生成产物后退出"
    echo "  --verbose           显示详细的编译和运行输出"
    echo ""
    echo "示例:"
    echo "  $0                  # 全量：生成 + 编译 + 运行"
    echo "  $0 struct           # 只处理 struct 类型"
    echo "  $0 --skip-generate  # 跳过生成，直接编译和运行"
    echo "  $0 --clean          # 清理所有产物"
    echo ""
    echo "可用类型: struct, array, command, bitfield, bcd, encode,"
    echo "         float, messageId, padding_reserved, signedInt,"
    echo "         string, timestamp, unsignedInt, comprehensive 等"
}

# ============================================================================
# 参数解析
# ============================================================================

TYPE_FILTER=""
SKIP_GENERATE=false
SKIP_COMPILE=false
CLEAN_ONLY=false
VERBOSE=false

while [[ $# -gt 0 ]]; do
    case "$1" in
        -h|--help)
            show_help
            exit 0
            ;;
        --skip-generate)
            SKIP_GENERATE=true
            shift
            ;;
        --skip-compile)
            SKIP_COMPILE=true
            shift
            ;;
        --clean)
            CLEAN_ONLY=true
            shift
            ;;
        --verbose)
            VERBOSE=true
            shift
            ;;
        -*)
            echo -e "${RED}未知选项: $1${NC}"
            echo "使用 --help 查看帮助"
            exit 1
            ;;
        full|all)
            # 全量模式：不设置类型过滤
            TYPE_FILTER=""
            shift
            ;;
        *)
            TYPE_FILTER="$1"
            shift
            ;;
    esac
done

# ============================================================================
# 清理功能
# ============================================================================

do_clean() {
    echo "======================================"
    echo "清理生成产物"
    echo "======================================"
    
    if [ -d "${GENERATED_DIR}" ]; then
        rm -rf "${GENERATED_DIR}"
        mkdir -p "${GENERATED_DIR}"
        echo -e "  ${GREEN}已清空${NC}: ${GENERATED_DIR}"
    fi
    
    if [ -d "${BUILD_DIR}" ]; then
        rm -rf "${BUILD_DIR}"
        mkdir -p "${BUILD_DIR}"
        echo -e "  ${GREEN}已清空${NC}: ${BUILD_DIR}"
    fi
    
    echo -e "\n${GREEN}清理完成${NC}"
}

if [ "${CLEAN_ONLY}" = true ]; then
    do_clean
    exit 0
fi

# ============================================================================
# 阶段1：生成代码
# ============================================================================

phase1_generate() {
    echo ""
    echo -e "${BOLD}======================================"
    echo "阶段1：批量生成 C++ 代码"
    echo -e "======================================${NC}"
    echo "输入目录: ${INPUT_DIR}"
    echo "输出目录: ${GENERATED_DIR}"
    
    # 构建文件匹配模式
    if [ -z "${TYPE_FILTER}" ]; then
        local file_pattern="${INPUT_DIR}/*.json"
        echo -e "筛选类型: ${CYAN}全部类型${NC}"
    else
        local file_pattern="${INPUT_DIR}/${PREFIX}${TYPE_FILTER}_*.json"
        echo -e "筛选类型: ${CYAN}${TYPE_FILTER}${NC}"
    fi
    echo ""
    
    # 检查输入目录
    if [ ! -d "${INPUT_DIR}" ]; then
        echo -e "${RED}错误: 输入目录 '${INPUT_DIR}' 不存在${NC}"
        return 1
    fi
    
    # 创建输出目录
    mkdir -p "${GENERATED_DIR}"
    
    # 获取匹配的文件列表
    shopt -s nullglob
    local json_files=(${file_pattern})
    shopt -u nullglob
    
    if [ ${#json_files[@]} -eq 0 ]; then
        echo -e "${YELLOW}警告: 未找到匹配的 JSON 文件${NC}"
        return 1
    fi
    
    echo "找到 ${#json_files[@]} 个 JSON 文件"
    echo ""
    
    local gen_total=0
    local gen_success=0
    local gen_failed=0
    
    for json_file in "${json_files[@]}"; do
        ((gen_total++))
        
        local filename
        filename=$(basename "${json_file}")
        
        # 提取子目录名：NewMessage_struct_4.json -> struct_4, test_direction_send.json -> test_direction_send
        local subdir_name="${filename#${PREFIX}}"
        subdir_name="${subdir_name%.json}"
        
        local output_path="${GENERATED_DIR}/${subdir_name}"
        
        echo -n "  生成 [${gen_total}/${#json_files[@]}] ${filename} -> ${output_path} ... "
        
        if node "${PROJECT_ROOT}/bin/cli.js" -i "${json_file}" -o "${output_path}" --no-format -q > /dev/null 2>&1; then
            echo -e "${GREEN}成功${NC}"
            ((gen_success++))
        else
            echo -e "${RED}失败${NC}"
            ((gen_failed++))
            if [ "${VERBOSE}" = true ]; then
                echo -e "    ${YELLOW}详细输出:${NC}"
                node "${PROJECT_ROOT}/bin/cli.js" -i "${json_file}" -o "${output_path}" --no-format 2>&1 | sed 's/^/    /'
            fi
        fi
    done
    
    echo ""
    echo "生成完成: 总计=${gen_total}, 成功=${gen_success}, 失败=${gen_failed}"
    
    if [ ${gen_failed} -gt 0 ]; then
        echo -e "${YELLOW}警告: ${gen_failed} 个文件生成失败，对应的测试将被跳过${NC}"
    fi
    
    return 0
}

# ============================================================================
# 辅助函数
# ============================================================================

# 从测试文件中提取 bool test_xxx() 函数名
extract_test_functions() {
    local test_file="$1"
    # 匹配 "bool test_xxx(" 格式的函数声明（排除注释行）
    grep -E '^bool test_[a-zA-Z0-9_]+\s*\(' "${test_file}" | \
        sed -E 's/^bool ([a-zA-Z0-9_]+)\s*\(.*/\1/' || true
}

# 为单个测试文件生成 main() 包装器
generate_main_wrapper() {
    local test_file="$1"
    local wrapper_file="$2"
    local test_name
    test_name=$(basename "${test_file}" .cpp)
    
    # 提取测试函数名
    local functions
    functions=$(extract_test_functions "${test_file}")
    
    if [ -z "${functions}" ]; then
        echo -e "    ${YELLOW}警告: 未找到测试函数${NC}"
        return 1
    fi
    
    # 生成 main wrapper
    {
        echo "// 自动生成的 main 函数包装器"
        echo "// 测试文件: ${test_name}.cpp"
        echo "#include <iostream>"
        echo ""
        
        # 前向声明所有测试函数
        while IFS= read -r func; do
            echo "extern bool ${func}();"
        done <<< "${functions}"
        
        echo ""
        echo "int main() {"
        echo "    std::cout << \"======================================\" << std::endl;"
        echo "    std::cout << \"运行测试: ${test_name}\" << std::endl;"
        echo "    std::cout << \"======================================\" << std::endl;"
        echo ""
        echo "    bool all_passed = true;"
        echo ""
        
        while IFS= read -r func; do
            echo "    all_passed &= ${func}();"
        done <<< "${functions}"
        
        echo ""
        echo "    std::cout << \"======================================\" << std::endl;"
        echo "    if (all_passed) {"
        echo "        std::cout << \"[ALL PASSED] ${test_name}\" << std::endl;"
        echo "        return 0;"
        echo "    } else {"
        echo "        std::cout << \"[SOME FAILED] ${test_name}\" << std::endl;"
        echo "        return 1;"
        echo "    }"
        echo "}"
    } > "${wrapper_file}"
    
    return 0
}

# 从测试文件名推导生成代码子目录名
# test_newmessage_array_1_codec -> array_1（去掉 test_newmessage_ 前缀）
# test_newmessage_padding_reserved_2_codec -> padding_reserved_2
# test_direction_send_codec -> test_direction_send（前缀不匹配时原样保留）
get_generated_subdir() {
    local test_name="$1"
    # 去掉 test_newmessage_ 前缀（不匹配则原样保留）和 _codec 后缀
    local subdir="${test_name#test_newmessage_}"
    subdir="${subdir%_codec}"
    echo "${subdir}"
}

# ============================================================================
# 阶段2：编译测试
# ============================================================================

phase2_compile() {
    echo ""
    echo -e "${BOLD}======================================"
    echo "阶段2：编译单元测试"
    echo -e "======================================${NC}"
    echo "编译器: ${CXX}"
    echo "编译选项: ${CXXFLAGS}"
    echo "构建目录: ${BUILD_DIR}"
    echo ""
    
    # 创建构建目录
    mkdir -p "${BUILD_DIR}"
    mkdir -p "${MAIN_WRAPPER_DIR}"
    
    # 构建测试文件匹配模式
    local test_pattern
    if [ -z "${TYPE_FILTER}" ]; then
        test_pattern="${TEST_DIR}/test_*_codec.cpp"
    else
        # 将类型过滤器转换为小写用于匹配测试文件
        local lower_filter
        lower_filter=$(echo "${TYPE_FILTER}" | tr '[:upper:]' '[:lower:]')
        test_pattern="${TEST_DIR}/test_*${lower_filter}_*_codec.cpp"
    fi
    
    shopt -s nullglob
    local test_files=(${test_pattern})
    shopt -u nullglob
    
    if [ ${#test_files[@]} -eq 0 ]; then
        echo -e "${YELLOW}警告: 未找到匹配的测试文件${NC}"
        return 1
    fi
    
    echo "找到 ${#test_files[@]} 个测试文件"
    echo ""
    
    local compile_total=0
    local compile_success=0
    local compile_failed=0
    local compile_skipped=0
    local compile_failed_list=()
    
    for test_file in "${test_files[@]}"; do
        ((compile_total++))
        
        local test_name
        test_name=$(basename "${test_file}" .cpp)
        local gen_subdir
        gen_subdir=$(get_generated_subdir "${test_name}")
        local gen_dir="${GENERATED_DIR}/${gen_subdir}"
        
        echo -n "  编译 [${compile_total}/${#test_files[@]}] ${test_name} ... "
        
        # 检查生成代码子目录是否存在
        if [ ! -d "${gen_dir}" ]; then
            echo -e "${YELLOW}跳过（未找到生成目录 ${gen_subdir}/）${NC}"
            ((compile_skipped++))
            continue
        fi
        
        # 查找生成目录中所有 .cpp 文件
        shopt -s nullglob
        local generated_cpps=("${gen_dir}"/*.cpp)
        shopt -u nullglob
        
        # 检查是否有生成代码
        if [ ${#generated_cpps[@]} -eq 0 ]; then
            echo -e "${YELLOW}跳过（未找到生成代码）${NC}"
            ((compile_skipped++))
            continue
        fi
        
        # 检查是否存在 *_codec.h
        shopt -s nullglob
        local codec_headers=("${gen_dir}"/*_codec.h)
        shopt -u nullglob
        if [ ${#codec_headers[@]} -eq 0 ]; then
            echo -e "${YELLOW}跳过（缺少 *_codec.h）${NC}"
            ((compile_skipped++))
            continue
        fi
        
        # 生成 main 包装器
        local wrapper_file="${MAIN_WRAPPER_DIR}/main_${test_name}.cpp"
        if ! generate_main_wrapper "${test_file}" "${wrapper_file}"; then
            echo -e "${YELLOW}跳过（无测试函数）${NC}"
            ((compile_skipped++))
            continue
        fi
        
        # 编译：-I 直接指向生成代码子目录
        local output_binary="${BUILD_DIR}/${test_name}"
        local compile_cmd=(
            "${CXX}" ${CXXFLAGS}
            -I "${TEST_DIR}"
            -I "${gen_dir}"
            "${test_file}"
            "${wrapper_file}"
            "${generated_cpps[@]}"
            -o "${output_binary}"
        )
        
        local compile_output
        if compile_output=$("${compile_cmd[@]}" 2>&1); then
            echo -e "${GREEN}成功${NC}"
            ((compile_success++))
        else
            echo -e "${RED}失败${NC}"
            ((compile_failed++))
            compile_failed_list+=("${test_name}")
            if [ "${VERBOSE}" = true ]; then
                echo -e "    ${YELLOW}编译命令:${NC}"
                echo "    ${compile_cmd[*]}" | sed 's/^/    /'
                echo -e "    ${YELLOW}错误输出:${NC}"
                echo "${compile_output}" | sed 's/^/    /'
            else
                # 即使非 verbose 模式，也显示前几行错误
                echo "${compile_output}" | head -5 | sed 's/^/    /'
                local line_count
                line_count=$(echo "${compile_output}" | wc -l)
                if [ "${line_count}" -gt 5 ]; then
                    echo "    ... (共 ${line_count} 行，使用 --verbose 查看全部)"
                fi
            fi
        fi
    done
    
    echo ""
    echo "编译完成: 总计=${compile_total}, 成功=${compile_success}, 失败=${compile_failed}, 跳过=${compile_skipped}"
    
    if [ ${compile_failed} -gt 0 ]; then
        echo -e "${RED}编译失败的测试:${NC}"
        for name in "${compile_failed_list[@]}"; do
            echo -e "  ${RED}- ${name}${NC}"
        done
    fi
    
    # 将失败列表写入文件供阶段3使用
    if [ ${#compile_failed_list[@]} -gt 0 ]; then
        printf '%s\n' "${compile_failed_list[@]}" > "${BUILD_DIR}/.compile_failed_list"
    else
        > "${BUILD_DIR}/.compile_failed_list"
    fi
    
    return 0
}

# ============================================================================
# 阶段3：运行测试
# ============================================================================

phase3_run() {
    echo ""
    echo -e "${BOLD}======================================"
    echo "阶段3：运行单元测试"
    echo -e "======================================${NC}"
    echo ""
    
    # 构建测试二进制文件匹配模式
    local binary_pattern
    if [ -z "${TYPE_FILTER}" ]; then
        binary_pattern="${BUILD_DIR}/test_*_codec"
    else
        local lower_filter
        lower_filter=$(echo "${TYPE_FILTER}" | tr '[:upper:]' '[:lower:]')
        binary_pattern="${BUILD_DIR}/test_*${lower_filter}_*_codec"
    fi
    
    shopt -s nullglob
    local test_binaries=(${binary_pattern})
    shopt -u nullglob
    
    if [ ${#test_binaries[@]} -eq 0 ]; then
        echo -e "${YELLOW}警告: 未找到已编译的测试二进制文件${NC}"
        return 1
    fi
    
    echo "找到 ${#test_binaries[@]} 个测试可执行文件"
    echo ""
    
    local run_total=0
    local run_passed=0
    local run_failed=0
    local run_failed_list=()
    
    for test_binary in "${test_binaries[@]}"; do
        ((run_total++))
        
        local binary_name
        binary_name=$(basename "${test_binary}")
        
        echo -e "  运行 [${run_total}/${#test_binaries[@]}] ${BLUE}${binary_name}${NC}"
        
        local run_output
        local exit_code=0
        if run_output=$("${test_binary}" 2>&1); then
            exit_code=0
        else
            exit_code=$?
        fi
        
        if [ ${exit_code} -eq 0 ]; then
            echo -e "    ${GREEN}[PASSED]${NC} 退出码: 0"
            ((run_passed++))
        else
            echo -e "    ${RED}[FAILED]${NC} 退出码: ${exit_code}"
            ((run_failed++))
            run_failed_list+=("${binary_name}")
        fi
        
        # 显示测试输出（缩进处理）
        if [ "${VERBOSE}" = true ] || [ ${exit_code} -ne 0 ]; then
            echo "${run_output}" | sed 's/^/      /'
        fi
        
        echo ""
    done
    
    echo "======================================"
    echo "测试运行完成"
    echo "======================================"
    echo -e "总计: ${run_total}"
    echo -e "通过: ${GREEN}${run_passed}${NC}"
    echo -e "失败: ${RED}${run_failed}${NC}"
    
    if [ ${run_failed} -gt 0 ]; then
        echo ""
        echo -e "${RED}运行失败的测试:${NC}"
        for name in "${run_failed_list[@]}"; do
            echo -e "  ${RED}- ${name}${NC}"
        done
    fi
    
    echo "======================================"
    
    return ${run_failed}
}

# ============================================================================
# 主流程
# ============================================================================

main() {
    echo ""
    echo -e "${BOLD}======================================"
    echo "  单协议 C++ 代码生成与测试一体化脚本"
    echo -e "======================================${NC}"
    echo "项目根目录: ${PROJECT_ROOT}"
    echo "测试根目录: ${SINGLE_TEST_DIR}"
    echo "时间: $(date '+%Y-%m-%d %H:%M:%S')"
    if [ -n "${TYPE_FILTER}" ]; then
        echo -e "类型过滤: ${CYAN}${TYPE_FILTER}${NC}"
    fi
    
    local final_exit_code=0
    
    # 阶段1：生成代码
    if [ "${SKIP_GENERATE}" = false ]; then
        if ! phase1_generate; then
            echo -e "\n${RED}阶段1失败，中止执行${NC}"
            exit 1
        fi
    else
        echo ""
        echo -e "${YELLOW}跳过阶段1（代码生成）${NC}"
        # 验证 generated 目录存在
        if [ ! -d "${GENERATED_DIR}" ]; then
            echo -e "${RED}错误: ${GENERATED_DIR} 不存在，请先运行代码生成${NC}"
            exit 1
        fi
    fi
    
    # 阶段2：编译测试
    if [ "${SKIP_COMPILE}" = false ]; then
        phase2_compile
    else
        echo ""
        echo -e "${YELLOW}跳过阶段2（编译）${NC}"
    fi
    
    # 阶段3：运行测试
    if ! phase3_run; then
        final_exit_code=1
    fi
    
    echo ""
    if [ ${final_exit_code} -eq 0 ]; then
        echo -e "${GREEN}${BOLD}全部完成：所有测试通过！${NC}"
    else
        echo -e "${RED}${BOLD}完成：部分测试失败${NC}"
    fi
    
    exit ${final_exit_code}
}

# 运行主流程
main
