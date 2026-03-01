## 1. 规格与约束确认

- [x] 1.1 对齐 `docs/logic/Checksum.md` 与 `docs/json spec.md` 中 Checksum 属性语义，确认必填项与默认值
- [x] 1.2 明确 Checksum 与 ValidWhen 的职责边界（Raw 始终校验，Domain 仅标记有效性）并记录到实现注释
- [x] 1.3 校对 `nodegen/checksum_registry.js` 的算法/参数需求，形成生成器侧映射清单

## 2. 配置解析与 Schema 校验

- [x] 2.1 在 `src/domain_model_schema.js` 增加 Checksum 类型字段定义与必填属性约束
- [x] 2.2 在 `src/config_parser.js` 增加 Checksum 属性解析与默认值处理（algorithm/byteLength/range refs/parameters）
- [x] 2.3 在 `src/config_parser.js` 校验 rangeStartRef/rangeEndRef 仅支持顶层字段名
- [x] 2.4 在 `src/config_parser.js` 校验 range 引用字段存在且位于同一结构体层级

## 3. C++ Raw 生成器

- [x] 3.1 新增 `raw_checksum_builder.js`，构建 Raw ViewModel（保持纯净性）
- [x] 3.2 在 `raw_viewmodel_builder.js`/`raw_struct_builder.js` 中接入 Checksum 构建路径
- [x] 3.3 在 `raw_filters.js` 增加 Checksum 的 API/模板映射与类型推导（按 registry）
- [x] 3.4 新增 Raw 微模板：`checksum_field.h.njk`、`checksum_deserialize.cpp.njk`、`checksum_serialize.cpp.njk`
- [x] 3.5 在 Raw 解析/序列化模板中接入 offset 标记生成（仅引用字段）
- [x] 3.6 在 Raw 实现模板中补齐 `protocol_checksum.h` 引用条件

## 4. C++ Domain 生成器

- [x] 4.1 新增 `domain_checksum_builder.js`，构建 Domain ViewModel（validWhen 标志与元数据）
- [x] 4.2 在 `domain_viewmodel_builder.js`/`domain_struct_builder.js` 中接入 Checksum 构建路径
- [x] 4.3 在 `domain_filters.js` 增加 Checksum 的类型映射与模板映射
- [x] 4.4 新增 Domain 微模板：`checksum_field.h.njk`、`checksum_from_raw.cpp.njk`、`checksum_to_raw.cpp.njk`

## 5. C++ Facade 生成器

- [x] 5.1 新增 Facade 微模板 `checksum_size.cpp.njk`
- [x] 5.2 在 Facade 模板/过滤器中接入 Checksum 大小计算

## 6. 测试与基线校验

- [ ] 6.1 使用 `tests/configs/test_checksum_*` 生成输出并比对 `tests/generated/checksum_*` 基线（暂缓）
- [ ] 6.2 覆盖 array/command/struct 嵌套引用范围的偏移捕获场景（暂缓）
- [ ] 6.3 增加/更新失败用例：非顶层 rangeRef 与缺失 algorithm 的配置应报错（暂缓）
