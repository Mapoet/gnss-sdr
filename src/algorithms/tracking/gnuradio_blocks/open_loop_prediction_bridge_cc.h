/*!
 * \file open_loop_prediction_bridge_cc.h
 * \brief Minimal bridge block for open-loop predictor integration.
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

#ifndef GNSS_SDR_OPEN_LOOP_PREDICTION_BRIDGE_CC_H
#define GNSS_SDR_OPEN_LOOP_PREDICTION_BRIDGE_CC_H

#include "gnss_block_interface.h"
#include "gnss_synchro.h"
#include <gnuradio/sync_block.h>

class open_loop_prediction_bridge_cc;
using open_loop_prediction_bridge_cc_sptr = gnss_shared_ptr<open_loop_prediction_bridge_cc>;

open_loop_prediction_bridge_cc_sptr open_loop_prediction_bridge_cc_make();

class open_loop_prediction_bridge_cc : public gr::sync_block
{
public:
    explicit open_loop_prediction_bridge_cc();
    int work(int noutput_items, gr_vector_const_void_star& input_items, gr_vector_void_star& output_items) override;
};

#endif  // GNSS_SDR_OPEN_LOOP_PREDICTION_BRIDGE_CC_H
