/*!
 * \file gps_l1_ca_open_loop_tracking.cc
 * \brief Open-loop tracking adapter for GPS L1 C/A.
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

#include "gps_l1_ca_open_loop_tracking.h"

GpsL1CaOpenLoopTracking::GpsL1CaOpenLoopTracking(
    const ConfigurationInterface* configuration,
    const std::string& role,
    unsigned int in_streams,
    unsigned int out_streams)
    : GpsL1CaDllPllTracking(configuration, role, in_streams, out_streams)
{
}
