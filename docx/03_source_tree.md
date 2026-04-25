# 3. 源码树总览

## 3.1 顶层目录（与库相关）

| 路径 | 职责 |
|------|------|
| [`CMakeLists.txt`](../CMakeLists.txt) / [`cmake/`](../cmake/) | 构建逻辑、Find 模块、工具链 |
| [`src/`](../src/) | 全部 C++ 源码与算法 |
| [`conf/`](../conf/) | INI 风格接收机配置样例 |
| [`tests/`](../tests/) | 单元测试与系统测试 CMake |
| [`utils/`](../utils/) | 前端标定、RINEX 工具等（部分子目录受测试/FPGA 选项控制） |
| [`docs/`](../docs/) | Doxygen、protobuf、manpage、CHANGELOG（勿与本文 `docx/` 混淆） |

## 3.2 `src/main`

| 文件 | 职责 |
|------|------|
| [`main.cc`](../src/main/main.cc) | 初始化日志与命令行参数，构造 `ControlThread`，调用 `run()`，计时与异常处理 |

## 3.3 `src/core`

| 子目录 | 职责 |
|--------|------|
| [`interfaces/`](../src/core/interfaces/) | 纯虚接口：块、通道、配置、信号源、捕获、跟踪、电文解码、观测量、PVT（见第 5 章） |
| [`receiver/`](../src/core/receiver/) | `ControlThread`、`GNSSFlowgraph`、`GNSSBlockFactory`、`FileConfiguration`、`Concurrent_*` |
| [`system_parameters/`](../src/core/system_parameters/) | 星座、信号、时间等系统级类型与常量 |
| [`libs/`](../src/core/libs/) | 采样计数、通道事件、SUPL 客户端、OSNMA、INIReader、protobuf 监控等 |
| [`monitor/`](../src/core/monitor/) | `Gnss_Synchro` 监控与 UDP 输出 |

## 3.4 `src/algorithms`（按处理阶段）

| 子目录 | 处理阶段 / 说明 |
|--------|------------------|
| [`signal_source`](../src/algorithms/signal_source/) | RF/文件/ZMQ 等采样输入 |
| [`data_type_adapter`](../src/algorithms/data_type_adapter/) | ibyte/ishort 等到 GR 复数类型 |
| [`input_filter`](../src/algorithms/input_filter/) | FIR、频搬移、陷波等 |
| [`conditioner`](../src/algorithms/conditioner/) | 组合调理器（含阵列分支） |
| [`resampler`](../src/algorithms/resampler/) | 重采样至通道所需速率 |
| [`channel`](../src/algorithms/channel/) | 通道适配器与 FSM、消息接收 |
| [`acquisition`](../src/algorithms/acquisition/) | 各体制 PCPS 等捕获 |
| [`tracking`](../src/algorithms/tracking/) | DLL/PLL、KF、TCP 外接等跟踪 |
| [`telemetry_decoder`](../src/algorithms/telemetry_decoder/) | 导航电文解码 |
| [`observables`](../src/algorithms/observables/) | 伪距/多普勒等观测量合并 |
| [`PVT`](../src/algorithms/PVT/) | RTKLIB 封装、定位滤波输出 |
| [`signal_generator`](../src/algorithms/signal_generator/) | 仿真信号生成 |
| [`libs`](../src/algorithms/libs/) | 公共数学与副本、VOLK 扩展、rtklib 子树、OpenCL/CUDA 片段 |

## 3.5 `tests` 与 `utils`

- **`tests/`**：[`tests/CMakeLists.txt`](../tests/CMakeLists.txt) 定义下载测试数据的辅助函数、GoogleTest 集成、`unit-tests`、`system-tests` 等子目标。
- **`utils/`**：[`utils/CMakeLists.txt`](../utils/CMakeLists.txt) 默认 `front-end-cal`；在 `ENABLE_UNIT_TESTING_EXTRA OR ENABLE_SYSTEM_TESTING_EXTRA OR ENABLE_FPGA` 时增加 `rinex-tools`、`rinex2assist`。
