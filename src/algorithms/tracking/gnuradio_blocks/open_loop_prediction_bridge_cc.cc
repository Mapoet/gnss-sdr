/*!
 * \file open_loop_prediction_bridge_cc.cc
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

#include "open_loop_prediction_bridge_cc.h"
#include <gnuradio/io_signature.h>
#include <algorithm>

open_loop_prediction_bridge_cc_sptr open_loop_prediction_bridge_cc_make()
{
    return open_loop_prediction_bridge_cc_sptr(new open_loop_prediction_bridge_cc());
}

open_loop_prediction_bridge_cc::open_loop_prediction_bridge_cc()
    : gr::sync_block("open_loop_prediction_bridge_cc",
          gr::io_signature::make(1, 1, sizeof(Gnss_Synchro)),
          gr::io_signature::make(1, 1, sizeof(Gnss_Synchro)))
{
}

int open_loop_prediction_bridge_cc::work(
    int noutput_items,
    gr_vector_const_void_star& input_items,
    gr_vector_void_star& output_items)
{
    const auto* in = reinterpret_cast<const Gnss_Synchro*>(input_items[0]);
    auto* out = reinterpret_cast<Gnss_Synchro*>(output_items[0]);
    std::copy(in, in + noutput_items, out);
    return noutput_items;
}
