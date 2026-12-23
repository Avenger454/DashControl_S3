# DASH CONTROL development

Read STATUS.md before work. This is the 480 x 480 ESP32-S3 2.1-inch A-pillar
control touchscreen for the 91 Firebird, not a vehicle data gauge or gateway.
The active local preview UI is based on feature/dash-control-ui, not the older
AFR/boost UART receiver on main. Cleanup branch: feature/dash-control-cleanup.

## Preserve during cleanup

- Preserve UI source/layout, fonts, colors, touch targets, menu navigation and
  local offline labels. Mode selection is limited to 1 through 8. Do not add
  PRND, gear commands, trans-brake or other transmission controls.
- Preserve fixed page defaults and local preview behavior. Page names include
  future placeholders and do not imply those remote pages are implemented.
- Preserve LCD/I2C/GT911/EXIO/LVGL setup, GPIOs, PSRAM config, timings, backlight
  behavior and UI-before-LVGL-task startup serialization. No SDK upgrade.
- Keep Buzzer_Off startup dependency. Do not remove it as unused merely because
  the menu does not expose buzzer controls. Do not change driver internals.
- All page/mode commands remain local previews. No UART/CAN transmit or remote
  control path is implemented. Future Gateway/display/DashControl protocol
  changes require cross-repository coordination and verified settings.
- No vehicle acquisition, accounting, persistence, radio networking or SD-card
  test code belongs in this local-preview cleanup.

## Workflow and verification

Preserve user edits and machine-specific VS Code/COM settings. Do not touch
Base-4Inch or other repos. Run python tests/run_host_tests.py for changes to
startup/actions, then idf.py build in the existing ESP-IDF/esp32s3 environment.
Fake driver/LVGL tests do not verify rendered pixels, touch hardware or SDK
linkage. No flashing/physical traffic without authorization. Update STATUS.md
for significant work with changes, evidence, limitations and next steps.
Keep actual touchscreen brightness changes separate from preview-only remote
brightness/page/mode selections. Do not claim controls were sent remotely.

## 2026-12-23 — isolated DASH CONTROL / SPEEDO page integration

Read docs/DASH_PAGE_CAN.md. Owner requested Dash Control integration.
Only explicit build flags enable marked bench commands on CAN1: ID 0x510,
target SPEEDO, absolute ROAD/BOOST only. Preserve normal preview/demo,
screen artwork and startup sequencing. No TX to MS3/TCU; no remote
brightness, trans mode, persistence or OTA. No claim of delivered commands
without receiver evidence. Keep dash_page_can.h and DASH_PAGE_CAN.md
byte-identical between the two repos. Original telemetry contract remains
unchanged. Verify S3 UART mux and native USB console before wiring; keep
CAN disconnected at controller boot/flash. Update STATUS, run host tests,
and wait for owner hardware validation before merge.
