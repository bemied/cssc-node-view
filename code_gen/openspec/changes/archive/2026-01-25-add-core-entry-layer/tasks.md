## 1. Domain Model Schema (`src/domain_model_schema.js`)

- [ ] 1.1 定义根节点 Schema（name, description, version, defaultByteOrder, structAlignment, fields）
- [ ] 1.2 定义基础类型 Schema（SignedInt, UnsignedInt, Float）
- [ ] 1.3 定义特殊类型 Schema（MessageId, Bcd, Timestamp, String）
- [ ] 1.4 定义复合类型 Schema（Bitfield, Encode, Struct, Array, Command）
- [ ] 1.5 定义辅助类型 Schema（Padding, Reserved, Checksum）
- [ ] 1.6 定义通用属性 Schema（validWhen, valueRange, scale, unit, defaultValue）
- [ ] 1.7 添加中文注释说明各字段约束

## 2. Config Parser (`src/config_parser.js`)

- [ ] 2.1 实现 JSON 文件读取函数
- [ ] 2.2 集成 Ajv 进行 Schema 校验
- [ ] 2.3 实现默认值补全逻辑（利用 Ajv useDefaults）
- [ ] 2.4 实现解析入口函数，返回纯净的 Domain Model
- [ ] 2.5 添加详细的错误处理和中文错误信息
- [ ] 2.6 确保不包含任何目标语言特定逻辑（C++/Python）

## 3. Index Entry (`src/index.js`)

- [ ] 3.1 实现主函数，接收输入文件路径和输出目录
- [ ] 3.2 调用 config_parser 获取 Domain Model
- [ ] 3.3 实现生成器动态发现机制（遍历 generators 目录）
- [ ] 3.4 实现 Raw/Domain/Facade 三阶段调度逻辑
- [ ] 3.5 支持多语言调度（C++, Python 预留接口）
- [ ] 3.6 添加执行日志和错误处理

## 4. CLI Tool (`bin/cli.js`)

- [ ] 4.1 实现命令行参数解析（输入文件、输出目录）
- [ ] 4.2 调用 src/index.js 的主函数
- [ ] 4.3 实现 Success/Error 日志输出
- [ ] 4.4 添加 shebang 和使用说明

## 5. Validation & Testing

- [ ] 5.1 使用现有测试配置文件验证 Schema 校验
- [ ] 5.2 验证默认值补全是否正确
- [ ] 5.3 验证生成器调度流程
- [ ] 5.4 验证 CLI 端到端流程
