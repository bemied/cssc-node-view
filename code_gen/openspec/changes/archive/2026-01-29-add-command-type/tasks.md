## 1. 需求对齐与参照基线

- [x] 1.1 复核 `nodegen/` 与 `templates/` 中与 Command 相关的实现细节，提炼分支/校验规则
- [x] 1.2 对照 `UnsignedInt` 的 raw/domain/facade 实现模式，确定需要新增的文件与入口改动
- [x] 1.3 对照 `src/GLOSSARY.md` 的 ValidWhen 语义，明确业务层校验与转换的跳过条件

## 2. Raw 阶段实现

- [x] 2.1 新增 `Command` Raw ViewModelBuilder（含输入校验、无 C++ 关键字）
- [x] 2.2 在 `raw_struct_builder.js` 与 `raw_viewmodel_builder.js` 注册 `Command`
- [x] 2.3 扩展 `raw_filters.js` 添加 `Command` 的 API 绑定/类型映射
- [x] 2.4 新增 Raw 微模板（字段定义、反序列化、序列化）并在主模板中 include

## 3. Domain 阶段实现

- [x] 3.1 新增 `Command` Domain ViewModelBuilder（对齐校验与字段结构）
- [x] 3.2 在 `domain_struct_builder.js` 与 `domain_viewmodel_builder.js` 注册 `Command`
- [x] 3.3 扩展 `domain_filters.js` 添加 `Command` 的映射与辅助函数
- [x] 3.4 新增 Domain 微模板（字段定义、from_raw、to_raw）并在主模板中 include
- [x] 3.5 实现 ValidWhen 业务层语义：条件不满足则标记无效并跳过范围/单位/缩放转换

## 4. Facade 阶段实现

- [x] 4.1 在 facade 生成入口中追加 `Command` 类型分发（若与 `UnsignedInt` 同路径）
- [x] 4.2 新增 Facade 微模板（如 size/编排片段）并在主模板中 include

## 5. 输出验证与一致性

- [x] 5.1 生成 Command 输出并对照 `tests/generated/command/commandtestprotocol_parser.h` 结构体布局
- [x] 5.2 确认 Command 相关输出包含中文注释，且不影响已有类型
