# 7. 按算法子库剖析（`src/algorithms`）

各子目录普遍采用三层结构：

| 子目录 | 职责 |
|--------|------|
| `adapters/` | 实现 `*Interface`，封装 `gr::block` / hier，处理 `connect` 与消息到控制队列的桥接 |
| `gnuradio_blocks/` | 具体 `work()` 与信号处理算法 |
| `libs/`（可选） | 该域专用数学、辅助类 |

以下按 CMake [`src/algorithms/CMakeLists.txt`](../src/algorithms/CMakeLists.txt) 中的 `add_subdirectory` 顺序概述。

## 7.1 `acquisition`

- **接口**：[`AcquisitionInterface`](../src/core/interfaces/acquisition_interface.h)；公共基类 [`BasePcpsAcquisition`](../src/algorithms/acquisition/adapters/base_pcps_acquisition.h)、[`BasePcpsAcquisitionFpga`](../src/algorithms/acquisition/adapters/base_pcps_acquisition_fpga.h) 等。
- **典型 GNU Radio 块**：各体制 PCPS 相关 `*_pcps_acquisition*.h`（位于 `gnuradio_blocks/`）。
- **配置 role**：`Acquisition_<signal>_<channel>.implementation`（见工厂 `GetChannel`）。

## 7.2 `tracking`

- **接口**：[`TrackingInterface`](../src/core/interfaces/tracking_interface.h)；基类 [`BaseDllPllTracking`](../src/algorithms/tracking/adapters/base_dll_pll_tracking.h)、FPGA 变体 [`BaseDllPllTrackingFpga`](../src/algorithms/tracking/adapters/base_dll_pll_tracking_fpga.h)。
- **扩展**：高斯跟踪、KF、TCP 外接、GPU 等专用适配器（见各 `adapters/*.h`）。
- **配置 role**：`Tracking_<signal>_<channel>.implementation`。

## 7.3 `telemetry_decoder`

- **接口**：[`TelemetryDecoderInterface`](../src/core/interfaces/telemetry_decoder_interface.h)。
- **实现**：GPS/Galileo/GLONASS/BeiDou/QZSS/SBAS 等 `*_telemetry_decoder` 适配器与对应 GR 块；部分 Galileo 相关依赖 `libswiftcnav` 子 CMake（见该目录 `libs`）。

## 7.4 `channel`

- **核心类**：[`Channel`](../src/algorithms/channel/adapters/channel.h)、[`ChannelFsm`](../src/algorithms/channel/libs/channel_fsm.h)、[`channel_msg_receiver_cc`](../src/algorithms/channel/libs/) 等。
- **职责**：把 Acq/Trk/Tlm 连成可调度单元，并向控制队列上报事件。

## 7.5 `signal_source`

- **基类**：[`SignalSourceBase`](../src/algorithms/signal_source/adapters/signal_source_base.h)、[`GenSignalSource`](../src/algorithms/signal_source/adapters/gen_signal_source.h)。
- **范围**：文件源（多格式比特打包）、UHD、ZMQ、Pluto、Lime、OsmoSDR、FPGA DMA 等；每种对应工厂中一个 `implementation` 字符串（见附录）。

## 7.6 `signal_conditioner` 与拆分模块

逻辑上调理 = **数据类型适配** + **输入滤波** + **重采样**，对应三个独立子工程：

| 子目录 | 典型实现类（工厂字符串节选） |
|--------|------------------------------|
| [`data_type_adapter`](../src/algorithms/data_type_adapter/) | `Ibyte_To_Complex`、`Byte_To_Short`、`Cshort_To_Gr_Complex` 等 |
| [`input_filter`](../src/algorithms/input_filter/) | `Fir_Filter`、`Freq_Xlating_Fir_Filter`、`Notch_Filter`、`Pulse_Blanking_Filter` 等 |
| [`resampler`](../src/algorithms/resampler/) | `Direct_Resampler`、`Fractional_Resampler`、`Mmse_Resampler` |
| [`conditioner`](../src/algorithms/conditioner/) | `SignalConditioner`、`ArraySignalConditioner` 组合上述子块 |

## 7.7 `observables`

- [`HybridObservables`](../src/algorithms/observables/adapters/hybrid_observables.h)：合并多通道同步头，向 PVT 提供统一观测量流；工厂中 `GPS_L1_CA_Observables` 等别名仍构造该类。

## 7.8 `PVT`

- [`Rtklib_Pvt`](../src/algorithms/PVT/adapters/rtklib_pvt.h)：封装 RTKLIB 解算；输出 RINEX、RTCM、KML 等由配置驱动（详见该适配器与 README）。

## 7.9 `signal_generator`

- 用于生成仿真 IQ 或中间结果，供测试与算法验证；工厂中可作为信号链一部分由配置引用（具体 `implementation` 见 `get_block` 分支）。

## 7.10 `libs`（算法公共库）

- **静态库源码**：信号副本、共轭、类型辅助、目录创建、传感器数据聚合等（`GNSS_SPLIBS_*` 列表见 [`src/algorithms/libs/CMakeLists.txt`](../src/algorithms/libs/CMakeLists.txt)）。
- **`volk_gnsssdr_module/`**：VOLK 扩展核，用于 SIMD 优化相关运算。
- **`rtklib/`**：RTKLIB 裁剪集成，供 PVT 使用。
- **条件编译**：`ENABLE_OPENCL` 时加入 OpenCL FFT 相关源；CUDA 目标由上层 CUDA 选项链接。

## 7.11 扩展新算法块的建议路径

1. 在对应子域增加 `gnuradio_blocks` 与 `adapters` 类（实现相应 `*Interface`）。
2. 在 [`gnss_block_factory.cc`](../src/core/receiver/gnss_block_factory.cc) 的 `get_acq_block` / `get_trk_block` / `get_tlm_block` 或 `get_block` 中增加 `implementation` 分支。
3. 在子 CMake 中注册源文件并链接到既有 `*_adapters` 目标。
4. 在 `conf/` 增加示例片段并在本文附录表中追加一行说明。
