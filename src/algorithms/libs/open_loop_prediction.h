/*!
 * \file open_loop_prediction.h
 * \brief Open-loop prediction contract for GNSS-R/GNSS-RO integration.
 *
 * -----------------------------------------------------------------------------
 *
 * GNSS-SDR is a Global Navigation Satellite System software-defined receiver.
 * This file is part of GNSS-SDR.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * -----------------------------------------------------------------------------
 */

#ifndef GNSS_SDR_OPEN_LOOP_PREDICTION_H
#define GNSS_SDR_OPEN_LOOP_PREDICTION_H

#include <cstddef>
#include <cstdint>
#include <vector>

enum class OpenLoopMode : uint8_t
{
    kDirect = 0,
    kGnssR = 1,
    kGnssRo = 2
};

struct OpenLoopPvtState
{
    double ecef_x_m{0.0};
    double ecef_y_m{0.0};
    double ecef_z_m{0.0};
    double ecef_vx_ms{0.0};
    double ecef_vy_ms{0.0};
    double ecef_vz_ms{0.0};
    double gps_time_s{0.0};
};

struct OpenLoopSignalDescriptor
{
    char system{'G'};
    uint32_t prn{0U};
    char signal[3]{'1', 'C', '\0'};
};

struct DdmGridDefinition
{
    double center_frequency_hz{0.0};
    double delta_fd_hz{0.0};
    double delta_tau_s{0.0};
    uint32_t doppler_bins{0U};
    uint32_t delay_bins{0U};
};

struct DdmPeakObservation
{
    int32_t i_fd_peak{-1};
    int32_t i_tau_peak{-1};
    double p_max{0.0};
    double doppler_peak_hz{0.0};
    double pseudorange_peak_m{0.0};
};

struct OpenLoopPredictionInput
{
    OpenLoopMode mode{OpenLoopMode::kDirect};
    OpenLoopSignalDescriptor signal{};
    OpenLoopPvtState transmitter{};
    OpenLoopPvtState receiver{};
    DdmGridDefinition ddm_grid{};
    double receiver_timestamp_s{0.0};
    double feature_timestamp_s{0.0};
    bool has_feature_timestamp{false};
};

struct OpenLoopPredictionOutput
{
    bool valid{false};
    double predicted_pseudorange_m{0.0};
    double predicted_doppler_hz{0.0};
    double predicted_code_phase{0.0};
    double predicted_carrier_phase_rads{0.0};
    std::vector<float> ddm_power;
    DdmPeakObservation peak{};
};

/*!
 * \brief Minimal placeholder implementation of open-loop predictor.
 *
 * This intentionally provides a stable contract so downstream integrations
 * (tracking/observables/PVT) can be wired before plugging production models.
 */
OpenLoopPredictionOutput compute_open_loop_prediction(const OpenLoopPredictionInput& input);

/*!
 * \brief Utility to map DDM peak index into physical observables.
 */
DdmPeakObservation map_ddm_peak_to_observables(
    int32_t i_fd_peak,
    int32_t i_tau_peak,
    double p_max,
    const DdmGridDefinition& grid);

#endif  // GNSS_SDR_OPEN_LOOP_PREDICTION_H
