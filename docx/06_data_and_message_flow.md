# 6. 数据流与消息流

## 6.1 采样数据流（连续时间驱动）

主路径与 [`GNSSFlowgraph`](../src/core/receiver/gnss_flowgraph.h) 注释一致：

```text
SignalSource → SignalConditioner → [各 Channel: Acq 或 Trk 支路] → TelemetryDecoder（支路连接依 connect 实现）→ … → Observables → PVT
```

**说明**：

- 具体 `Channel::connect` 如何在捕获与跟踪之间切换、电文解码块如何挂接，见 [`channel.cc`](../src/algorithms/channel/adapters/channel.cc)（适配器内部用 GNU Radio `connect`/`disconnect` 或 hier block 组织）。
- **调理器**可为 `Pass_Through`（单块透传）或三段式 `SignalConditioner`（数据类型适配 → 输入滤波 → 重采样），见第 4 章工厂行为。
- **多源 / 多 RF**：`sig_source_` 与 `sig_conditioner_` 为向量；`connect_signal_sources_to_signal_conditioners` 与 `connect_signal_conditioners_to_channels` 按 RF 通道索引将分支连到对应通道左端口（详见 `gnss_flowgraph.cc` 内 connect 系列函数）。

## 6.2 控制消息流（离散事件）

GNU Radio 块通过 **`message_port`** 发布 `pmt::pmt_t`（例如捕获成功/失败、跟踪失锁）。这些消息经适配器投递到构造 `GNSSFlowgraph` 时传入的 **`Concurrent_Queue<pmt::pmt_t>`**。

`ControlThread` 中的 **`message_queue_listener`** 线程从队列取出消息，解析后调用 `GNSSFlowgraph::apply_action(who, what)`，从而在**不阻塞 GR 调度器**的前提下更新 `channels_state_`、维护 `available_signals_map_`、触发 `acquisition_manager` 等。

## 6.3 Mermaid：双平面关系

```mermaid
flowchart TB
  subgraph ctrl [ControlPlane]
    Main[main_cc]
    CT[ControlThread]
    GF[GNSSFlowgraph]
    Q[Concurrent_Queue_PMT]
    Listener[message_queue_listener]
    Main --> CT
    CT --> GF
    GF --> Q
    Listener --> Q
    Listener --> GF
  end
  subgraph gr [GNU_Radio_top_block]
    SRC[SignalSource]
    COND[SignalConditioner]
    CH[Channels]
    OBS[Observables]
    PVT[PVT]
    SRC --> COND
    COND --> CH
    CH --> OBS
    OBS --> PVT
  end
  GF --> gr
```

## 6.4 Mermaid：通道状态（简化）

与 `channels_state_` 编码一致（见第 4 章）：

```mermaid
stateDiagram-v2
  state if <<choice>>
  [*] --> Idle: init
  Idle --> Acquisition: acquisition_manager_start
  Acquisition --> Tracking: apply_action_what_1
  Tracking --> Acquisition: apply_action_what_2_and_slots_ok
  Acquisition --> Idle: apply_action_what_0_or_no_slot
  Tracking --> Idle: standby_TC_what_10
```

## 6.5 观测量与监控旁路

除主数据流外，`GNSSFlowgraph` 可连接 **Monitor** 相关块（如 `GnssSynchroMonitor`、采集/跟踪/导航数据监视器），将内部状态以 UDP/protobuf 等形式导出。详见 [`gnss_flowgraph.h`](../src/core/receiver/gnss_flowgraph.h) 中 `connect_monitors`、`connect_gnss_synchro_monitor` 等声明与 `gnss_flowgraph.cc` 实现。

## 6.6 数据类型与 VOLK

README 与工厂使用一致的 **逻辑类型名**（`gr_complex`、`ibyte` 等）映射到 C++ 类型与 VOLK 向量核。调理与算法块在 `item_size()` 与 `item_type` 配置上必须一致，否则运行时连接失败或工厂前置检查报错。
