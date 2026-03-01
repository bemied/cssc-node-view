/**
 * Raw Serialization API
 *
 * 职责：序列化/反序列化运行时框架 API 绑定
 *
 * 约束（来自 AGENTS.md）：
 * - 负责 API 绑定（抽象操作 → 运行时框架 API）
 * - 禁止生成控制流代码
 */

/**
 * 获取反序列化 API 名称
 *
 * @param {string} fieldType - 字段类型 (UnsignedInt, SignedInt, etc.)
 * @returns {string} 运行时框架 API 名称
 */
function deserializeApi(fieldType) {
    const apiMap = {
        'UnsignedInt': 'deserialize_unsigned_int_generic',
        'Bitfield': 'deserialize_unsigned_int_generic',
        'SignedInt': 'deserialize_signed_int_generic',
        'Float': 'deserialize_float_generic',
        'String': 'deserialize_string_generic',
        'Bcd': 'deserialize_bcd_generic',
        'Timestamp': 'deserialize_unsigned_int_generic',
        'MessageId': 'deserialize_unsigned_int_generic',
        'Command': 'deserialize_unsigned_int_generic'
    };

    return apiMap[fieldType] || 'deserialize_unsigned_int_generic';
}

/**
 * 获取序列化 API 名称
 *
 * @param {string} fieldType - 字段类型
 * @returns {string} 运行时框架 API 名称
 */
function serializeApi(fieldType) {
    const apiMap = {
        'UnsignedInt': 'serialize_unsigned_int_generic',
        'Bitfield': 'serialize_unsigned_int_generic',
        'SignedInt': 'serialize_signed_int_generic',
        'Float': 'serialize_float_generic',
        'String': 'serialize_string_generic',
        'Bcd': 'serialize_bcd_generic',
        'Timestamp': 'serialize_unsigned_int_generic',
        'MessageId': 'serialize_unsigned_int_generic',
        'Command': 'serialize_unsigned_int_generic'
    };

    return apiMap[fieldType] || 'serialize_unsigned_int_generic';
}

/**
 * Padding/Reserved 反序列化 API 绑定（按位/按字节）
 *
 * @param {boolean} hasBitLength - 是否使用 bitLength
 * @returns {string} 运行时框架 API 名称
 */
function paddingDeserializeApi(hasBitLength) {
    return hasBitLength ? 'deserialize_bits_generic' : 'deserialize_bytes_generic';
}

/**
 * Padding/Reserved 序列化 API 绑定（按位/按字节）
 *
 * @param {boolean} hasBitLength - 是否使用 bitLength
 * @returns {string} 运行时框架 API 名称
 */
function paddingSerializeApi(hasBitLength) {
    return hasBitLength ? 'serialize_bits_generic' : 'serialize_bytes_generic';
}

/**
 * Encode 反序列化 API 绑定（根据 baseType 选择）
 *
 * @param {string} baseType - 基础类型 ('SignedInt' 或 'UnsignedInt')
 * @returns {string} 运行时框架 API 名称
 */
function encodeDeserializeApi(baseType) {
    return baseType === 'SignedInt' ? 'deserialize_signed_int_generic' : 'deserialize_unsigned_int_generic';
}

/**
 * Encode 序列化 API 绑定（根据 baseType 选择）
 *
 * @param {string} baseType - 基础类型 ('SignedInt' 或 'UnsignedInt')
 * @returns {string} 运行时框架 API 名称
 */
function encodeSerializeApi(baseType) {
    return baseType === 'SignedInt' ? 'serialize_signed_int_generic' : 'serialize_unsigned_int_generic';
}

/**
 * 注册 Raw Serialization API Filters 到 Nunjucks 环境
 *
 * @param {Object} env - Nunjucks 环境
 */
function registerRawSerializationApiFilters(env) {
    env.addFilter('deserializeApi', deserializeApi);
    env.addFilter('serializeApi', serializeApi);
    env.addFilter('paddingDeserializeApi', paddingDeserializeApi);
    env.addFilter('paddingSerializeApi', paddingSerializeApi);
    env.addFilter('encodeDeserializeApi', encodeDeserializeApi);
    env.addFilter('encodeSerializeApi', encodeSerializeApi);
}

export {
    deserializeApi,
    serializeApi,
    paddingDeserializeApi,
    paddingSerializeApi,
    encodeDeserializeApi,
    encodeSerializeApi,
    registerRawSerializationApiFilters
};
