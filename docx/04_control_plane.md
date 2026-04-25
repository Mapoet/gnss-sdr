# 4. 控制平面

## 4.1 进程入口

[`src/main/main.cc`](../src/main/main.cc) 在完成日志目录、flags 解析后：

```cpp
auto control_thread = std::make_unique<ControlThread>();
return_code = control_thread->run();
```

即**业务主循环**完全在 `ControlThread::run()` 中，而不是在 `main` 里手写 while。

## 4.2 ControlThread：控制面主对象

头文件 [`control_thread.h`](../src/core/receiver/control_thread.h) 说明：`ControlThread` 表示应用主线程，负责：

1. 读取配置并校验；
2. 创建 `Concurrent_Queue<pmt::pmt_t>` 控制队列；
3. 构造 `GNSSFlowgraph`；
4. `run()` 中：`flowgraph_->connect()` → `flowgraph_->start()`；
5. 启动辅助线程：键盘监听（可选）、**`message_queue_listener`**（从队列取消息并驱动 `apply_action`）、**`telecommand_listener`**（TCP 指令接口）等；
6. 直至停止条件满足后析构与清理。

`init()` 中在配置合法时执行 `flowgraph_ = std::make_shared<GNSSFlowgraph>(configuration_, control_queue_)`，并将同一队列交给 `cmd_interface_`（远程指令）。

## 4.3 配置子系统

- 抽象接口 [`ConfigurationInterface`](../src/core/interfaces/configuration_interface.h)：键值查询（如 `property("SignalSource.filename", default)`）。
- 生产实现 [`FileConfiguration`](../src/core/receiver/file_configuration.h)：从 INI 风格文件加载。
- 测试实现 [`InMemoryConfiguration`](../src/core/receiver/in_memory_configuration.h)：无文件依赖。

**约定**：每个逻辑块的 **`Role.implementation`** 指定工厂中的 C++ 实现类名字符串；同一 Role 下其它键由该实现类自行读取。

## 4.4 GNSSBlockFactory

[`gnss_block_factory.h`](../src/core/receiver/gnss_block_factory.h) 声明：

- `GetSignalSource`、`GetSignalConditioner`、`GetChannels`、`GetObservables`、`GetPVT`、`GetBlock`；
- 私有 `GetChannel(configuration, signal_str, channel_id, queue)`：为每个**绝对通道号**组装 Acquisition + Tracking + Telemetry 三个子块并封装为 [`Channel`](../src/algorithms/channel/adapters/channel.h)。

**通道数量**：由静态表 `signal_mapping` 驱动，对每种信号后缀 `signal_str` 读取 `Channels_<signal_str>.count`，再累加。当前映射（与源码一致）包括：`1C`（GPS L1）、`2S`、`L5`、`1B`、`5X`、`E6`、`1G`、`2G`、`B1`、`B3`、`7X`、`J1`、`J5` 等（见 [`gnss_block_factory.cc`](../src/core/receiver/gnss_block_factory.cc) 约 247–261 行）。

**每通道配置 role 命名**：`GetChannel` 使用 `get_role_name` 生成 `Acquisition_<signal>_<channel>`、`Tracking_<signal>_<channel>`、`TelemetryDecoder_<signal>_<channel>` 等前缀，并从配置读取各自的 `.implementation` 与 `.item_type`。**捕获与跟踪的 `item_type` 必须一致**，否则工厂返回空指针并打印错误。

**Observables / PVT**：`GetObservables` / `GetPVT` 通过 `get_block_force_impl` **强制**配置中的实现字符串包含 `Hybrid_Observables` 与 `RTKLIB_PVT`（若用户写其它别名如 `GPS_L1_CA_Observables`，需满足 `find` 子串匹配逻辑，见源码）。

**SignalConditioner**：

