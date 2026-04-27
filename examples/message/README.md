# Schedule Message Example

This example demonstrates how to safely schedule custom messages for satellite transmission and actively monitor the status of the internal message queue.

## How it Works
 - Periodic Scheduling: The `SendMessage` job automatically runs to schedule a defined number of messages per day (configured via `MESSAGES_PER_DAY`).

 - Custom Payload: It constructs a packed message struct containing a sequence number and a timestamp. You can easily expand this struct to include your own application's sensor data.

 - Safe Queuing (Capacity Checks): Before attempting to schedule a message, the application checks `FLEX_MessageSlotsFree()` and `FLEX_MessageBytesFree()`. If the queue is full, it gracefully skips the current schedule to prevent overwriting older, unsent messages.

 - Message ID: The `FLEX_MessageSchedule` function pushes the payload to the queue. If successful, it returns the newly created message's unique ID (>= 0). A negative return value indicates a failure to schedule.

 - Queue Monitoring: After every scheduling attempt, the application prints a formatted table displaying the overall queue capacity and the exact `FLEX_MessageTransmitStatus` of every message currently in the system (e.g., `PENDING`, `ONGOING`, `COMPLETE`, or `EXPIRED`).

## Satellite Transmission
Messages are held in the queue and will be transmitted automatically when a satellite is overhead. You can check satellite access times for your location using the Device Manager
