## 1. Phase 1: Raw Layer (协议层)

- [x] 1.1 创建 `src/generators/cpp/raw/raw_generator.js`
  - 实现阶段入口，接收 Domain Model，调用 ViewModel 构建器和模板渲染器
  - 输出 `{Protocol}_raw.h` 和 `{Protocol}_raw.cpp`

- [x] 1.2 创建 `src/generators/cpp/raw/raw_viewmodel_builder.js`
  - 实现 ViewModel 构建逻辑
  - 添加输入校验断言（byteLength 必须为 1/2/4/8）
  - 生成模板所需的纯 JSON 数据结构
  - 禁止包含任何 C++ 关键字

- [x] 1.3 创建 `src/generators/cpp/raw/raw_filters.js`
  - 实现 `byteLengthToCppType` 过滤器：1→uint8_t, 2→uint16_t, 4→uint32_t, 8→uint64_t
  - 实现 `deserializeApi` 过滤器：返回 `deserialize_unsigned_int_generic`
  - 实现 `serializeApi` 过滤器：返回 `serialize_unsigned_int_generic`

- [x] 1.4 创建 `src/generators/cpp/raw/templates/fields/unsigned_int_deserialize.cpp.njk`
  - 生成反序列化调用代码
  - 调用运行时框架 `deserialize_unsigned_int_generic<T>`
  - 不包含范围校验逻辑

- [x] 1.5 创建 `src/generators/cpp/raw/templates/fields/unsigned_int_serialize.cpp.njk`
  - 生成序列化调用代码
  - 调用运行时框架 `serialize_unsigned_int_generic<T>`

## 2. Phase 2: Domain Layer (业务层)

- [x] 2.1 创建 `src/generators/cpp/domain/domain_generator.js`
  - 实现阶段入口，接收 Domain Model
  - 输出 `{Protocol}_struct.h` 和 `{Protocol}_struct.cpp`

- [x] 2.2 创建 `src/generators/cpp/domain/domain_viewmodel_builder.js`
  - 构建 Domain ViewModel
  - 处理 validWhen 条件，生成 `hasValidWhen` 标记
  - 处理 valueRange，生成 `hasValueRange`、`ranges` 数据
  - 处理 defaultValue
  - 添加输入校验断言

- [x] 2.3 创建 `src/generators/cpp/domain/domain_filters.js`
  - 实现类型映射过滤器
  - 实现 `validateRangeApi` 过滤器：单范围用 `validate_range_single`，多范围用 `validate_multi_range`

- [x] 2.4 创建 `src/generators/cpp/domain/templates/fields/unsigned_int_from_raw.cpp.njk`
  - 生成 Raw → Domain 转换代码
  - 应用 validWhen 条件检查
  - 在有效时执行范围校验

- [x] 2.5 创建 `src/generators/cpp/domain/templates/fields/unsigned_int_to_raw.cpp.njk`
  - 生成 Domain → Raw 转换代码
  - 处理 validWhen 无效时填充默认值/零值

## 3. Phase 3: Facade Layer (门面层)

- [x] 3.1 创建 `src/generators/cpp/facade/facade_generator.js`
  - 实现阶段入口
  - 输出 `{Protocol}_parser.h` 和 `{Protocol}_parser.cpp`

- [x] 3.2 创建 `src/generators/cpp/facade/templates/parser_header.h.njk`
  - 生成门面接口声明
  - 包含 `deserialize_{Protocol}` 和 `serialize_{Protocol}` 函数

- [x] 3.3 创建 `src/generators/cpp/facade/templates/parser_impl.cpp.njk`
  - 生成门面接口实现
  - 串联 Raw 解析 → Domain 转换 流程

## 4. 集成与验证

- [x] 4.1 更新 `src/generators/cpp/raw/_INDEX.md` 文件清单
  - 添加新增文件的说明

- [x] 4.2 更新 `src/generators/cpp/domain/_INDEX.md` 文件清单
  - 添加新增文件的说明

- [x] 4.3 更新 `src/generators/cpp/facade/_INDEX.md` 文件清单
  - 添加新增文件的说明

- [ ] 4.4 编写测试用例
  - 验证 UnsignedInt 字段的反序列化
  - 验证 UnsignedInt 字段的序列化
  - 验证 validWhen 条件处理
  - 验证 valueRange 范围校验
  - 验证 defaultValue 默认值处理
