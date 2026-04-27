/// \file flex_rssi.h
// Copyright (c) 2025, Myriota Pty Ltd, All Rights Reserved
// SPDX-License-Identifier: BSD-3-Clause-Attribution
//
// This file is licensed under the BSD with attribution  (the "License"); you
// may not use these files except in compliance with the License.
//
// You may obtain a copy of the License here:
// LICENSE-BSD-3-Clause-Attribution.txt and at
// https://spdx.org/licenses/BSD-3-Clause-Attribution.html
//
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef FLEX_RSSI_H
#define FLEX_RSSI_H

#include <stdbool.h>
#include <stdint.h>

/// @defgroup RSSI RSSI testing
/// @brief Functions to support testing the RSSI of the FlexSense
///
/// \section rssi_testing RSSI testing
/// The FlexSense Received Signal Strength Indicator (RSSI) testing functions
/// are disabled by default. To enable them, you must include the flag
/// `-Drssi_calc_support=true` when building. The complete `meson` command for
/// setup will look like this:
///
/// `meson setup –crossfile flex-crossfile.ini -Drssi_calc_support=true build`
///
/// \subsection rssi_testing_impact Impacts of Enabling RSSI Testing
///  * **BLE Advertisements:** FlexSense will no longer automatically enable BLE
///     Advertisements on startup.
///  * **Manual Activation:** The physical button on the unit will still
///     start the BLE advertisement.
///  * **RSSI Readings:** FlexSense will no longer perform its own RSSI reading
///     test. You must implement the readings yourself if you want a value
///     reported via the FlexAssist application.
///
/// \subsection rssi_testing_accuracy Important Note on Accuracy
/// Be aware that **BLE advertising will cause inaccurate RSSI readings**.
/// It is critical to design your applications to minimize or avoid concurrent
/// BLE advertising during RSSI measurements.
///
///@{

/// The default frequency, in Hertz, used for executing the RSSI test.
#define FLEX_RSSI_DEFAULT_FREQUENCY_HZ 400500000

/// Reports whether the user application was compiled with the
/// option `-Drssi_calc_support=true`.
bool FLEX_RSSICalcSupport(void);

/// This function performs a series of Received Signal Strength Indicator (RSSI)
/// readings and returns their average.
/// \param start_delay_ms The time, in milliseconds, to wait before the first
///        reading. This delay can help prevent inaccurate measurements caused
///        by the proximity of the tester's body to the device before testing
///        begins.
/// \param frequency_hz The frequency, in hertz, at which to test for RSSI.
///        This should almost always be set to `FLEX_RSSI_DEFAULT_FREQUENCY_HZ`.
/// \param samples_count The total number of RSSI samples to be read.
/// \param read_interval_ms The delay, in milliseconds, between each consecutive
///         RSSI reading.
/// \param should_log A boolean flag indicating whether the RSSI readings should
///        be logged. The logs are viewable in the DeviceAssist logs window.
/// \return The cacluated RSSI average
/// \retval 0 This most likely indicates that application was not built with
///        `-Drssi_calc_support=true`. You should check the result of
///        `bool FLEX_RSSICalcSupport(void)`
/// \retval "< -99" Indicates a "good" noise level
/// \retval "-99 to -95" Indicates a "acceptable" noise level
/// \retval ">= -94" Indicates a "poor" noise level
int32_t FLEX_RSSIAvgCalcRun(const uint32_t start_delay_ms, const uint32_t frequency_hz,
  const uint32_t samples_count, const uint32_t read_interval_ms, const bool should_log);

///@}

#endif /* FLEX_RSSI_H */
