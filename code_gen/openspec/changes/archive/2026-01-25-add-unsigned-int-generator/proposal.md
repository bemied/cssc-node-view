# Change: 实现 UnsignedInt 字段类型的 C++ 代码生成器

## Why

项目需要一个遵循 **M-V-VM 分层架构** 和 **Language-Phase Matrix** 组织方式的 C++ 代码生成器，用于处理 `UnsignedInt` 字段类型。当前 `nodegen/` 和 `templates/` 目录下的参考实现未遵循新架构规范，需要按照 `src/AGENTS.md` 的约束重新设计实现。

## What Changes

### Phase 1: Raw Layer (协议层)
- 新增 `raw_generator.js` - Raw 阶段入口
- 新增 `raw_viewmodel_builder.js` - 构建 Raw ViewModel（含输入校验）
- 新增 `raw_filters.js` - 类型映射 (byteLength → C++ 类型)
- 新增 `templates/unsigned_int_deserialize.cpp.njk` - 反序列化微模板
- 新增 `templates/unsigned_int_serialize.cpp.njk` - 序列化微模板

### Phase 2: Domain Layer (业务层)
- 新增 `domain_generator.js` - Domain 阶段入口
- 新增 `domain_viewmodel_builder.js` - 构建 Domain ViewModel
- 新增 `domain_filters.js` - 类型映射与 API 绑定
- 新增 `templates/unsigned_int_from_raw.cpp.njk` - Raw → Domain 转换
- 新增 `templates/unsigned_int_to_raw.cpp.njk` - Domain → Raw 转换

### Phase 3: Facade Layer (门面层)
- 新增 `facade_generator.js` - Facade 阶段入口
- 新增 `templates/parser_header.h.njk` - 门面接口模板

### 架构约束遵守
- **ViewModel 禁止 C++ 关键字**：所有类型映射在 Filter 中完成
- **ViewModel 必须含输入校验**：对 `byteLength` 等关键参数进行断言
- **Template 只做装配调用**：调用运行时框架 API，禁止实现通用算法
- **微模板拆分**：UnsignedInt 逻辑拆分为独立模板，通过 `{% include %}` 引用

## Impact

- **Affected specs**: unsigned-int-generator (新增能力)
- **Affected code**:
  - `src/generators/cpp/raw/` - 新增 JS 和模板文件
  - `src/generators/cpp/domain/` - 新增 JS 和模板文件
  - `src/generators/cpp/facade/` - 新增 JS 和模板文件
- **Dependencies**: 依赖 `protocol_parser_framework/protocol_common.h` 中的运行时 API
