// Copyright (c) 2026, Myriota Pty Ltd, All Rights Reserved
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

// This example demonstrates how to read RSSI for RF tests.
// Further information can be found in the README file.
//! [CODE]

#include <stdio.h>
#include "flex.h"
#include "flex_rssi.h"

#define APPLICATION_NAME "RF Test"

// Use the default frequency defined by the SDK for the RSSI check
#define FREQUENCY_HZ FLEX_RSSI_DEFAULT_FREQUENCY_HZ

// ========================================================================
// NOTE ON SAMPLES_COUNT:
// This example uses a SAMPLES_COUNT of 1 strictly for demonstration
// purposes so the terminal updates rapidly with real-time feedback.
// However, raw RF readings can be highly volatile, therefore it is highly
// advised to use a count > 1 (e.g: 5 to 10) to calculate a more stable
// and accurate average RSSI over time.
// ========================================================================
#define SAMPLES_COUNT 1

#define READ_INTERVAL_MS 1000
#define START_DELAY_MS 0
#define SAVE_LOGS 1

static void PrintRFTestResults(const int32_t rssi) {
  printf("\033[2J");
  printf("\033[H");
  printf("\nRF Test Results\n");
  printf("--------------------------\n");
  printf("%-15s | %-10ld\n", "RSSI (dBm)", rssi);
  printf("--------------------------\n\n");
}

static time_t RFTest(void) {
  // Ensure the example was built with the required feature flag.
  if (!FLEX_RSSICalcSupport()) {
    printf("ERROR: please compile with option \"-Drssi_calc_support=true\" to run this example\n");
    goto end;
  }

  // Continuously read and print the RSSI.
  // WARNING: A blocking while(1) loop inside a scheduled job will prevent
  // other jobs from running. This is acceptable for a dedicated diagnostic application.
  while (1) {
    const int32_t rssi =
      FLEX_RSSIAvgCalcRun(START_DELAY_MS, FREQUENCY_HZ, SAMPLES_COUNT, READ_INTERVAL_MS, SAVE_LOGS);
    PrintRFTestResults(rssi);
  }

end:
  // If we reach here (due to missing support), never run this job again.
  return FLEX_Never();
}

void FLEX_AppInit() {
  printf("%s\n", APPLICATION_NAME);
  FLEX_JobSchedule(RFTest, FLEX_ASAP());
}

//! [CODE]
