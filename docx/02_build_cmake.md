# 2. 构建与模块边界（CMake）

## 2.1 顶层工程

- 根 [`CMakeLists.txt`](../CMakeLists.txt) 定义 `project(gnss-sdr CXX C)`，禁止源码树内构建（`CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR` 即失败）。
- 默认 `CMAKE_BUILD_TYPE=Release`。
- 子目录：`add_subdirectory(src)`；在启用测试时 `add_subdirectory(tests)`；`add_subdirectory(utils)`。

## 2.2 可选特性（节选）

以下选项通过 `-DENABLE_XXX=ON/OFF` 控制，并常伴随 **编译宏** 注入 `core_receiver` 等目标（详见 [`src/core/receiver/CMakeLists.txt`](../src/core/receiver/CMakeLists.txt)）。

| CMake 选项 | 典型作用 |
|-------------|----------|
| `ENABLE_UHD` | USRP（UHD）信号源分支，`UHD_DRIVER` |
| `ENABLE_OSMOSDR` | OsmoSDR 等，`OSMOSDR_DRIVER` |
| `ENABLE_LIMESDR` | LimeSDR，`LIMESDR_DRIVER` |
| `ENABLE_FMCOMMS2` / `ENABLE_PLUTOSDR` / `ENABLE_AD936X_SDR` / … | 各类 IIO/射频板卡 |
| `ENABLE_ZMQ` | ZeroMQ 相关源，`ZEROMQ_DRIVER` |
| `ENABLE_RAW_UDP` | 自定义 UDP 源，`RAW_UDP` |
| `ENABLE_FPGA` | FPGA 卸载路径，`ENABLE_FPGA=1`，并链接 `Boost::thread` 等 |
| `ENABLE_OPENCL` / `ENABLE_CUDA` | OpenCL/CUDA 实验块，`OPENCL_BLOCKS` / `CUDA_GPU_ACCEL` |
| `ENABLE_ION` | ION 元数据源，`ENABLE_ION_SOURCE` |
| `ENABLE_UNIT_TESTING` / `ENABLE_SYSTEM_TESTING` / `ENABLE_UNIT_TESTING_EXTRA` | 测试与外部数据下载 |
| `ENABLE_GLOG_AND_GFLAGS` | 使用 glog/gflags 替代 Abseil 日志与 flags |
| `ENABLE_LOG` | 关闭时定义 `GOOGLE_STRIP_LOG` 等以精简日志 |

## 2.3 `src/` 划分

[`src/CMakeLists.txt`](../src/CMakeLists.txt) 仅包含：

```cmake
add_subdirectory(algorithms)
add_subdirectory(core)
add_subdirectory(main)
```

- **`algorithms`**：按 GNSS 处理阶段拆分的静态库（各 `*_adapters`、VOLK 模块、rtklib 等），由上层链接聚合。
- **`core`**：配置、接收机控制、流图、系统参数、监控与 SUPL 等。
- **`main`**：可执行文件 `gnss-sdr`，链接 `core_receiver`、`algorithms_libs`、flags、Boost、线程库等。

## 2.4 `core` 子模块

[`src/core/CMakeLists.txt`](../src/core/CMakeLists.txt)：

- `system_parameters` → `core_system_parameters`
- `libs` → `core_libs`（含 protobuf 生成的导航电文、SUPL、采样计数、OSNMA 等）
- `receiver` → **`core_receiver`**（控制线程、流图、工厂、INI 配置）
- `monitor` → `core_monitor`（`gnss_synchro` protobuf、UDP 监控等）

`core_receiver` 的 `target_link_libraries` 显式列出与算法侧的耦合：`signal_source_adapters`、`acquisition_adapters`、`tracking_adapters`、`channel_adapters`、`telemetry_decoder_adapters`、`obs_adapters`、`pvt_adapters` 以及 `data_type_adapters`、`input_filter_adapters`、`conditioner_adapters`、`resampler_adapters` 等。这反映了**运行时流图所依赖的全部适配器库**。

## 2.5 `algorithms` 子模块

[`src/algorithms/CMakeLists.txt`](../src/algorithms/CMakeLists.txt) 通过 `add_subdirectory` 引入各算法域；各域内再有 `adapters`、`gnuradio_blocks`、`libs` 子 CMake。聚合目标 **`algorithms_libs`** 在更深处的 CMake 中定义（与 `volk_gnsssdr`、`rtklib` 等子项目一并供链接）。

## 2.6 可执行文件与安装

[`src/main/CMakeLists.txt`](../src/main/CMakeLists.txt)：`gnss-sdr` 安装到 `bin`，并将 [`conf/`](../conf/) 安装到 `share/gnss-sdr`，默认配置复制为 `share/gnss-sdr/conf/default.conf`。
