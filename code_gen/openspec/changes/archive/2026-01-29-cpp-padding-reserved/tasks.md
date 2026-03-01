## 1. 规范与校验更新

- [x] 1.1 在 `src/domain_model_schema.js` 中将 Padding/Reserved 的 `fillValue` 约束为 1~2 位十六进制，并保持 byteLength/bitLength 二选一规则
- [x] 1.2 在 `src/config_parser.js` 中新增 `fillValue` 校验：仅允许 1~2 位十六进制，超出长度报错
- [x] 1.3 如有需要，更新相关错误提示与单元/配置测试以覆盖非法 `fillValue`

## 2. 运行时框架按位读写能力

- [x] 2.1 在 `src/generators/cpp/protocol_parser_framework/` 中新增或扩展按位读取 API（读取 bitLength 位并推进 bit_offset）
- [x] 2.2 扩展按位写入/填充 API，支持按位重复单字节 `fillValue` 模式
- [x] 2.3 补充运行时位操作的边界处理与错误返回（数据不足/缓冲溢出）

## 3. Raw 阶段生成（Padding/Reserved）

- [x] 3.1 在 `src/generators/cpp/raw/` 的 ViewModel Builder 中加入 Padding/Reserved 的位级读写元数据
- [x] 3.2 在 `src/generators/cpp/raw/*_filters.js` 中追加 Padding/Reserved 的 runtime 绑定（按位/按字节）
- [x] 3.3 新增 Raw 微模板（`padding_raw.*.njk`、`reserved_raw.*.njk`）并接入主模板 include
- [x] 3.4 确保 bitLength 使用新的按位 API，byteLength 使用字节 API

## 4. Domain 阶段生成（Padding/Reserved）

- [x] 4.1 在 `src/generators/cpp/domain/` 的 ViewModel Builder 中处理 Padding/Reserved（Domain 不暴露字段）
- [x] 4.2 在 `src/generators/cpp/domain/*_filters.js` 中追加填充绑定（byteLength 与 bitLength 分支）
- [x] 4.3 新增 Domain 微模板（`padding_domain.*.njk`、`reserved_domain.*.njk`）实现 from_raw 丢弃与 to_raw 填充

## 5. Facade 阶段生成（Padding/Reserved）

- [x] 5.1 在 `src/generators/cpp/facade/` 接入必要的 ViewModel/模板片段（确保管线不变）
- [x] 5.2 新增 Facade 微模板并通过 include 接入（如需）

## 6. 回归与示例更新

- [x] 6.1 重新生成 `tests/generated/padding_reserved/` 相关产物并对比变更
- [x] 6.2 更新或新增用例，覆盖 bitLength 按位填充与 fillValue 校验
