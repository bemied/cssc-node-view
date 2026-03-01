#!/bin/bash

# ====================================
# 单协议 GoogleTest C++ 代码生成 + CMake 构建 + CTest 运行 一体化脚本
#
# 功能：
#   1. 从 JSON 配置批量生成 C++ 代码（configs/ → generated/）
#   2. 使用 CMake 配置和构建 GoogleTest 测试目标
#   3. 使用 CTest 运行所有测试，汇总结果
#
# 目录结构：
#   tests/single_protocol_gtest/
#   ├── CMakeLists.txt   CMake 构建配置
#   ├── configs/         JSON 配置文件
#   ├── generated/       生成的 C++ 代码（按子目录）
#   ├── cpp_tests/       GoogleTest 单元测试代码
#   └── build/           CMake 构建目录
#
# 用法：
#   ./tests/run_gtest.sh              # 处理所有类型
#   ./tests/run_gtest.sh struct       # 只处理 struct 类型
#   ./tests/run_gtest.sh -s heartbeat.json  # 单文件全流程
#   ./tests/run_gtest.sh -h           # 显示帮助
#
# 依赖：
#   - CMake >= 3.14
#   - GoogleTest 1.12.1 源码位于 tests/third_party/googletest/
#
# 注意：本脚本应在项目根目录下运行
# ====================================

set -euo pipefail

# ============================================================================
# 配置变量
# ============================================================================

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"

GTEST_DIR="${PROJECT_ROOT}/tests/single_protocol_gtest"
INPUT_DIR="${GTEST_DIR}/configs"
GENERATED_DIR="${GTEST_DIR}/generated"
TEST_DIR="${GTEST_DIR}/cpp_tests"
BUILD_DIR="${GTEST_DIR}/build"
GOOGLETEST_DIR="${PROJECT_ROOT}/tests/third_party/googletest-1.12.1"

PREFIX="NewMessage_"
CMAKE="${CMAKE:-cmake}"
CTEST="${CTEST:-ctest}"
BUILD_TYPE="${BUILD_TYPE:-Debug}"
BUILD_JOBS="${BUILD_JOBS:-$(sysctl -n hw.ncpu 2>/dev/null || nproc 2>/dev/null || echo 4)}"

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
    echo "一体化脚本：生成代码 → CMake 构建 → CTest 运行"
    echo ""
    echo "目录结构:"
    echo "  tests/single_protocol_gtest/"
    echo "  ├── CMakeLists.txt   CMake 构建配置"
    echo "  ├── configs/         JSON 配置文件"
    echo "  ├── generated/       生成的 C++ 代码"
    echo "  ├── cpp_tests/       GoogleTest 单元测试代码"
    echo "  └── build/           CMake 构建目录"
    echo ""
    echo "参数:"
    echo "  无参数      处理所有 JSON 文件"
    echo "  <类型>      只处理指定类型 (如 struct, array, unsignedInt 等)"
    echo ""
    echo "选项:"
    echo "  -h, --help          显示帮助信息"
    echo "  -s, --single <json> 指定单个 JSON 配置文件，执行全流程"
    echo "  --skip-generate     跳过代码生成步骤（使用已有的 generated/）"
    echo "  --skip-build        跳过 CMake 构建步骤（使用已有的 build/）"
    echo "  --clean             清理所有生成产物后退出"
    echo "  --rebuild           强制完全重新构建（删除 build/ 后重新配置）"
    echo "  --verbose           显示详细的构建和运行输出"
    echo "  --xml               生成 JUnit XML 测试报告"
    echo "  --json              生成 GoogleTest JSON 测试报告"
    echo "  --detailed-report   生成详细分析报告（含跳过/失败清单）"
    echo "  --html-report       生成 HTML 测试分析报告"
    echo ""
    echo "环境变量:"
    echo "  CMAKE               CMake 路径 (默认: cmake)"
    echo "  BUILD_TYPE          构建类型 (默认: Debug)"
    echo "  BUILD_JOBS          并行构建数 (默认: CPU 核心数)"
    echo ""
    echo "示例:"
    echo "  $0                        # 全量：生成 + 构建 + 运行"
    echo "  $0 struct                 # 只生成和测试 struct 类型"
    echo "  $0 -s configs/heartbeat.json  # 单文件全流程"
    echo "  $0 --single tests/single_protocol_gtest/configs/heartbeat.json"
    echo "  $0 --skip-generate        # 跳过生成，直接构建和运行"
    echo "  $0 --rebuild              # 完全重新构建"
    echo "  $0 --clean                # 清理所有产物"
    echo "  $0 --xml                  # 生成 JUnit XML 报告"
    echo "  $0 --xml --json           # 同时生成 XML + JSON 报告"
    echo "  $0 --detailed-report      # 生成详细分析报告"
    echo "  $0 --html-report          # 生成 HTML 测试报告"
    echo ""
    echo "可用类型: struct, array, command, bitfield, bcd, encode,"
    echo "         float, messageId, padding_reserved, signedInt,"
    echo "         string, timestamp, unsignedInt, comprehensive 等"
}

