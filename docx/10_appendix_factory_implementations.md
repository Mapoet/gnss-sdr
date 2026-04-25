# 10. 附录：`GNSSBlockFactory` 可识别 `implementation` 字符串

下列字符串来自 [`src/core/receiver/gnss_block_factory.cc`](../src/core/receiver/gnss_block_factory.cc) 中 `get_signal_source_block`、`get_acq_block`、`get_trk_block`、`get_tlm_block` 以及 `get_block` 内联分支。**未列出**的字符串会导致工厂返回空并打印配置错误（除非走 `Pass_Through` 等默认）。

部分源类仅在定义了对应 CMake 宏时编译（例如 `RAW_UDP`、`ENABLE_FPGA`、`ENABLE_OPENCL`）；若二进制未包含该分支，即使配置写了字符串也会在链接阶段不存在——以你本地 `cmake` 选项为准。

## 10.1 信号源（`get_signal_source_block`）

| implementation 字符串 |
|------------------------|
| Fifo_Signal_Source |
| File_Signal_Source |
| File_Timestamp_Signal_Source |
| Multichannel_File_Signal_Source |
| Custom_UDP_Signal_Source（需 RAW_UDP） |
| Nsr_File_Signal_Source |
| Two_Bit_Cpx_File_Signal_Source |
| Four_Bit_Cpx_File_Signal_Source |
| Two_Bit_Packed_File_Signal_Source |
| NTLab_File_Signal_Source |
| Spir_File_Signal_Source |
| Spir_GSS6450_File_Signal_Source |
| RtlTcp_Signal_Source |
| Labsat_Signal_Source |
| UHD_Signal_Source（需 UHD 驱动宏） |
| ION_GSMS_Signal_Source（需 ENABLE_ION） |
| Raw_Array_Signal_Source |
| Osmosdr_Signal_Source（需 OSMOSDR_DRIVER） |
| Limesdr_Signal_Source |
| Plutosdr_Signal_Source |
| Ad936x_Custom_Signal_Source |
| Fmcomms2_Signal_Source |
| Flexiband_Signal_Source |
| ADRV9361_Z7035_Signal_Source_FPGA |
| FMCOMMS5_Signal_Source_FPGA |
| MAX2771_EVKIT_Signal_Source_FPGA |
| DMA_Signal_Source_FPGA |
| ZMQ_Signal_Source |

## 10.2 捕获（`get_acq_block`）

| implementation 字符串 |
|------------------------|
| GPS_L1_CA_PCPS_Acquisition |
| GPS_L1_CA_PCPS_Assisted_Acquisition |
| GPS_L1_CA_PCPS_Tong_Acquisition |
| GPS_L1_CA_PCPS_Acquisition_Fine_Doppler |
| GPS_L1_CA_PCPS_QuickSync_Acquisition |
| GPS_L2_M_PCPS_Acquisition |
| GPS_L5i_PCPS_Acquisition |
| Galileo_E1_PCPS_Ambiguous_Acquisition |
| Galileo_E1_PCPS_8ms_Ambiguous_Acquisition |
| Galileo_E1_PCPS_Tong_Ambiguous_Acquisition |
| Galileo_E1_PCPS_CCCWSR_Ambiguous_Acquisition |
| Galileo_E1_PCPS_QuickSync_Ambiguous_Acquisition |
| Galileo_E5a_Noncoherent_IQ_Acquisition_CAF |
| Galileo_E5a_Pcps_Acquisition |
| Galileo_E5b_PCPS_Acquisition |
| Galileo_E6_PCPS_Acquisition |
| GLONASS_L1_CA_PCPS_Acquisition |
| GLONASS_L2_CA_PCPS_Acquisition |
| BEIDOU_B1I_PCPS_Acquisition |
| BEIDOU_B3I_PCPS_Acquisition |
| QZSS_L1_PCPS_Acquisition |
| QZSS_L5i_PCPS_Acquisition |
| GPS_L1_CA_PCPS_OpenCl_Acquisition（OpenCL） |
| GPS_L1_CA_PCPS_Acquisition_FPGA |
| Galileo_E1_PCPS_Ambiguous_Acquisition_FPGA |
| GPS_L2_M_PCPS_Acquisition_FPGA |
| GPS_L5i_PCPS_Acquisition_FPGA |
| Galileo_E5a_Pcps_Acquisition_FPGA |
| Galileo_E5b_PCPS_Acquisition_FPGA |

## 10.3 跟踪（`get_trk_block`）

