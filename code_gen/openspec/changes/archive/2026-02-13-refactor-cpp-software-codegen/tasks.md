## 1. ViewModel 与 Filter 扩展

- [x] 1.1 修改 `software_viewmodel_builder.js`：为每个消息计算派生字段（`callbackName`、`decodedMember`、`codecDeserializeFn`、`codecSerializeFn`、`resultStructName`、`fileStem`、`shortName`）
- [x] 1.2 修改 `software_filters.js`：新增模板所需 filter（`toCallbackName`、`toDecodedMember`、`toShortName`），保留已有 filter（`messageIdCType`、`byteOrderToEnum`）

## 2. 模板替换

- [x] 2.1 重写 `templates/message_ids.h.njk`：改为 `namespace protocol_parser` 内的 `enum class MessageID : <uint_type>`，使用 `to_id()` 辅助函数和 `MessageIDType` 别名
- [x] 2.2 新增 `templates/export.h.njk`：跨平台 `PROTOCOL_CONVERT_API` 导出宏（Windows dllexport/dllimport + GCC/Clang visibility）
- [x] 2.3 新增 `templates/message_service.h.njk`：`EncodeResult`、`DecodedMessage`、`DispatchResult` 辅助类型 + `MessageService` 类声明（encode 重载、dispatch、per-type 回调注册、on_unknown、on_decode_error）+ `PROTOCOL_CONVERT_API` 导出宏
- [x] 2.4 新增 `templates/message_service.cpp.njk`：匿名命名空间 `dispatch_one` 模板 + 构造/析构 + `extract_msg_id` + encode 实现 + dispatch switch-case + 回调注册实现
- [x] 2.5 新增 `templates/cmake_lists.txt.njk`：shared library 目标 + example 可执行文件 + C++11 标准 + 符号可见性配置
- [x] 2.6 新增 `templates/main.cpp.njk`：用户使用示例（Push/Pull/混合模式 + encode 闭环验证 + 未知消息处理）
- [x] 2.7 删除 `templates/message_registry.h.njk` 和 `templates/message_dispatcher.h.njk`

## 3. Generator 主逻辑更新

- [x] 3.1 修改 `software_generator.js`：替换模板列表为新的 6 个模板（MessageIDs.h、export.h、MessageService.h、MessageService.cpp、CMakeLists.txt、main.cpp）
- [x] 3.2 修改 `software_generator.js`：移除 `RUNTIME_FILES` 常量、`copyRuntimeFiles()` 函数及其调用

## 4. 验证

- [x] 4.1 使用现有测试配置运行代码生成，确认输出目录结构正确（6 个文件 + protocol/ 子目录）
- [x] 4.2 对比生成的 MessageService.h/cpp 与 `MessageTestUdp` 示例代码，确认语义一致
- [x] 4.3 验证生成的 CMakeLists.txt 能正确编译动态库和示例程序