# ============================================================================
# 参数解析
# ============================================================================

TYPE_FILTER=""
SINGLE_JSON=""
SKIP_GENERATE=false
SKIP_BUILD=false
CLEAN_ONLY=false
REBUILD=false
VERBOSE=false
XML_REPORT=false
JSON_REPORT=false
DETAILED_REPORT=false
HTML_REPORT=false

while [[ $# -gt 0 ]]; do
    case "$1" in
        -h|--help)
            show_help
            exit 0
            ;;
        -s|--single)
            if [[ -z "${2:-}" ]]; then
                echo -e "${RED}错误: --single 选项需要指定一个 JSON 文件路径${NC}"
                exit 1
            fi
            SINGLE_JSON="$2"
            shift 2
            ;;
        --skip-generate)
            SKIP_GENERATE=true
            shift
            ;;
        --skip-build)
            SKIP_BUILD=true
            shift
            ;;
        --clean)
            CLEAN_ONLY=true
            shift
            ;;
        --rebuild)
            REBUILD=true
            shift
            ;;
        --verbose)
            VERBOSE=true
            shift
            ;;
        --xml)
            XML_REPORT=true
            shift
            ;;
        --json)
            JSON_REPORT=true
            shift
            ;;
        --detailed-report)
            DETAILED_REPORT=true
            shift
            ;;
        --html-report|--heml-report)
            HTML_REPORT=true
            shift
            ;;
        -*)
            echo -e "${RED}未知选项: $1${NC}"
            echo "使用 --help 查看帮助"
            exit 1
            ;;
        full|all)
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
# 单文件模式：解析路径并计算相关变量
# ============================================================================

# 单文件模式下的衍生变量（在解析参数后填充）
SINGLE_JSON_RESOLVED=""    # 解析后的 JSON 绝对路径
SINGLE_SUBDIR=""           # 生成代码的子目录名
SINGLE_TARGET=""           # CMake 构建目标名（即测试文件名，不含 .cpp）

resolve_single_json() {
    local input_path="$1"

    # 支持多种路径写法：
    #   1. 绝对路径：/Users/.../configs/heartbeat.json
    #   2. 相对于项目根目录：tests/single_protocol_gtest/configs/heartbeat.json
    #   3. 相对于 configs 目录：heartbeat.json 或 configs/heartbeat.json
    #   4. 不带 .json 后缀：heartbeat
    local resolved=""

    # 自动补全 .json 后缀
    if [[ "${input_path}" != *.json ]]; then
        input_path="${input_path}.json"
    fi

    if [ -f "${input_path}" ]; then
        # 直接路径可用（绝对路径或相对于当前目录）
        resolved="$(cd "$(dirname "${input_path}")" && pwd)/$(basename "${input_path}")"
    elif [ -f "${INPUT_DIR}/${input_path}" ]; then
        # 相对于 configs 目录
        resolved="${INPUT_DIR}/${input_path}"
    elif [ -f "${INPUT_DIR}/$(basename "${input_path}")" ]; then
        # 只传了文件名（可能带了 configs/ 前缀）
        resolved="${INPUT_DIR}/$(basename "${input_path}")"
    elif [ -f "${PROJECT_ROOT}/${input_path}" ]; then
        # 相对于项目根目录
        resolved="${PROJECT_ROOT}/${input_path}"
    fi

    if [ -z "${resolved}" ] || [ ! -f "${resolved}" ]; then
        echo -e "${RED}错误: 找不到 JSON 文件: ${input_path}${NC}"
        echo "尝试过的路径:"
        echo "  - ${input_path}"
        echo "  - ${INPUT_DIR}/${input_path}"
        echo "  - ${INPUT_DIR}/$(basename "${input_path}")"
        echo "  - ${PROJECT_ROOT}/${input_path}"
        exit 1
    fi

    SINGLE_JSON_RESOLVED="${resolved}"

    # 计算生成子目录名
    local filename
    filename=$(basename "${resolved}")
    SINGLE_SUBDIR="${filename#${PREFIX}}"
    SINGLE_SUBDIR="${SINGLE_SUBDIR%.json}"
}

