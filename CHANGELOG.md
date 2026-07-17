# Changelog

## Flex SDK Release v2.6.1

**Fixes**
* Fixes an issue in the Modbus example where a full read buffer was incorrectly treated as an error instead of a successful completion, causing the operation to wait until hitting a timeout.
* Updates the Modbus library parser to safely return -MODBUS_ERROR_MALFORMED_RESPONSE instead of crashing (asserting) if a received packet size is too short.

## Flex SDK Release v2.6.0

**New Features**
* Updates the `FLEX_MessageSchedule` API to return a message ID upon successful scheduling.
* Adds the `FLEX_MessageSlotsMax` API to return the maximum number of messages that the message queue can contain
* Adds the `FLEX_MessageQueueStatus` API to retrieve the status of all messages currently in the queue
* Adds the `FLEX_MessageQueueDelete` API to remove a specific message from the queue by its message ID
* Adds support for RSSI measurements through `FLEX_RSSIAvgCalcRun` to assist deployment derisking and debugging.

**Improvements**

* Renamed binary extensions to `.no_network_info` and `.with_network_info` to clarify which has network info embedded.
* Improved DIO documentation clarifying that only one wakeup pin can be enabled at a time.
* Fixed the `FLEX_DiagConfvalueNotifyHandler` not triggering after value changes.
* Updated the documentation to clarify the impact on FlexAssist diagnostics refresh when the app is built with GNSS disabled.
* Updates supported platforms to include Ubuntu 24.04
* Updates supported platforms to include macOS 26 (Tahoe)

**Other Changes**

* Drops installation support for Ubuntu 20.04
* Drops installation support for macOS 15 (Sequoia) and earlier versions

## Flex SDK Release v2.5.1

* Fixes a bug from v2.4.0 that prevented the External Digital I/O Wakeup event from being triggered. This fix ensures that the event operates as intended, restoring the expected functionality.

## Flex SDK Release v2.5.0

* Improves the current version reporting in the terminal output.
* Increases the space available for the user application.
* Adds additional default device diagnostics.
* Adds an RSSI measurement each time the BLE advertising is activated.
* Updates the developer documentation to provide guidance on power management.
* Fixes a bug that could cause the device temperature to be misread when the read is performed immediately after a sleep period that was 2 minutes or longer.

## Flex SDK Release v2.4.0

#### Battery and power status
* Adds `FLEX_GetBatteryVoltage` API to return the battery voltage in mV.
* Adds `FLEX_IsOnExternalPower` API to return if FlexSense is powered externally or via battery power.
* Adds `FLEX_OnExternalPowerHandlerSet` API to create an event handler for when the external power state changes.
* Adds the `battery` example that demonstrates the usage of the battery and power status APIs.

#### Configuration and diagnostics
Adds the ability to store configuration and diagnostic values.
* Configuration values persist through resets and can be updated via Bluetooth using the FlexAssist mobile application.
* Diagnostic values are set to persist through resets or not and can be viewed but not updated over Bluetooth using the FlexAssist mobile application.
* Adds `FLEX_DiagConfValueWrite` API to write a configuration or diagnostic value to memory.
* Adds `FLEX_DiagConfValueRead` API to read a configuration or diagnostic value to memory.
* Adds `FLEX_DiagConfValueNotifyHandlerSet` to create an event handler for when a configuration or diagnostic value changes.
* Adds the `configuration` example that demonstrates the usage of the configuration and diagnostic APIs.

#### General
* Adds the `i2c_bme280` example that demonstrates FlexSense interfacing with a BME280 sensor via I2C.
* Updates the file extension of the compiled binaries that do not include network info to .nonetwork.bin.

## Flex SDK Release v2.3.1

* Fix issue where the default serial configuration was set to nine databits.

## Flex SDK Release v2.3.0

* Adds support to transmit messages larger than 20 bytes.
* Adds `FLEX_MessageSlotsFree` API to return the number of messages that can be scheduled in the message queue
* Allow user applications to control the onboard blue LED using `FLEX_LEDBlueStateSet`.
* Adds Serial interface configuration options for message stopbits and databits.
* Fixed an issue with Serial interface parity settings.

## Flex SDK Release v2.2.4

* Fix issue where `FLEX_SerialDeinit(void)` was not correctly turning off RS232
  and RS485 power. This ensures that devices using RS232 and RS485 do not
  consume power in sleep mode.

## Flex SDK Release v2.2.3

* Fix a problem in the Modbus example where the sequence number would print
  4294967295 instead of 255.

* Fix a bug the Modbus library where `modbus_read` would cause a buffer
  overflow.

## Flex SDK Release v2.2.2

* Fix remove hard coded time stamp from `bulidkey.py`.

* Add missing Modbus library README.

## Flex SDK Release v2.2.1

* Fix a problem where the Modbus library would crashing when disconnected from
  sensor.

* Add retries attempts to `read_temperature_and_humidity` in the modbus
  example.

* Add README for the modbus library.

## Flex SDK Release v2.2.0

* Add Modbus library to simplify the development of firmware to interface
  Modbus sensors with the FlexSense device.

* Add the `message_store.py` script to Flex-SDK. This script provides the user
  with the ability to query device messages successfully received and stored in
  the "Myriota Message Store".

* Document `FLEX_AppVersionString` function in `flex.h`, clarifying that this
  function can be used to communicate the application version via BLE.

* Fix a problem where the pulse counter was configured by default to use the
  internal pull-down which was poorly interacting with an external pull-up. As
  a part of this change the `FLEX_PCNT_PULL_UP` flag has been deprecated. Users
  of the pulse counter should notice reduced power consumption from the
  device due to this change.

* Add support to configure the parity of the RS232/R485 serial interfaces using
  the new `FLEX_SerialInitEx` function.

* Updates to Flex SDK's documentation:

    - Fix the GCC toolchain path reference.

    - Add links to Flex SDK and Flex Reference Application source code on
      Github.

    - General improvements to development environment setup, build, and
      programming instructions.

## Release Flex SDK v2.1.0

* Change prefix for applications without network information merged in from
  "_build_key.bin" to ".app.bin"

* Add option to build application with cold_start network information via
  `-Dcold_start` configuration flag. NOTE: Builds default to using warm start
  network information.

* Unify `FLEX_***HandlerModifyAction` enums into a single enum
  `FLEX_HandlerModifyAction`.

* Meson now builds both RS-485 and RS-232 examples simultaneously

* Now supports basic diagnostic features when used in conjunction with
  FlexSense's BLE firmware version `ble_firmware-v0.7.5_385ebbd-FlexSense.bin`

* Update libflex dependency to `libflex-v1.3.1.a`

* Update system_image dependency to `system_image-2.0.2-FlexSense.bin`

* Fix "const" correctness for `FLEX_ModuleIDGet` and `FLEX_RegistrationCodeGet`

* Fix error is libflex meson.build  where it wasn't formatting an error message
  string correctly.

## Release Flex SDK v2.0.0

* Updates the ARM GNU toolchain to v13.2

* Flex SDK is now built on top of Myriota SDK 2.0

* Removes the need for network information programming

* User Application are now built as merged binary requiring the user to
  programming them using 'updater.py' with the '-m' flag.

* Add Downlink functionality with the `FLEX_MessageReceiveHandlerModify` API

* Improve the communication of error with the introduction of flex_error.h

* Builds both the rs232 and rs485 examples simultaneously

## Release Flex SDK v1.0.0

* Initial Release
