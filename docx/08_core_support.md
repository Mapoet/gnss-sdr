# 8. 核心支撑（`src/core` 中非 receiver 部分）

## 8.1 `system_parameters`

[`src/core/system_parameters/`](../src/core/system_parameters/) 由 CMake 构建为 **`core_system_parameters`** 库，向全工程提供：

- 卫星与信号标识（如 `Gnss_Satellite`、`Gnss_Signal`）；
- 各体制频率、码长、枚举等与**配置无关**的常量与工具函数。

流图中的 `search_next_signal`、`mapStringValues_` 等依赖此处的信号抽象。

## 8.2 `core/libs`

[`src/core/libs/CMakeLists.txt`](../src/core/libs/CMakeLists.txt) 汇总 **`core_libs`**，典型组件包括：

| 组件（示例） | 作用 |
|--------------|------|
| `gnss_sdr_sample_counter` | 样本计数与时间戳对齐 |
| `channel_status_msg_receiver` | 汇总通道状态供控制面或监控 |
| `galileo_tow_map` / `galileo_e6_has_msg_receiver` | Galileo 时间-of-week 与 HAS 消息路径 |
| `osnma_*` | OSNMA 相关接收与导航数据管理 |
| `gnss_sdr_supl_client` / `supl/` | 辅助数据与 SUPL 会话 |
| `INIReader` / `ini` | INI 解析底层（`FileConfiguration` 可能复用） |
| Protobuf | `docs/protobuf/nav_message.proto` 生成 C++ 用于导航电文监控等 |

这些模块被 `core_receiver`、`core_monitor` 或算法适配器通过 CMake `target_link_libraries` 引用。

## 8.3 `core/monitor`

[`src/core/monitor/`](../src/core/monitor/) 构建 **`core_monitor`**：

- 使用 `docs/protobuf/gnss_synchro.proto` 生成序列化代码；
- 提供 `Gnss_SynchroMonitor`、`Gnss_SynchroUdpSink` 等，将同步/跟踪参数流导出到外部工具。

`GNSSFlowgraph` 在 `enable_monitor_` 等标志为真时调用 `connect_gnss_synchro_monitor` 等完成接线。

## 8.4 与 `algorithms/libs` 的边界

| 库 | 更偏 |
|----|------|
| `core_libs` | 接收机控制、时间、辅助、安全（OSNMA）、监控 IPC |
| `algorithms_libs` | 信号数学副本、VOLK 扩展、RTKLIB、传感器数据重采样等**算法侧**共享 |

新增功能时优先判断依赖的是 **GR 流图旁路** 还是 **算法内核**，以决定 CMake 目标归属。