# 根据生成子目录名，查找对应的测试目标
find_test_target() {
    local subdir="$1"
    local subdir_lower
    subdir_lower=$(echo "${subdir}" | tr '[:upper:]' '[:lower:]')

    # 按优先级尝试匹配 cpp_tests 中的测试文件
    local candidates=(
        "test_${subdir}_codec"
        "test_${subdir_lower}_codec"
        "test_newmessage_${subdir_lower}_codec"
    )

    for candidate in "${candidates[@]}"; do
        if [ -f "${TEST_DIR}/${candidate}.cpp" ]; then
            echo "${candidate}"
            return 0
        fi
    done

    # 回退：模糊搜索
    shopt -s nullglob
    local matches=("${TEST_DIR}"/test_*"${subdir_lower}"*_codec.cpp)
    shopt -u nullglob

    if [ ${#matches[@]} -gt 0 ]; then
        basename "${matches[0]}" .cpp
        return 0
    fi

    return 1
}

# 如果指定了 --single，先解析路径
if [ -n "${SINGLE_JSON}" ]; then
    resolve_single_json "${SINGLE_JSON}"
fi

# ============================================================================
# 前置检查
# ============================================================================

check_prerequisites() {
    local missing=false

    # 检查 CMake
    if ! command -v "${CMAKE}" &>/dev/null; then
        echo -e "${RED}错误: 未找到 CMake (${CMAKE})${NC}"
        echo "请安装 CMake >= 3.14: https://cmake.org/download/"
        missing=true
    else
        local cmake_version
        cmake_version=$("${CMAKE}" --version | head -1 | grep -oE '[0-9]+\.[0-9]+')
        echo -e "  CMake: ${GREEN}${cmake_version}${NC}"
    fi

    # 检查 GoogleTest 源码
    if [ ! -f "${GOOGLETEST_DIR}/CMakeLists.txt" ]; then
        echo -e "${RED}错误: 未找到 GoogleTest 源码${NC}"
        echo "请将 GoogleTest 1.12.1 源码放置到: ${GOOGLETEST_DIR}/"
        missing=true
    else
        echo -e "  GoogleTest: ${GREEN}${GOOGLETEST_DIR}${NC}"
    fi

    # 检查 C++ 编译器
    if command -v g++ &>/dev/null; then
        echo -e "  编译器: ${GREEN}$(g++ --version | head -1)${NC}"
    elif command -v clang++ &>/dev/null; then
        echo -e "  编译器: ${GREEN}$(clang++ --version | head -1)${NC}"
    else
        echo -e "${YELLOW}警告: 未检测到 C++ 编译器，CMake 将尝试自动查找${NC}"
    fi

    if [ "${missing}" = true ]; then
        echo -e "\n${RED}前置条件不满足，中止执行${NC}"
        exit 1
    fi
}

# HTML 转义（用于生成简易 HTML 报告）
html_escape() {
    sed \
        -e 's/&/\&amp;/g' \
        -e 's/</\&lt;/g' \
        -e 's/>/\&gt;/g'
}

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
        echo -e "  ${GREEN}已删除${NC}: ${BUILD_DIR}"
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

    # 单文件模式
    if [ -n "${SINGLE_JSON_RESOLVED}" ]; then
        local filename
        filename=$(basename "${SINGLE_JSON_RESOLVED}")
        local output_path="${GENERATED_DIR}/${SINGLE_SUBDIR}"

        echo -e "单文件模式: ${CYAN}${filename}${NC}"
        echo ""

        mkdir -p "${GENERATED_DIR}"

        echo -n "  生成 ${filename} -> ${output_path} ... "

        if node "${PROJECT_ROOT}/bin/cli.js" -i "${SINGLE_JSON_RESOLVED}" -o "${output_path}" --no-format -q > /dev/null 2>&1; then
            echo -e "${GREEN}成功${NC}"
        else
            echo -e "${RED}失败${NC}"
            echo ""
            echo -e "  ${YELLOW}详细输出:${NC}"
            node "${PROJECT_ROOT}/bin/cli.js" -i "${SINGLE_JSON_RESOLVED}" -o "${output_path}" --no-format 2>&1 | sed 's/^/    /'
            return 1
        fi

        echo ""
        echo "生成完成: 总计=1, 成功=1, 失败=0"
        return 0
    fi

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
# 阶段2：CMake 构建
# ============================================================================

phase2_build() {
    echo ""
    echo -e "${BOLD}======================================"
    echo "阶段2：CMake 构建 GoogleTest 测试"
    echo -e "======================================${NC}"
    echo "构建目录: ${BUILD_DIR}"
    echo "构建类型: ${BUILD_TYPE}"
    echo "并行数: ${BUILD_JOBS}"
    echo ""

    # 如果 --rebuild，先删除 build 目录
    if [ "${REBUILD}" = true ] && [ -d "${BUILD_DIR}" ]; then
        echo -e "${YELLOW}强制重新构建：删除已有 build 目录${NC}"
        rm -rf "${BUILD_DIR}"
    fi

    # CMake 配置（仅当 build 目录不存在或缺少 CMakeCache 时）
    if [ ! -f "${BUILD_DIR}/CMakeCache.txt" ]; then
        echo -e "${CYAN}[配置] cmake -B ${BUILD_DIR} -S ${GTEST_DIR} -DCMAKE_BUILD_TYPE=${BUILD_TYPE}${NC}"
        echo ""

        local configure_args=(
            "${CMAKE}"
            -B "${BUILD_DIR}"
            -S "${GTEST_DIR}"
            -DCMAKE_BUILD_TYPE="${BUILD_TYPE}"
        )

        local configure_output
        if configure_output=$("${configure_args[@]}" 2>&1); then
            if [ "${VERBOSE}" = true ]; then
                echo "${configure_output}" | sed 's/^/    /'
            fi
            echo -e "  ${GREEN}CMake 配置成功${NC}"
        else
            echo -e "  ${RED}CMake 配置失败${NC}"
            echo "${configure_output}" | sed 's/^/    /'
            return 1
        fi
        echo ""
    else
        echo -e "  ${CYAN}使用已有的 CMake 配置（使用 --rebuild 强制重新配置）${NC}"
        echo ""
    fi

    # CMake 构建
    echo -e "${CYAN}[构建] cmake --build ${BUILD_DIR} -j ${BUILD_JOBS}${NC}"
    echo ""

    local build_args=(
        "${CMAKE}" --build "${BUILD_DIR}"
        -j "${BUILD_JOBS}"
    )

    if [ "${VERBOSE}" = true ]; then
        build_args+=(--verbose)
    fi

    # 单文件模式：只构建对应的测试目标
    if [ -n "${SINGLE_JSON_RESOLVED}" ]; then
        # 查找对应的测试目标
        SINGLE_TARGET=$(find_test_target "${SINGLE_SUBDIR}" 2>/dev/null || true)

        if [ -z "${SINGLE_TARGET}" ]; then
            echo -e "${RED}错误: 未找到子目录 '${SINGLE_SUBDIR}' 对应的测试文件${NC}"
            echo "  在 ${TEST_DIR}/ 中搜索了以下模式:"
            echo "    test_${SINGLE_SUBDIR}_codec.cpp"
            echo "    test_newmessage_${SINGLE_SUBDIR}_codec.cpp"
            return 1
        fi

        echo -e "  单文件构建目标: ${CYAN}${SINGLE_TARGET}${NC}"

        local target_build_output
        if target_build_output=$("${CMAKE}" --build "${BUILD_DIR}" --target "${SINGLE_TARGET}" -j "${BUILD_JOBS}" 2>&1); then
            if [ "${VERBOSE}" = true ]; then
                echo "${target_build_output}" | sed 's/^/    /'
            fi
            echo -e "  ${GREEN}构建成功${NC}"
        else
            echo -e "  ${RED}构建失败${NC}"
            echo "${target_build_output}" | tail -20 | sed 's/^/    /'
            return 1
        fi

    # 类型过滤模式
    elif [ -n "${TYPE_FILTER}" ]; then
        local lower_filter
        lower_filter=$(echo "${TYPE_FILTER}" | tr '[:upper:]' '[:lower:]')

        # 查找匹配的测试文件名作为构建目标
        shopt -s nullglob
        local target_files=(${TEST_DIR}/test_*${lower_filter}_*_codec.cpp)
        shopt -u nullglob

        if [ ${#target_files[@]} -eq 0 ]; then
            echo -e "${YELLOW}警告: 未找到匹配 '${TYPE_FILTER}' 的测试文件${NC}"
            return 1
        fi

        echo "  筛选构建目标 (${#target_files[@]} 个):"
        for tf in "${target_files[@]}"; do
            local tname
            tname=$(basename "${tf}" .cpp)
            echo "    - ${tname}"
            # 逐个构建指定目标
            local target_build_output
            if target_build_output=$("${CMAKE}" --build "${BUILD_DIR}" --target "${tname}" -j "${BUILD_JOBS}" 2>&1); then
                echo -e "      ${GREEN}成功${NC}"
            else
                echo -e "      ${RED}失败${NC}"
                if [ "${VERBOSE}" = true ]; then
                    echo "${target_build_output}" | sed 's/^/        /'
                else
                    echo "${target_build_output}" | head -5 | sed 's/^/        /'
                fi
            fi
        done
    else
        # 全量构建
        local build_output
        if build_output=$("${build_args[@]}" 2>&1); then
            if [ "${VERBOSE}" = true ]; then
                echo "${build_output}" | sed 's/^/    /'
            fi
            echo -e "  ${GREEN}构建成功${NC}"
        else
            echo -e "  ${RED}构建失败${NC}"
            echo "${build_output}" | tail -20 | sed 's/^/    /'
            local line_count
            line_count=$(echo "${build_output}" | wc -l)
            if [ "${line_count}" -gt 20 ]; then
                echo "    ... (共 ${line_count} 行，使用 --verbose 查看全部)"
            fi
            return 1
        fi
    fi

    echo ""
    return 0
}

# ============================================================================
# 阶段3：CTest 运行测试
# ============================================================================

phase3_run() {
    echo ""
    echo -e "${BOLD}======================================"
    echo "阶段3：运行 GoogleTest 单元测试"
    echo -e "======================================${NC}"
    echo ""

    # 检查 build 目录
    if [ ! -d "${BUILD_DIR}" ]; then
        echo -e "${RED}错误: 构建目录不存在: ${BUILD_DIR}${NC}"
        return 1
    fi

    # ----------------------------------------------------------------
    # 单文件模式：直接运行测试可执行文件
    # ----------------------------------------------------------------
    if [ -n "${SINGLE_JSON_RESOLVED}" ] && [ -n "${SINGLE_TARGET}" ]; then
        local test_binary="${BUILD_DIR}/${SINGLE_TARGET}"

        if [ ! -x "${test_binary}" ]; then
            echo -e "${RED}错误: 测试可执行文件不存在或不可执行: ${test_binary}${NC}"
            return 1
        fi

        echo -e "单文件模式: 直接运行 ${CYAN}${SINGLE_TARGET}${NC}"
        echo ""

        local gtest_args=("${test_binary}" "--gtest_color=yes")

        if [ "${VERBOSE}" = true ]; then
            gtest_args+=("--gtest_print_time=1")
        fi

        # XML/JSON 报告
        if [ "${XML_REPORT}" = true ] || [ "${JSON_REPORT}" = true ]; then
            local report_dir="${BUILD_DIR}/reports"
            mkdir -p "${report_dir}"
            if [ "${XML_REPORT}" = true ]; then
                local xml_file="${report_dir}/${SINGLE_TARGET}.xml"
                gtest_args+=("--gtest_output=xml:${xml_file}")
                echo -e "XML 报告: ${CYAN}${xml_file}${NC}"
            fi
            if [ "${JSON_REPORT}" = true ] && [ "${XML_REPORT}" = false ]; then
                local json_file="${report_dir}/${SINGLE_TARGET}.json"
                gtest_args+=("--gtest_output=json:${json_file}")
                echo -e "JSON 报告: ${CYAN}${json_file}${NC}"
            elif [ "${JSON_REPORT}" = true ] && [ "${XML_REPORT}" = true ]; then
                echo -e "${YELLOW}提示: 单文件模式下同时指定 --xml 和 --json 时，将优先生成 XML。${NC}"
            fi
            echo ""
        fi

        echo -e "${CYAN}[运行] ${gtest_args[*]}${NC}"
        echo ""

        local exit_code=0
        "${gtest_args[@]}" 2>&1 | sed 's/^/  /' || exit_code=$?

        echo ""
        echo "======================================"
        echo "单文件测试运行完成"
        echo "======================================"
        echo -e "配置文件: ${CYAN}$(basename "${SINGLE_JSON_RESOLVED}")${NC}"
        echo -e "生成目录: ${CYAN}${SINGLE_SUBDIR}${NC}"
        echo -e "测试目标: ${CYAN}${SINGLE_TARGET}${NC}"

        if [ ${exit_code} -eq 0 ]; then
            echo -e "结果: ${GREEN}通过${NC}"
        else
            echo -e "结果: ${RED}失败 (exit code: ${exit_code})${NC}"
        fi
        echo "======================================"

        return ${exit_code}
    fi

    # ----------------------------------------------------------------
    # 批量模式：使用 CTest
    # ----------------------------------------------------------------

    # 构建 CTest 筛选参数
    local ctest_args=(
        "${CTEST}"
        --test-dir "${BUILD_DIR}"
        --output-on-failure
        --no-tests=error
    )

    if [ "${VERBOSE}" = true ]; then
        ctest_args+=(--verbose)
    fi

    # 类型过滤
    if [ -n "${TYPE_FILTER}" ]; then
        local lower_filter
        lower_filter=$(echo "${TYPE_FILTER}" | tr '[:upper:]' '[:lower:]')
        ctest_args+=(-R "${lower_filter}")
        echo -e "类型过滤: ${CYAN}${lower_filter}${NC}"
    fi

    # XML/JSON 报告（通过逐个执行测试二进制生成 GoogleTest 报告）
    if [ "${XML_REPORT}" = true ] || [ "${JSON_REPORT}" = true ]; then
        local report_dir="${BUILD_DIR}/reports"
        mkdir -p "${report_dir}"
        echo -e "报告输出目录: ${CYAN}${report_dir}${NC}"
        echo ""

        echo -e "${CYAN}生成 GoogleTest 报告...${NC}"
        local binary_pattern
        if [ -n "${TYPE_FILTER}" ]; then
            local lower_filter
            lower_filter=$(echo "${TYPE_FILTER}" | tr '[:upper:]' '[:lower:]')
            binary_pattern="${BUILD_DIR}/test_*${lower_filter}_*_codec"
        else
            binary_pattern="${BUILD_DIR}/test_*_codec"
        fi

        shopt -s nullglob
        local test_binaries=(${binary_pattern})
        shopt -u nullglob

        local report_total=0
        local report_failed=0

        for test_binary in "${test_binaries[@]}"; do
            local binary_name
            binary_name=$(basename "${test_binary}")
            ((report_total++))

            local one_failed=0
            if [ "${XML_REPORT}" = true ]; then
                local xml_file="${report_dir}/${binary_name}.xml"
                if ! "${test_binary}" --gtest_output="xml:${xml_file}" >/dev/null 2>&1; then
                    one_failed=1
                fi
            fi
            if [ "${JSON_REPORT}" = true ]; then
                local json_file="${report_dir}/${binary_name}.json"
                if ! "${test_binary}" --gtest_output="json:${json_file}" >/dev/null 2>&1; then
                    one_failed=1
                fi
            fi
            if [ ${one_failed} -eq 1 ]; then
                ((report_failed++))
            fi
        done

        echo -e "  报告生成: 目标=${report_total}, 失败目标=${report_failed}"
        if [ "${XML_REPORT}" = true ]; then
            echo -e "  XML: ${CYAN}${report_dir}/*.xml${NC}"
        fi
        if [ "${JSON_REPORT}" = true ]; then
            echo -e "  JSON: ${CYAN}${report_dir}/*.json${NC}"
        fi
        echo ""
    fi

    local junit_file=""
    if [ "${DETAILED_REPORT}" = true ]; then
        local report_dir="${BUILD_DIR}/reports"
        mkdir -p "${report_dir}"
        junit_file="${report_dir}/ctest_junit.xml"
        ctest_args+=(--output-junit "${junit_file}")
    fi

    # 运行 CTest
    echo -e "${CYAN}[运行] ${ctest_args[*]}${NC}"
    echo ""

    local run_output
    local exit_code=0

    if run_output=$("${ctest_args[@]}" 2>&1); then
        exit_code=0
    else
        exit_code=$?
    fi

    # 显示 CTest 输出
    echo "${run_output}" | sed 's/^/  /'
    echo ""

    # 解析 CTest 输出中的统计信息（稳健解析，避免 "0 tests failed out of N" 被误判为总计 0）
    local total_tests=0
    local failed_tests=0
    local skipped_tests=0
    local passed_tests=0

    if [[ "${run_output}" =~ ([0-9]+)[[:space:]]+tests?[[:space:]]+failed[[:space:]]+out[[:space:]]+of[[:space:]]+([0-9]+) ]]; then
        failed_tests="${BASH_REMATCH[1]}"
        total_tests="${BASH_REMATCH[2]}"
    elif [[ "${run_output}" =~ [Aa]ll[[:space:]]+([0-9]+)[[:space:]]+tests?[[:space:]]+passed ]]; then
        total_tests="${BASH_REMATCH[1]}"
        failed_tests=0
    fi

    skipped_tests=$(echo "${run_output}" | awk '
        /The following tests did not run:/ {in_skip=1; next}
        in_skip && /^[[:space:]]*[0-9]+[[:space:]]+-/ {count++; next}
        in_skip && /^[[:space:]]*$/ {in_skip=0}
        END {print count+0}
    ')

    passed_tests=$(( total_tests - failed_tests - skipped_tests ))
    if [ "${passed_tests}" -lt 0 ]; then
        passed_tests=0
    fi

    echo "======================================"
    echo "测试运行完成"
    echo "======================================"
    echo -e "总计: ${total_tests}"
    echo -e "通过: ${GREEN}${passed_tests}${NC}"
    echo -e "失败: ${RED}${failed_tests}${NC}"
    echo -e "跳过: ${YELLOW}${skipped_tests}${NC}"

    if [ "${DETAILED_REPORT}" = true ]; then
        local report_dir="${BUILD_DIR}/reports"
        local summary_file="${report_dir}/ctest_summary.txt"

        local skipped_list
        skipped_list=$(echo "${run_output}" | awk '
            /The following tests did not run:/ {in_skip=1; next}
            in_skip && /^[[:space:]]*[0-9]+[[:space:]]+-/ {
                line=$0
                sub(/^[[:space:]]*/, "", line)
                print line
                next
            }
            in_skip && /^[[:space:]]*$/ {in_skip=0}
        ')

        local failed_list
        failed_list=$(echo "${run_output}" | awk '
            /The following tests FAILED:/ {in_failed=1; next}
            in_failed && /^[[:space:]]*[0-9]+[[:space:]]+-/ {
                line=$0
                sub(/^[[:space:]]*/, "", line)
                print line
                next
            }
            in_failed && /^[[:space:]]*$/ {in_failed=0}
        ')

        {
            echo "CTest 详细测试报告"
            echo "生成时间: $(date '+%Y-%m-%d %H:%M:%S')"
            echo "构建目录: ${BUILD_DIR}"
            echo "总计: ${total_tests}"
            echo "通过: ${passed_tests}"
            echo "失败: ${failed_tests}"
            echo "跳过: ${skipped_tests}"
            if [ -n "${junit_file}" ]; then
                echo "JUnit: ${junit_file}"
            fi
            echo ""
            echo "=== 跳过测试列表 ==="
            if [ -n "${skipped_list}" ]; then
                echo "${skipped_list}"
            else
                echo "(无)"
            fi
            echo ""
            echo "=== 失败测试列表 ==="
            if [ -n "${failed_list}" ]; then
                echo "${failed_list}"
            else
                echo "(无)"
            fi
        } > "${summary_file}"

        echo -e "详细报告: ${CYAN}${summary_file}${NC}"
        if [ -n "${junit_file}" ]; then
            echo -e "JUnit 报告: ${CYAN}${junit_file}${NC}"
        fi
    fi

    if [ "${HTML_REPORT}" = true ]; then
        local report_dir="${BUILD_DIR}/reports"
        mkdir -p "${report_dir}"
        local html_file="${report_dir}/ctest_report.html"

        local skipped_list_raw
        skipped_list_raw=$(echo "${run_output}" | awk '
            /The following tests did not run:/ {in_skip=1; next}
            in_skip && /^[[:space:]]*[0-9]+[[:space:]]+-/ {
                line=$0
                sub(/^[[:space:]]*/, "", line)
                print line
                next
            }
            in_skip && /^[[:space:]]*$/ {in_skip=0}
        ')

        local failed_list_raw
        failed_list_raw=$(echo "${run_output}" | awk '
            /The following tests FAILED:/ {in_failed=1; next}
            in_failed && /^[[:space:]]*[0-9]+[[:space:]]+-/ {
                line=$0
                sub(/^[[:space:]]*/, "", line)
                print line
                next
            }
            in_failed && /^[[:space:]]*$/ {in_failed=0}
        ')

        local skipped_list_html
        local failed_list_html
        skipped_list_html=$(printf "%s" "${skipped_list_raw}" | html_escape)
        failed_list_html=$(printf "%s" "${failed_list_raw}" | html_escape)

        if [ -z "${skipped_list_html}" ]; then
            skipped_list_html="(无)"
        fi
        if [ -z "${failed_list_html}" ]; then
            failed_list_html="(无)"
        fi

        local overall_text="全部通过"
        local overall_color="#0a7f2e"
        if [ "${failed_tests}" -gt 0 ]; then
            overall_text="存在失败"
            overall_color="#b00020"
        fi

        local junit_info="未生成"
        if [ -n "${junit_file}" ]; then
            junit_info="${junit_file}"
        fi

        cat > "${html_file}" <<EOF
<!doctype html>
<html lang="zh-CN">
<head>
  <meta charset="utf-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1" />
  <title>CTest HTML 报告</title>
  <style>
    body { font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif; margin: 24px; color: #222; }
    h1 { margin: 0 0 8px; }
    .meta { color: #666; margin-bottom: 20px; }
    .grid { display: grid; grid-template-columns: repeat(4, minmax(120px, 1fr)); gap: 12px; margin: 16px 0; }
    .card { border: 1px solid #ddd; border-radius: 8px; padding: 12px; background: #fafafa; }
    .label { font-size: 12px; color: #666; }
    .value { font-size: 24px; font-weight: 700; margin-top: 6px; }
    .ok { color: #0a7f2e; }
    .warn { color: #b26a00; }
    .err { color: #b00020; }
    pre { background: #f6f8fa; border: 1px solid #e5e7eb; border-radius: 8px; padding: 12px; overflow: auto; white-space: pre-wrap; }
    .line { margin: 8px 0; }
  </style>
</head>
<body>
  <h1>CTest HTML 报告</h1>
  <div class="meta">生成时间: $(date '+%Y-%m-%d %H:%M:%S')</div>
  <div class="line">构建目录: ${BUILD_DIR}</div>
  <div class="line">总体状态: <strong style="color: ${overall_color};">${overall_text}</strong></div>
  <div class="line">JUnit 文件: ${junit_info}</div>

  <div class="grid">
    <div class="card"><div class="label">总计</div><div class="value">${total_tests}</div></div>
    <div class="card"><div class="label">通过</div><div class="value ok">${passed_tests}</div></div>
    <div class="card"><div class="label">失败</div><div class="value err">${failed_tests}</div></div>
    <div class="card"><div class="label">跳过</div><div class="value warn">${skipped_tests}</div></div>
  </div>

  <h2>跳过测试列表</h2>
  <pre>${skipped_list_html}</pre>

  <h2>失败测试列表</h2>
  <pre>${failed_list_html}</pre>
</body>
</html>
EOF

        echo -e "HTML 报告: ${CYAN}${html_file}${NC}"
    fi

    if [ ${exit_code} -ne 0 ]; then
        echo ""
        echo -e "${RED}提示: 使用以下命令查看失败详情:${NC}"
        echo "  ${CTEST} --test-dir ${BUILD_DIR} --rerun-failed --output-on-failure"
    fi

    echo "======================================"

    return ${exit_code}
}

# ============================================================================
# 主流程
# ============================================================================

main() {
    echo ""
    echo -e "${BOLD}======================================"
    echo "  单协议 GoogleTest 代码生成与测试一体化脚本"
    echo -e "======================================${NC}"
    echo "项目根目录: ${PROJECT_ROOT}"
    echo "测试根目录: ${GTEST_DIR}"
    echo "时间: $(date '+%Y-%m-%d %H:%M:%S')"
    if [ -n "${SINGLE_JSON_RESOLVED}" ]; then
        echo -e "运行模式: ${CYAN}单文件模式${NC}"
        echo -e "配置文件: ${CYAN}$(basename "${SINGLE_JSON_RESOLVED}")${NC}"
        echo -e "生成子目录: ${CYAN}${SINGLE_SUBDIR}${NC}"
    elif [ -n "${TYPE_FILTER}" ]; then
        echo -e "类型过滤: ${CYAN}${TYPE_FILTER}${NC}"
    fi
    echo ""

    # 前置检查
    echo -e "${BOLD}前置检查:${NC}"
    check_prerequisites
    echo ""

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
        if [ ! -d "${GENERATED_DIR}" ]; then
            echo -e "${RED}错误: ${GENERATED_DIR} 不存在，请先运行代码生成${NC}"
            exit 1
        fi
    fi

    # 阶段2：CMake 构建
    if [ "${SKIP_BUILD}" = false ]; then
        if ! phase2_build; then
            echo -e "\n${RED}阶段2失败，中止执行${NC}"
            exit 1
        fi
    else
        echo ""
        echo -e "${YELLOW}跳过阶段2（CMake 构建）${NC}"
        if [ ! -d "${BUILD_DIR}" ]; then
            echo -e "${RED}错误: ${BUILD_DIR} 不存在，请先运行构建${NC}"
            exit 1
        fi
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