- `Pass_Through`：整条调理链旁路为单块 `Pass_Through`；若仍配置了非 Pass 的子实现会打印 **WARNING** 并忽略子参数。
- `Array_Signal_Conditioner`：阵列天线调理路径。
- 默认 `Signal_Conditioner`：内部用 `GetBlock` 分别实例化 **DataTypeAdapter**、**InputFilter**、**Resampler** 三个子 role，再装入 [`SignalConditioner`](../src/algorithms/conditioner/adapters/signal_conditioner.h) 适配器。

## 4.5 GNSSFlowgraph：流图与调度

[`gnss_flowgraph.h`](../src/core/receiver/gnss_flowgraph.h) 注释中的数据序：

**Signal Source → Signal conditioner → Channels → Observables → PVT（及输出滤波/监控等）**

### 4.5.1 关键成员（设计要点）

- `gr::top_block_sptr top_block_`：GNU Radio 运行时容器。
- `sig_source_`、`sig_conditioner_`、`channels_`、`observables_`、`pvt_`：已构造块实例。
- `channels_state_`：**0 Idle，1 Assigned，2 Acquisition，3 Tracking**。
- `available_signals_map_` + `signal_list_mutex_`：待搜星信号池与选星互斥。
- `acq_channels_count_` / `max_acq_channels_`：并行捕获槽位限制，与 `apply_action`、`acquisition_manager` 协同。

### 4.5.2 `apply_action(who, what)`（节选语义）

实现见 [`gnss_flowgraph.cc`](../src/core/receiver/gnss_flowgraph.cc) 中 `GNSSFlowgraph::apply_action` 及文件头注释对 `who`/`what` 的编码说明。

- **`what == 0`**：捕获失败。通道状态置 Idle，`acq_channels_count_` 递减，调用 `acquisition_manager(who)`；若该通道未绑定固定 PRN（`ChannelN.satellite == 0`），将失败信号 `push_back_signal` 回池。
- **`what == 1`**：捕获成功。`remove_signal`，状态置 **Tracking(3)**，递减并行捕获计数，再 `acquisition_manager`。
- **`what == 2`**：跟踪丢失。若 `acq_channels_count_ < max_acq_channels_`，回到捕获并 `start_acquisition()`（FPGA 模式下可 detach 线程以免阻塞）；否则 Idle 并可能把信号退回池中。
- **`what == 10`**：遥控待机：凡处于捕获或跟踪的通道 `stop_channel`，信号回池，`acq_channels_count_ = 0`。

`who` 除通道索引外，还可表示控制线程派发、遥控系统等（见源码注释 200/300/400 段）。

### 4.5.3 `acquisition_manager(who)`

从 `who` 的下一通道起环形扫描 `channels_count_`，寻找可同时满足以下条件的通道：

- `acq_channels_count_ < max_acq_channels_`；
- `channels_state_[current_channel] <= 1`（Idle 或 Assigned）。

对 **未固定卫星**（`ChannelN.satellite == 0`）且 Idle 的通道，调用 `search_next_signal` 分配下一颗 `Gnss_Signal`，并根据主频/辅助及 `GNSS-SDR.assist_dual_frequency_acq` 决定是否立即启动捕获及是否注入多普勒辅助（`assist_acquisition_doppler` / `project_doppler`）。

## 4.6 线程安全队列与映射

- [`Concurrent_Queue<pmt::pmt_t>`](../src/core/receiver/concurrent_queue.h)：多生产者（GNU Radio 异步消息）与消费者（控制线程）之间的 **PMT 消息队列**。
- [`Concurrent_Map`](../src/core/receiver/concurrent_map.h)：模板化的线程安全 `std::map` 封装，用于键值型共享状态（如需要整图级别的 map 拷贝时使用 `get_map_copy`）。

## 4.7 控制面小结

控制平面不处理高吞吐 IQ 样本流；它负责**建图、启停、解释离散事件并改配通道**。连续采样流由 GNU Radio 调度器在 `top_block` 内驱动。
