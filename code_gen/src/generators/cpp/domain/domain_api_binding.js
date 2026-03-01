/**
 * Domain API Binding
 *
 * 职责：运行时框架 API 绑定
 *
 * 约束（来自 AGENTS.md）：
 * - 负责 API 绑定（抽象操作 → 运行时框架 API）
 * - 禁止生成控制流代码
 */

/**
 * 获取范围校验 API 名称
 *
 * @param {boolean} isSingleRange - 是否为单范围
 * @returns {string} 运行时框架 API 名称
 */
function validateRangeApi(isSingleRange) {
    return isSingleRange ? 'validate_range_single' : 'validate_multi_range';
}

/**
 * Padding/Reserved 位级填充 API 绑定
 *
 * @returns {string} 运行时框架 API 名称
 */
function paddingBitFillApi() {
    return 'fill_bits_pattern_generic';
}

/**
 * Timestamp 解析侧：将配置 unit 绑定到 protocol_timestamp 的 “unit -> nanos” API
 *
 * @param {string} unit - Timestamp.unit
 * @returns {string} 运行时框架 API 名称（含命名空间前缀）
 */
function timestampUnitToNanosApi(unit) {
    const apiMap = {
        'seconds': 'protocol_timestamp::seconds_to_nanos',
        'milliseconds': 'protocol_timestamp::millis_to_nanos',
        'microseconds': 'protocol_timestamp::micros_to_nanos',
        'nanoseconds': 'protocol_timestamp::nanos_to_nanos',
        'day-milliseconds': 'protocol_timestamp::day_millis_to_nanos',
        'day-0.1milliseconds': 'protocol_timestamp::day_0_1_millis_to_nanos'
    };

    return apiMap[unit] || '';
}

/**
 * Timestamp 序列化侧：将配置 unit 绑定到 protocol_timestamp 的 “nanos -> unit” API
 *
 * @param {string} unit - Timestamp.unit
 * @returns {string} 运行时框架 API 名称（含命名空间前缀）
 */
function timestampNanosToUnitApi(unit) {
    const apiMap = {
        'seconds': 'protocol_timestamp::nanos_to_seconds',
        'milliseconds': 'protocol_timestamp::nanos_to_millis',
        'microseconds': 'protocol_timestamp::nanos_to_micros',
        'nanoseconds': 'protocol_timestamp::nanos_to_nanos',
        'day-milliseconds': 'protocol_timestamp::nanos_to_day_millis',
        'day-0.1milliseconds': 'protocol_timestamp::nanos_to_day_0_1_millis'
    };

    return apiMap[unit] || '';
}

/**
 * 解析 validWhen 引用路径，处理 Command 扁平化与 Bitfield 子字段访问
 *
 * 遍历原始协议字段定义，逐段匹配路径：
 * - Command 类型：跳过该段（扁平化），继续在 cases 中解析
 * - Bitfield 类型且有后续子字段：保留路径，标记 prefix = 'result'
 * - Struct 类型：保留段名，递归进入子字段
 * - 其他/叶子：保留段名，prefix = 'raw'
 *
 * @param {Array} fields - 协议字段定义数组
 * @param {Array} pathSegments - validWhen 引用路径段
 * @returns {{ resolvedPath: string[], prefix: string }}
 */
function resolveValidWhenPath(fields, pathSegments) {
    return resolveHelper(fields, pathSegments, []);
}

function resolveHelper(fields, pathSegments, accumPath) {
    if (!Array.isArray(fields) || pathSegments.length === 0) {
        return { resolvedPath: [...accumPath, ...pathSegments], prefix: 'raw' };
    }

    const [head, ...tail] = pathSegments;
    const field = fields.find(f => f.fieldName === head);

    if (!field) {
        return { resolvedPath: [...accumPath, ...pathSegments], prefix: 'raw' };
    }

    if (field.type === 'Command') {
        const caseFields = field.cases ? Object.values(field.cases) : [];
        return resolveHelper(caseFields, tail, accumPath);
    }

    if (field.type === 'Bitfield' && tail.length > 0) {
        return { resolvedPath: [...accumPath, head, ...tail], prefix: 'result' };
    }

    if (field.type === 'Struct' && Array.isArray(field.fields) && tail.length > 0) {
        return resolveHelper(field.fields, tail, [...accumPath, head]);
    }

    return { resolvedPath: [...accumPath, head, ...tail], prefix: 'raw' };
}

/**
 * 创建 validWhen 访问路径构建器（闭包绑定协议字段定义）
 *
 * 通过闭包捕获协议字段定义，使返回的函数在将 validWhen 逻辑路径
 * 映射为 C++ 访问表达式时，能正确处理 Command 扁平化等结构映射。
 *
 * @param {Array} protocolFields - 原始协议字段定义数组
 * @returns {Function} buildValidWhenAccessPath 闭包
 */
function createValidWhenAccessPathBuilder(protocolFields) {
    /**
     * 构建 validWhen 条件的 C++ 访问路径
     *
     * @param {Object} validWhen - validWhen ViewModel
     * @param {string} [_prefix] - （已弃用，保留以兼容模板调用侧）
     * @param {string} [_nestedPrefix] - （已弃用，保留以兼容模板调用侧）
     * @returns {string} C++ 访问表达式
     */
    return function buildValidWhenAccessPath(validWhen, _prefix, _nestedPrefix) {
        if (!validWhen) return '';

        if (!validWhen.isNestedRef) {
            return `raw.${validWhen.refFieldName}`;
        }

        const { resolvedPath, prefix } = resolveValidWhenPath(
            protocolFields, validWhen.refFieldPath
        );
        return `${prefix}.${resolvedPath.join('.')}`;
    };
}

/**
 * 注册 Domain API Binding Filters 到 Nunjucks 环境
 *
 * @param {Object} env - Nunjucks 环境
 * @param {Array} protocolFields - 原始协议字段定义数组
 */
function registerDomainApiBindingFilters(env, protocolFields) {
    env.addFilter('validateRangeApi', validateRangeApi);
    env.addFilter('paddingBitFillApi', paddingBitFillApi);
    env.addFilter('timestampUnitToNanosApi', timestampUnitToNanosApi);
    env.addFilter('timestampNanosToUnitApi', timestampNanosToUnitApi);

    env.addGlobal('buildValidWhenAccessPath',
        createValidWhenAccessPathBuilder(protocolFields));
}

export {
    validateRangeApi,
    paddingBitFillApi,
    timestampUnitToNanosApi,
    timestampNanosToUnitApi,
    createValidWhenAccessPathBuilder,
    resolveValidWhenPath,
    registerDomainApiBindingFilters
};
