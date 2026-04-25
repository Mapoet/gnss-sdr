/*!
 * \file gps_l1_ca_open_loop_tracking.h
 * \brief Open-loop tracking adapter for GPS L1 C/A.
 *
 * This adapter currently reuses the DLL/PLL implementation path and serves as
 * an integration point for GNSS-R/GNSS-RO open-loop configurations.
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

#ifndef GNSS_SDR_GPS_L1_CA_OPEN_LOOP_TRACKING_H
#define GNSS_SDR_GPS_L1_CA_OPEN_LOOP_TRACKING_H

#include "gps_l1_ca_dll_pll_tracking.h"

class GpsL1CaOpenLoopTracking : public GpsL1CaDllPllTracking
{
public:
    GpsL1CaOpenLoopTracking(const ConfigurationInterface* configuration,
        const std::string& role,
        unsigned int in_streams,
        unsigned int out_streams);

    inline std::string implementation() override
    {
        return "GPS_L1_CA_OPEN_LOOP_Tracking";
    }
};

#endif  // GNSS_SDR_GPS_L1_CA_OPEN_LOOP_TRACKING_H
