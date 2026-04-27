// Copyright (c) 2016-2024, Myriota Pty Ltd, All Rights Reserved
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

// An example running on Myriota's "FlexSense" board.
// This example demonstrates how to schedule messages for satellite transmission.
// "SendMessage" job will schedule "MESSAGES_PER_DAY" messages per day.
// The "FLEX_MessageSchedule" function pushes each message to the queue.
// The message will be transmitted when a satellite is overhead.
// The satellite passes can be checked from Access Times in Device Manager.
// The return value of FLEX_MessageSchedule represents the unique ID of the
// successfully scheduled message. A negative return value (< 0) indicates a
// failure to schedule the message.
//! [CODE]

#include <stdio.h>
#include "flex.h"

#define APPLICATION_NAME "Schedule Message Example"

// Note: Modify this according to the application requirements.
#define MESSAGES_PER_DAY 4

typedef struct {
  uint16_t sequence_number;
  uint32_t time;
  // ADD YOUR PARAMETERS HERE
} __attribute__((packed)) message;

static const char* StatusString(const FLEX_MessageTransmitStatus status) {
  switch (status) {
    case FLEX_MSG_TRANSMIT_PENDING:
      return "PENDING";
    case FLEX_MSG_TRANSMIT_ONGOING:
      return "ONGOING";
    case FLEX_MSG_TRANSMIT_COMPLETE:
      return "COMPLETE";
    case FLEX_MSG_TRANSMIT_EXPIRED:
      return "EXPIRED";
  }
  return "UNKNOWN";
}

static void PrintMessageQueueInfo(void) {
  const int queue_size = FLEX_MessageSlotsMax();
  FLEX_MessageStatus message_status[queue_size];

  const int messages = FLEX_MessageQueueStatus(message_status, queue_size);

  printf("\n==== Message Queue Info ====\n");
  printf("Slots Free: %d / %d\n", FLEX_MessageSlotsFree(), queue_size);
  printf("Bytes Free: %d\n\n", (int)FLEX_MessageBytesFree());

  if (messages < 0) {
    printf("Error: Failed to retrieve queue status (%d)\n\n", messages);
    return;
  }

  if (messages == 0) {
    printf("Message queue is empty!\n\n");
    return;
  }

  printf(" %-10s | %-15s \n", "Message ID", "Transmit Status");
  printf("-----------------------------\n");

  for (int i = 0; i < messages; i++) {
    printf(" %-10u | %-15s \n", message_status[i].id, StatusString(message_status[i].status));
  }

  printf("=============================\n\n");
}

static time_t SendMessage(void) {
  static uint16_t sequence_number = 0;
  message message;

  message.sequence_number = sequence_number++;
  message.time = FLEX_TimeGet();
  // POPULATE YOUR DATA HERE

  if (FLEX_MessageSlotsFree() == 0) {
    printf("WARNING: no free message slots available! skipping message\n");
    goto next_schedule;
  }

  if (FLEX_MessageBytesFree() < sizeof(message)) {
    printf("WARNING: not enough free bytes for a %d-byte message! skipping message\n",
      sizeof(message));
    goto next_schedule;
  }

  // Schedule messages for satellite transmission
  const int message_id = FLEX_MessageSchedule((void*)&message, sizeof(message));
  if (message_id < 0) {
    printf("ERROR: Failed to schedule message\n");
  } else {
    printf("Scheduled message (ID %d) : %u %lu\n", message_id, message.sequence_number,
      message.time);
  }

next_schedule:
  PrintMessageQueueInfo();
  return (FLEX_TimeGet() + 24 * 3600 / MESSAGES_PER_DAY);
}

void FLEX_AppInit() {
  printf("%s\n", APPLICATION_NAME);
  FLEX_JobSchedule(SendMessage, FLEX_ASAP());
}

//! [CODE]
