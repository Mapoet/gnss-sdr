# 1. 引言

## 1.1 文档范围

本文档描述 GNSS-SDR 开源软件接收机的**库级**实现结构，主要包括：

- 顶层与 `src/` 下的 **CMake 模块边界**及与可选硬件、加速后端相关的条件编译；
- **控制平面**：进程入口、配置解析、块工厂、流图连接与运行时通道/卫星调度；
- **信号处理平面**：GNU Radio `gr::top_block` 上的数据流，以及 `GNSSBlockInterface` 与各算法域适配器的关系；
- **接口与数据流**：`Concurrent_Queue<pmt::pmt_t>`、通道状态、`apply_action` 语义；
- **`src/algorithms` 各子目录**的职责划分（adapters / gnuradio_blocks / libs）；
- **附录**：[`gnss_block_factory.cc`](../src/core/receiver/gnss_block_factory.cc) 中按字符串分派的 `implementation` 名称表。

本文**不**替代逐函数的 Doxygen 注释，也不逐行展开每个跟踪环内部公式；对具体算法以**代表性类名 + 配置 role** 为索引，并指向源文件路径。

## 1.2 目标读者

- 需要在 GNSS-SDR 上**新增信号体制、替换算法块或插入监控**的 C++/GNU Radio 开发者；
- 需要将接收机作为**库或子进程**集成到仿真/记录回放系统中的集成工程师；
- 负责**构建裁剪**（关闭部分前端或测试）的发行或嵌入式维护人员。

## 1.3 与官方文档的关系

| 资源 | 侧重点 |
|------|--------|
| [README.md](../README.md) | 依赖安装、运行方式、配置示例、信号列表 |
| [docs/doxygen/](../docs/doxygen/) 与在线 Doxygen | 类/成员 API 级注释 |
| [https://gnss-sdr.org/docs/](https://gnss-sdr.org/docs/) | 各 SP Block 用户参数说明 |
| **本文 `docx/`** | 源码目录与 CMake 目标、控制/数据流、工厂与通道编号约定 |

## 1.4 诚实边界

- 实现随版本演进，**以你检出时的 Git 提交为准**（见本目录 [README.md](README.md) 顶部版本表）。
- 工厂表仅覆盖 `gnss_block_factory.cc` 中显式字符串；部分块可能通过其他入口或测试专用路径实例化，以 CMake 与 grep 为准补充。
