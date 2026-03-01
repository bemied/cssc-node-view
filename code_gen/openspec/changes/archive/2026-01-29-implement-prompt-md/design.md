## Context

当前新生成器采用 M-V-VM 与三阶段（Raw/Domain/Facade）结构，UnsignedInt 是既有黄金标准。Checksum 逻辑已存在于旧 `nodegen/` 与 `templates/`（含算法注册表与校验模板），但尚未迁移到新生成器。Raw 层仅返回 bool，Domain 层 `from_raw()` 仅接收 Raw 结构体，无法直接访问原始字节流。ValidWhen 语义要求字段始终物理解析，业务层在条件不满足时仅标记无效并跳过业务校验。

## Goals / Non-Goals

**Goals:**
- 在新生成器中补齐 Checksum 字段的 Raw/Domain/Facade 三阶段生成能力，并保持与 UnsignedInt 一致的模板组织与 ViewModel 纯净性。
- 复刻旧 `nodegen/` 与 `templates/` 的校验算法与参数行为，确保生成结果与既有基线一致。
- 支持 rangeStartRef/rangeEndRef 的偏移计算与校验范围处理。

**Non-Goals:**
- 不改变 Facade/Domain 接口签名（不引入原始 buffer 传递）。
- 不重写运行时框架算法实现（仅复用 `protocol_checksum.h`）。
- 不重构主模板循环或全局生成流程。

## Decisions

1. **算法与参数解析来源**
   - 以 `nodegen/checksum_registry.js` 为单一事实来源，生成器侧在 ViewModel 阶段构建 `cppClass`、`returnType`、`byteLength`、`constructorArgs`、`setterCalls` 等模板所需元数据。
   - `byteLength` 若未配置则由算法默认值推导；必填/可选参数按 registry 规则校验并生成 setter 调用。

2. **校验逻辑放置位置**
   - Checksum 需要访问原始字节流与偏移范围，Domain `from_raw()` 无法获得 buffer，因此校验与写入放在 Raw 层模板中完成。
   - Raw 层始终校验 checksum，**不受 validWhen 影响**；validWhen 仅影响 Domain 层有效性标记与范围/单位等业务逻辑。
   - Domain 层仅保留 checksum 字段值与 validWhen 标记（若配置），不再重新计算校验。

3. **偏移量标记策略**
   - 在 ViewModel 中预先计算哪些字段被 checksum 的 `rangeStartRef`/`rangeEndRef` 引用。
   - 仅对被引用字段的微模板追加可选偏移标记（`offset_of_<field>_start/end`），避免修改主模板循环。
   - `rangeStartRef` 为空时使用结构体起始偏移（`0`），`rangeEndRef` 为空时使用当前 checksum 字段起始偏移（`ctx.offset`）。

4. **模板与运行时 API 绑定**
   - 新增 `checksum_*` 微模板（Raw/Domain/Facade），逻辑移植自 `templates/primitives/checksum*.template`，但遵循新生成器的 bool 返回语义。
   - Raw 实现文件在使用 Checksum 时引入 `protocol_checksum.h`，读写使用 `protocol_common.h` 中的 `read_with_byte_order` / `write_with_byte_order`。
   - Facade size 计算将 Checksum 视为定长字段，大小为 `byteLength`。

5. **rangeStartRef / rangeEndRef 支持范围**
   - 仅支持顶层字段名（不支持点路径），与 `nodegen` 行为一致。
   - 在 `config_parser` 中显式校验并报错，避免生成非法 C++ 标识符或静默失败。

## Risks / Trade-offs

- **[Risk]** 偏移标记需要覆盖嵌套结构/数组/命令分支，易遗漏 → **Mitigation**: 将“是否需要 offset 标记”作为 ViewModel 统一标志，模板中仅按标志生成，复用现有递归结构。
- **[Risk]** registry 与运行时算法类不一致导致参数错误 → **Mitigation**: 按 `nodegen/` 对齐并增加针对 checksum 示例的生成快照校验。
- **[Trade-off]** 仅支持顶层字段名作为 rangeRef，限制了嵌套路径表达能力 → **Mitigation**: 未来如需支持点路径，新增统一的路径解析与命名规范化机制。

## Migration Plan

- 先引入 Checksum 的 ViewModel/Filters/微模板与 schema/parser 校验，再补齐偏移标记与模板逻辑。
- 用现有 checksum 示例（`tests/generated/checksum_*`）对比生成结果并修正差异。
- 若出现行为不一致，优先对齐旧 `nodegen` 行为，再评估是否升级为可配置策略。

## Open Questions

（已闭环）
