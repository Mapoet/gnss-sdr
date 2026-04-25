# GNSS-SDR 库技术参考（实现级）

本目录收录面向**二次开发与集成**的库级技术说明，侧重源码结构、接口层次、控制/数据双平面与工厂可实例化实现列表。与仓库根目录 [README.md](../README.md)（用户指南与构建说明）及 [docs/doxygen/](../docs/doxygen/)（API 注释）互补：本文以**模块边界与运行时行为**为主线。

## 文档版本信息

| 项 | 值 |
|----|-----|
| 对应源码提交 | `0f4dba13865bbed38a586678b1af75479f3c2411` |
| 描述符（示例） | `v0.0.21-2-g0f4dba138` |
| 许可证 | 正文引用仓库 SPDX；源码以 GPL-3.0-or-later 等为准 |

更新文档时请在上述表格中刷新 `git rev-parse HEAD` 与 `git describe` 输出。

## 章节索引

| 章节 | 文件 | 内容摘要 |
|------|------|----------|
| 1 | [01_introduction.md](01_introduction.md) | 范围、读者、与官方文档关系 |
| 2 | [02_build_cmake.md](02_build_cmake.md) | CMake 工程边界、可选特性与编译宏 |
| 3 | [03_source_tree.md](03_source_tree.md) | 源码树与静态库目标映射 |
| 4 | [04_control_plane.md](04_control_plane.md) | 控制面：main、ControlThread、配置、工厂、流图调度 |
| 5 | [05_signal_processing_interfaces.md](05_signal_processing_interfaces.md) | GNSSBlockInterface 族、通道三件套接口 |
| 6 | [06_data_and_message_flow.md](06_data_and_message_flow.md) | 采样流、PMT 控制流、Mermaid 图 |
| 7 | [07_algorithms_by_domain.md](07_algorithms_by_domain.md) | `src/algorithms` 各子域与 adapters/GR/libs |
| 8 | [08_core_support.md](08_core_support.md) | system_parameters、monitor、core_libs |
| 9 | [09_tests_and_conf.md](09_tests_and_conf.md) | tests、conf 与可运行示例 |
| 10 | [10_appendix_factory_implementations.md](10_appendix_factory_implementations.md) | `GNSSBlockFactory` 可识别 `implementation` 字符串表 |

## 生成 Microsoft Word（可选）

若已安装 [Pandoc](https://pandoc.org/)，可在仓库根目录执行：

```bash
./docx/build_docx.sh
```

将在 `docx/` 下生成 `GNSS-SDR-Library-Technical-Reference.docx`（由上述 Markdown 合并）。无 Pandoc 时可直接阅读本目录下 `.md` 文件。
