# 9. 测试与配置示例

## 9.1 `tests/` 结构

- 根 [`tests/CMakeLists.txt`](../tests/CMakeLists.txt)：`include_directories` 指向 `src/core/receiver`；定义 **`download_test_file`** 用于带哈希校验的测试数据下载；集成 **GoogleTest**。
- **`tests/unit-tests/`**：按算法域划分的单元测试（如 `signal-processing-blocks/libs`），依赖 `ENABLE_UNIT_TESTING`。
- **`tests/system-tests/`**：端到端或近端到端场景，常依赖 `ENABLE_SYSTEM_TESTING` 与额外数据（`ENABLE_UNIT_TESTING_EXTRA` 等）。
- **`tests/benchmarks/`**：性能基准（若启用）。

运行方式以构建目录为准，例如 `ctest` 或直接运行 `build/tests/run_tests`（若目标已生成）。

## 9.2 `conf/` 与代码的对应关系

[`conf/`](../conf/) 下为 INI 片段组合成的完整接收机描述，典型键包括：

- `SignalSource.*`、`SignalConditioner.*`、`DataTypeAdapter.*`、`InputFilter.*`、`Resampler.*`；
- `Channels_<signal>.count` 与 `Channel0.*`…`ChannelN.*`；
- `Acquisition_*`、`Tracking_*`、`TelemetryDecoder_*` 的 `.implementation` / `.item_type`；
- `Observables.*`、`PVT.*`、`GNSS-SDR.*` 全局开关。

### 9.2.1 示例：GPS L1 C/A 文件 + ibyte

[`conf/File_input/GPS/gnss-sdr_GPS_L1_CA_ibyte.conf`](../conf/File_input/GPS/gnss-sdr_GPS_L1_CA_ibyte.conf) 展示：

- `File_Signal_Source` + `ibyte`；
- `Ibyte_To_Complex` 数据适配；
- `Channels_1C.count` 与 `GPS_L1_CA_*` 捕获/跟踪/电文实现组合。

阅读该文件并对照 [`GNSSBlockFactory::GetChannel`](../src/core/receiver/gnss_block_factory.cc) 可快速建立**配置 role → C++ 类** 的心智模型。

## 9.3 默认配置

[`conf/gnss-sdr.conf`](../conf/gnss-sdr.conf) 为仓库内默认示例；安装后复制为 `share/gnss-sdr/conf/default.conf`（见 `src/main/CMakeLists.txt`）。

## 9.4 建议的验证步骤（集成后）

1. 使用最小 `Channels_*.count=1` 与短文件源跑通；
2. 打开 `ENABLE_LOG`，确认 `acquisition_manager` 与 `apply_action` 日志符合预期；
3. 运行与所改模块相关的 `unit-tests` 子集。
