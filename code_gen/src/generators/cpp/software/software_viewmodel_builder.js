/**
 * Software ViewModel Builder
 *
 * 职责：从 softwareConfig 构建整个 software 的 ViewModel
 * - 所有 connection 的所有消息统一收集
 * - dispatch 配置（取第一个 multiprotocal connection 的配置，或默认值）
 * - MessageID 类型信息
 * - 区分数字 MessageID 和字符串 Topic
 *
 * 约束（来自 AGENTS.md）：
 * - ViewModel 负责结构变换、上下文注入
 * - 禁止生成代码字符串
 * - 禁止包含目标语言关键字/语法片段
 */

/**
 * 将消息名称转换为文件前缀（与 raw_generator 一致）
 *
 * @param {string} name - 消息名称
 * @returns {string} 小写文件前缀
 */
function toFileStem(name) {
    return name.replace(/[-\s]/g, '_').toLowerCase();
}

/**
 * 判断 messageKey 是否为数字（支持十进制和十六进制）
 */
function isNumericKey(key) {
    return /^(0x[\da-fA-F]+|\d+)$/.test(key);
}

/**
 * 消息名称 → 短名称（用于回调方法名、DecodedMessage 成员名等）
 * 规则：全部小写，移除下划线/连字符/空格
 *
 * @param {string} name - 消息名称
 * @returns {string} 短名称
 */
function toShortName(name) {
    return name.replace(/[-_\s]/g, '').toLowerCase();
}

/**
 * 构建整个 software 的 ViewModel（所有 connection 的消息统一收集）
 *
 * @param {Object} softwareConfig - 完整的软件级配置
 * @returns {Object} software ViewModel
 */
function buildSoftwareViewModel(softwareConfig) {
    const numericMessages = [];  // 数字 MessageID 的消息
    const topicMessages = [];    // 字符串 Topic 的消息（DDS）
    let primaryDispatch = null;

    for (const connection of softwareConfig.connections || []) {
        const dispatch = connection.dispatch || {};
        const messagesMap = connection.messages || {};

        // 取第一个 multiprotocal connection 的 dispatch 配置作为主配置
        if (!primaryDispatch && dispatch.mode === 'multiprotocal') {
            primaryDispatch = {
                mode: dispatch.mode,
                field: dispatch.field || '',
                type: dispatch.type || '',
                byteOrder: dispatch.byteOrder || 'big',
                offset: dispatch.offset || 0,
                size: dispatch.size || 2
            };
        }

        for (const [key, msg] of Object.entries(messagesMap)) {
            const shortName = toShortName(msg.name);
            const msgData = {
                name: msg.name,
                messageKey: key,
                fileStem: toFileStem(msg.name),
                byteOrder: msg.defaultByteOrder || 'big',
                shortName: shortName,
                resultStructName: `${msg.name.replace(/[-\s]/g, '_')}_Result`,
                callbackName: `on_${shortName}`,
                callbackMember: `m_cb_${shortName}`,
                decodedMember: shortName,
                codecDeserializeFn: `deserialize_${msg.name.replace(/[-\s]/g, '_')}`,
                codecSerializeFn: `serialize_${msg.name.replace(/[-\s]/g, '_')}`
            };

            if (isNumericKey(key)) {
                numericMessages.push(msgData);
            } else {
                topicMessages.push(msgData);
            }
        }
    }

    // 如果没有 multiprotocal connection，使用默认配置
    if (!primaryDispatch) {
        primaryDispatch = {
            mode: 'multiprotocal',
            field: 'messageId',
            type: 'UnsignedInt',
            byteOrder: 'big',
            offset: 0,
            size: 2
        };
    }

    return {
        softwareName: softwareConfig.softwareName,
        dispatch: primaryDispatch,
        messages: numericMessages,      // 只有数字 ID 的消息用于枚举
        topicMessages: topicMessages,   // Topic 消息单独处理
        allMessages: [...numericMessages, ...topicMessages]  // 所有消息（用于 Registry）
    };
}

export { buildSoftwareViewModel, toFileStem, toShortName };
