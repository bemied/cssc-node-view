## 1. 清理旧实现

- [x] 1.1 删除 `src/generators/cpp/software/` 下的全部现有文件（software_generator.js、*_viewmodel_builder.js、*_filters.js、templates/*.njk）

## 2. ViewModel 与 Filters

- [x] 2.1 创建 `software_viewmodel_builder.js`：从 softwareConfig 构建 per-connection ViewModel（消息列表、MessageID 映射、dispatch 配置、codec 函数名、struct 类型名等）
- [x] 2.2 创建 `software_filters.js`：注册 Nunjucks 过滤器（MessageID 类型映射、命名转换等）

## 3. 模板文件

- [x] 3.1 创建 `templates/message_ids.h.njk`：生成 BaseMessageID 枚举、MessageID 类型别名、toMessageID 辅助函数
- [x] 3.2 创建 `templates/message_registry.h.njk`：生成 MessageRegistry 类，包含 per-message 注册函数（regMsgParseFunc 调用 + codec API 适配 lambda）
- [x] 3.3 创建 `templates/message_dispatcher.h.njk`：生成 MessageDispatcher 类，包含 registerAllMessageTypes()、injectSendData() switch 分支、extractMessageID() 函数

## 4. Generator 主逻辑

- [x] 4.1 创建 `software_generator.js`：导出 `generateAndWriteSoftwareCode(softwareConfig, { outputDir })`，返回 `{ files: [...] }`
- [x] 4.2 实现协议文件收集逻辑：遍历 connection 目录，将 Step 1 生成的协议文件移动到 `protocol/` 子目录
- [x] 4.3 实现模板渲染逻辑：为每个 connection 构建 ViewModel、渲染三个模板、写入输出文件
- [x] 4.4 实现运行时框架文件复制逻辑：从源目录复制 NetworkMessageHandle.h/.cpp、MessageQueue.h、MessageProcessor.h 等文件到 connection 输出目录

## 5. 验证

- [x] 5.1 使用 `tests/software_test/test_software_v2.json` 运行生成，验证输出目录结构与 `MessageTestUdp/` 一致
- [x] 5.2 验证生成的 MessageIDs.h 中枚举值与 JSON 配置中的 message key 一致
- [x] 5.3 验证生成的 MessageRegistry.h 中注册函数数量与 connection 的 messages 数量一致
- [x] 5.4 验证生成的 MessageDispatcher.h 中 switch 分支与 messages 数量一致