| implementation 字符串 |
|------------------------|
| GPS_L1_CA_DLL_PLL_Tracking |
| GPS_L1_CA_Gaussian_Tracking |
| GPS_L1_CA_KF_Tracking |
| GPS_L1_CA_TCP_CONNECTOR_Tracking |
| Galileo_E1_DLL_PLL_VEML_Tracking |
| Galileo_E1_TCP_CONNECTOR_Tracking |
| Galileo_E5a_DLL_PLL_Tracking |
| Galileo_E5b_DLL_PLL_Tracking |
| Galileo_E6_DLL_PLL_Tracking |
| GPS_L2_M_DLL_PLL_Tracking |
| GPS_L5i_DLL_PLL_Tracking 或 GPS_L5_DLL_PLL_Tracking |
| GLONASS_L1_CA_DLL_PLL_Tracking |
| GLONASS_L2_CA_DLL_PLL_Tracking |
| BEIDOU_B1I_DLL_PLL_Tracking |
| BEIDOU_B3I_DLL_PLL_Tracking |
| QZSS_L1_CA_DLL_PLL_Tracking |
| QZSS_L5_DLL_PLL_Tracking |
| GPS_L1_CA_DLL_PLL_Tracking_GPU |
| GPS_L1_CA_DLL_PLL_Tracking_FPGA |
| Galileo_E1_DLL_PLL_VEML_Tracking_FPGA |
| GPS_L2_M_DLL_PLL_Tracking_FPGA |
| GPS_L5i_DLL_PLL_Tracking_FPGA 或 GPS_L5_DLL_PLL_Tracking_FPGA |
| Galileo_E5a_DLL_PLL_Tracking_FPGA |

## 10.4 电文解码（`get_tlm_block`）

| implementation 字符串 |
|------------------------|
| GPS_L1_CA_Telemetry_Decoder |
| Galileo_E1B_Telemetry_Decoder |
| SBAS_L1_Telemetry_Decoder |
| Galileo_E5a_Telemetry_Decoder |
| Galileo_E5b_Telemetry_Decoder |
| Galileo_E6_Telemetry_Decoder |
| GPS_L2C_Telemetry_Decoder |
| GLONASS_L1_CA_Telemetry_Decoder |
| GLONASS_L2_CA_Telemetry_Decoder |
| GPS_L5_Telemetry_Decoder |
| BEIDOU_B1I_Telemetry_Decoder |
| BEIDOU_B3I_Telemetry_Decoder |
| QZSS_L1_Telemetry_Decoder |
| QZSS_L5_Telemetry_Decoder |

## 10.5 通用 `get_block`（调理 / 观测量 / PVT）

| 分类 | implementation 字符串 |
|------|------------------------|
| 透传 | Pass_Through |
| 数据类型 | Byte_To_Short, Ibyte_To_Cbyte, Ibyte_To_Cshort, Ibyte_To_Complex, Ishort_To_Cshort, Ishort_To_Complex, Cshort_To_Gr_Complex |
| 滤波 | Fir_Filter, Freq_Xlating_Fir_Filter, Beamformer_Filter, Pulse_Blanking_Filter, Notch_Filter, Notch_Filter_Lite |
| 重采样 | Direct_Resampler, Fractional_Resampler, Mmse_Resampler |
| 观测量 | Hybrid_Observables, GPS_L1_CA_Observables, GPS_L2C_Observables, Galileo_E5A_Observables（均映射到 HybridObservables 构造） |
| PVT | RTKLIB_PVT, GPS_L1_CA_PVT, Galileo_E1_PVT, Hybrid_PVT（均映射到 Rtklib_Pvt 构造） |

捕获/跟踪/电文也可通过 **`GetBlock`** 间接走 `get_acq_block` / `get_trk_block` / `get_tlm_block`（在 `get_block` 中顺序尝试）。

## 10.6 `SignalConditioner.implementation`

| 值 | 含义 |
|----|------|
| Pass_Through | 单块透传，忽略子 role 的非 Pass 配置（告警） |
| Array_Signal_Conditioner | 阵列调理 |
| Signal_Conditioner | 标准三段式组合（DataTypeAdapter + InputFilter + Resampler） |

## 10.7 通道计数键与 `signal_mapping` 后缀

配置中 **`Channels_<suffix>.count`** 的 `<suffix>` 须与工厂内 `signal_mapping` 第一列一致（如 `1C`、`1B`、`L5`…），否则该体制通道数不会被 `get_channel_count` 计入。
