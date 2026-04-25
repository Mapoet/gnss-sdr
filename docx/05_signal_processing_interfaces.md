# 5. 信号处理平面：接口与类设计

## 5.1 GNSSBlockInterface

[`gnss_block_interface.h`](../src/core/interfaces/gnss_block_interface.h) 定义所有可接入 `GNSSFlowgraph` 的块的统一契约：

| 方法 | 含义 |
|------|------|
| `role()` / `implementation()` | 配置中的逻辑名与实现类名字符串 |
| `item_size()` | 流端口样本字节数（用于类型一致性检查等） |
| `connect` / `disconnect` | 将内部 GNU Radio 块挂到 `gr::top_block` |
| `get_left_block` / `get_right_block` | 流图左右端口（默认可单流；多 RF 时重载带 `RF_channel` 版本） |
| `start()` | 可选：启动需主动拉流的源 |

**`gnss_shared_ptr` / `gnss_make_shared`**：根据是否定义 `GNURADIO_USES_STD_POINTERS` 在 `std::shared_ptr` 与 `boost::shared_ptr` 之间切换，以匹配不同 GNU Radio 版本的智能指针类型。

## 5.2 SignalSourceInterface

信号源继承关系：具体源适配器通常从 [`SignalSourceBase`](../src/algorithms/signal_source/adapters/signal_source_base.h) 派生，而基类实现 [`SignalSourceInterface`](../src/core/interfaces/signal_source_interface.h)（需对照该头文件中的纯虚方法，如多 RF 通道数查询等）。

工厂 `GetSignalSource` 返回 `std::unique_ptr<SignalSourceInterface>`，以便流图持有**唯一所有权**的源端对象。

## 5.3 ChannelInterface 与 Channel

[`ChannelInterface`](../src/core/interfaces/channel_interface.h) 继承 `GNSSBlockInterface`，并扩展：

- 跟踪支路与捕获支路各自的 `get_*_block_trk` / `get_*_block_acq`；
- `get_signal` / `set_signal`、`start_acquisition`、`assist_acquisition_doppler`、`stop_channel`。

[`Channel`](../src/algorithms/channel/adapters/channel.h) 组合：

- `std::shared_ptr<AcquisitionInterface> acq_`；
- `std::shared_ptr<TrackingInterface> trk_`；
- `std::shared_ptr<TelemetryDecoderInterface> nav_`；
- `std::shared_ptr<ChannelFsm> channel_fsm_`；
- 指向控制队列的 `Concurrent_Queue<pmt::pmt_t>*`。

**有限状态机** [`ChannelFsm`](../src/algorithms/channel/libs/channel_fsm.h) 对外暴露 `Event_*` 方法，内部在互斥保护下切换状态并启停捕获/跟踪、向队列投递控制消息。

## 5.4 AcquisitionInterface / TrackingInterface / TelemetryDecoderInterface

三者分别定义在：

- [`acquisition_interface.h`](../src/core/interfaces/acquisition_interface.h)
- [`tracking_interface.h`](../src/core/interfaces/tracking_interface.h)
- [`telemetry_decoder_interface.h`](../src/core/interfaces/telemetry_decoder_interface.h)

典型实现模式：

- **适配器类**（`src/algorithms/*/adapters/*.h`）继承对应 `*Interface`，内部 `gnss_shared_ptr<gr::block>` 持有实际 GNU Radio 块；
- **公共基类**（如 [`BasePcpsAcquisition`](../src/algorithms/acquisition/adapters/base_pcps_acquisition.h)、[`BaseDllPllTracking`](../src/algorithms/tracking/adapters/base_dll_pll_tracking.h)）减少重复代码；
- **FPGA / GPU 变体**通过 `BasePcpsAcquisitionFpga`、`GpsL1CaDllPllTrackingGPU` 等扩展，并由 CMake 宏与工厂字符串共同门控。

## 5.5 ObservablesInterface 与 PvtInterface

- [`HybridObservables`](../src/algorithms/observables/adapters/hybrid_observables.h) 实现 [`ObservablesInterface`](../src/core/interfaces/observables_interface.h)（grep 继承关系），合并各通道 `Gnss_Synchro` 输出。
- [`Rtklib_Pvt`](../src/algorithms/PVT/adapters/rtklib_pvt.h) 实现 [`PvtInterface`](../src/core/interfaces/pvt_interface.h)，对接 `src/algorithms/libs/rtklib` 中的定位解算能力。

`GNSSFlowgraph::get_pvt()` 通过 `dynamic_pointer_cast<PvtInterface>(pvt_)` 向遥控/辅助子系统暴露 PVT 能力。

## 5.6 设计模式归纳

| 模式 | 体现位置 |
|------|-----------|
| 抽象工厂 | `GNSSBlockFactory` + `GetBlock` / `get_*_block` |
| 策略 | 配置切换不同 `implementation` 的 Acq/Trk/Tlm |
| 组合 | `Channel` 持有三个子系统接口指针 |
| 状态机 | `ChannelFsm` |
| Facade | `GNSSFlowgraph` 对外隐藏 `top_block` 连接细节 |
