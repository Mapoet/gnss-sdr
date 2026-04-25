/*!
 * \file open_loop_prediction.cc
 * \brief Open-loop prediction placeholder implementation.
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

#include "open_loop_prediction.h"
#include "MATH_CONSTANTS.h"
#include <cmath>

namespace
{
double safe_square(double x)
{
    return x * x;
}
}  // namespace

DdmPeakObservation map_ddm_peak_to_observables(
    int32_t i_fd_peak,
    int32_t i_tau_peak,
    double p_max,
    const DdmGridDefinition& grid)
{
    DdmPeakObservation peak{};
    peak.i_fd_peak = i_fd_peak;
    peak.i_tau_peak = i_tau_peak;
    peak.p_max = p_max;
    peak.doppler_peak_hz = static_cast<double>(i_fd_peak) * grid.delta_fd_hz;
    peak.pseudorange_peak_m = static_cast<double>(i_tau_peak) * grid.delta_tau_s * SPEED_OF_LIGHT_M_S;
    return peak;
}

OpenLoopPredictionOutput compute_open_loop_prediction(const OpenLoopPredictionInput& input)
{
    OpenLoopPredictionOutput out{};

    const double dx = input.transmitter.ecef_x_m - input.receiver.ecef_x_m;
    const double dy = input.transmitter.ecef_y_m - input.receiver.ecef_y_m;
    const double dz = input.transmitter.ecef_z_m - input.receiver.ecef_z_m;
    const double range_m = std::sqrt(safe_square(dx) + safe_square(dy) + safe_square(dz));

    const double dvx = input.transmitter.ecef_vx_ms - input.receiver.ecef_vx_ms;
    const double dvy = input.transmitter.ecef_vy_ms - input.receiver.ecef_vy_ms;
    const double dvz = input.transmitter.ecef_vz_ms - input.receiver.ecef_vz_ms;
    const double los_norm = (range_m > 1.0) ? range_m : 1.0;
    const double radial_rate_ms = (dx * dvx + dy * dvy + dz * dvz) / los_norm;

    out.valid = true;
    out.predicted_pseudorange_m = range_m;
    out.predicted_doppler_hz = -radial_rate_ms;
    out.predicted_code_phase = 0.0;
    out.predicted_carrier_phase_rads = 0.0;

    if (input.ddm_grid.doppler_bins > 0U && input.ddm_grid.delay_bins > 0U)
        {
            const auto center_fd = static_cast<int32_t>(input.ddm_grid.doppler_bins / 2U);
            const auto center_tau = static_cast<int32_t>(input.ddm_grid.delay_bins / 2U);
            out.peak = map_ddm_peak_to_observables(center_fd, center_tau, 1.0, input.ddm_grid);
        }
    else
        {
            out.peak = DdmPeakObservation{};
            out.peak.doppler_peak_hz = out.predicted_doppler_hz;
            out.peak.pseudorange_peak_m = out.predicted_pseudorange_m;
        }

    return out;
}
