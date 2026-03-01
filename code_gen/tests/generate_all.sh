#!/bin/bash

# ====================================
# 批量生成C++文件脚本
# 单独生成的命令为：
# node bin/cli.js -i tests/generate_json/NewMessage_struct_7.json -o ./output/struct_7
# ====================================

# 配置变量 - 可以根据需要快速调整
INPUT_DIR="./tests/generate_json"    # JSON文件输入目录
OUTPUT_DIR="./output"              # C++文件输出目录
PREFIX="NewMessage_"               # 文件名前缀（用于提取输出子目录名）

# 颜色输出
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# 计数器
total=0
success=0
failed=0

# 显示帮助信息
show_help() {
    echo "用法: $0 [类型]"
    echo ""
    echo "参数:"
    echo "  无参数    处理所有JSON文件"
    echo "  <类型>    只处理指定类型的JSON文件"
    echo ""
    echo "示例:"
    echo "  $0              # 处理所有 NewMessage_*.json"
    echo "  $0 struct       # 只处理 NewMessage_struct_*.json"
    echo "  $0 array        # 只处理 NewMessage_array_*.json"
    echo "  $0 command      # 只处理 NewMessage_command_*.json"
    echo ""
    echo "可用类型: struct, array, command, bitfield, bcd, encode,"
    echo "         float, messageld, padding_reserved, signedInt,"
    echo "         string, timestamp, unsignedInt 等"
}

# 处理命令行参数
TYPE_FILTER="$1"

# 检查是否请求帮助
if [ "${TYPE_FILTER}" = "-h" ] || [ "${TYPE_FILTER}" = "--help" ]; then
    show_help
    exit 0
fi

# 构建文件匹配模式
if [ -z "${TYPE_FILTER}" ]; then
    # 无参数：处理所有JSON文件
    FILE_PATTERN="${INPUT_DIR}/${PREFIX}*.json"
    TYPE_DESC="全部类型"
else
    # 有参数：只处理指定类型的JSON文件
    FILE_PATTERN="${INPUT_DIR}/${PREFIX}${TYPE_FILTER}_*.json"
    TYPE_DESC="${TYPE_FILTER}"
fi

echo "======================================"
echo "批量生成C++文件"
echo "======================================"
echo "输入目录: ${INPUT_DIR}"
echo "输出目录: ${OUTPUT_DIR}"
echo -e "筛选类型: ${CYAN}${TYPE_DESC}${NC}"
echo "匹配模式: ${FILE_PATTERN}"
echo "======================================"
echo ""

# 检查输入目录是否存在
if [ ! -d "${INPUT_DIR}" ]; then
    echo -e "${RED}错误: 输入目录 '${INPUT_DIR}' 不存在${NC}"
    exit 1
fi

# 创建输出目录（如果不存在）
mkdir -p "${OUTPUT_DIR}"

# 检查是否有匹配的文件
shopt -s nullglob
json_files=(${FILE_PATTERN})
shopt -u nullglob

if [ ${#json_files[@]} -eq 0 ]; then
    echo -e "${YELLOW}警告: 未找到匹配的JSON文件${NC}"
    echo -e "${YELLOW}匹配模式: ${FILE_PATTERN}${NC}"
    if [ -n "${TYPE_FILTER}" ]; then
        echo -e "${YELLOW}提示: 请检查类型 '${TYPE_FILTER}' 是否正确${NC}"
    fi
    exit 0
fi

echo "找到 ${#json_files[@]} 个匹配的JSON文件"
echo ""

# 遍历匹配的JSON文件
for json_file in "${json_files[@]}"; do
    
    ((total++))
    
    # 提取文件名（不含路径）
    filename=$(basename "${json_file}")
    
    # 提取输出子目录名（去掉前缀和.json后缀）
    # 例如: NewMessage_struct_4.json -> struct_4
    subdir_name="${filename#${PREFIX}}"  # 去掉前缀
    subdir_name="${subdir_name%.json}"   # 去掉.json后缀
    
    # 构建输出目录路径
    output_path="${OUTPUT_DIR}/${subdir_name}"
    
    echo -n "处理 [${total}] ${filename} -> ${output_path} ... "
    
    # 执行生成命令
    if node bin/cli.js -i "${json_file}" -o "${output_path}" > /dev/null 2>&1; then
        echo -e "${GREEN}成功${NC}"
        ((success++))
    else
        echo -e "${RED}失败${NC}"
        ((failed++))
    fi
done

echo ""
echo "======================================"
echo "生成完成"
echo "======================================"
echo -e "总计: ${total}"
echo -e "成功: ${GREEN}${success}${NC}"
echo -e "失败: ${RED}${failed}${NC}"
echo "======================================"

# 如果有失败的，返回非零退出码
if [ ${failed} -gt 0 ]; then
    exit 1
fi

exit 0
