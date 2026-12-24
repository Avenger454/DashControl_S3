# Firebird DASH CONTROL

480 x 480 ESP32-S3 2.1-inch A-pillar control touchscreen. This repository is
source-available for personal/educational use; commercial use is not permitted.
Existing LICENSE terms remain unchanged.

Use feature/dash-control-cleanup for the cleaned local-preview build. It is
based on feature/dash-control-ui. Main still contains the earlier AFR/boost
UART receiver and is not the current control-interface baseline.

## Current behavior

- Home, gauge selection, per-gauge page previews, transmission mode preview,
  display brightness and settings menus.
- Transmission mode bounded to 1..8. No PRND, shifting or trans-brake commands.
- All remote gauge/page/mode choices are local previews with offline labels.
  Future placeholder page names are not claims of implemented remote layouts.
- Local backlight slider and night mode work on this touchscreen. Startup
  brightness is 75 percent; local page defaults are fixed.
- No UART/CAN transport, vehicle acquisition, persistent accounting or SD code.

Cleanup preserves all UI/visual resources and hardware driver configuration.
The startup buzzer-off helper remains because EXIO initialization uses it.
LVGL task starts after UI construction. Preserve PSRAM and GT911 configuration.

## Build and test

Use the existing VS Code ESP-IDF environment and esp32s3 target:

```
idf.py build
```

Do not retarget or overwrite local SDK/port settings. Hardware builds and
visual/touch/FPS checks of this cleanup remain pending. See STATUS.md for the
on-device checklist and AGENTS.md for architectural constraints.

```
python tests/run_host_tests.py
```

Host tests require a C compiler (CC, default cc). They compile actual startup
and extracted callbacks with fake drivers/LVGL. They verify state transitions
and call order, not rendered pixels, SDK linkage or physical touch behavior.

Future Gateway/gauge transport and TurboLamik mode selection require verified,
coordinated protocol definitions before any remote commands are implemented.

## Waveshare 2.1-inch isolated bench build

On feature/dash-control-can use ESP-IDF 5.5.6 and a separate ESP32-S3
sdkconfig with USB Serial/JTAG as the primary console, UART console off,
16 MB flash, octal PSRAM and the existing display settings. The baseline
archive includes the effective sdkconfig and dependency lock. Keep the
development checkout's local configuration separate. From a build copy
with that configuration run

```powershell
idf.py -B build-21 -D DASH_CONTROL_CAN_BENCH=ON -D DASH_CONTROL_CST820=ON -D DASH_CONTROL_LCD_21=ON build
```

The LCD option selects the Waveshare ST7701 2.1-inch sequence and timing.
CST820 expects ID B7 at 0x15. Both options default off to preserve the
earlier LCD profile and GT911. The CAN option also defaults off.
Use native USB only, leave USB-UART unplugged and disconnect CANH/L
before boot, reset, flash or a monitor change that could reset the board.
After the UI starts, use GPIO43 TXD to CTX and GPIO44 RXD to CRX on the
isolated dashboard transceiver. A local success alert requires independent
SPEEDO confirmation. Check state, TEC, REC and tx_failed if offline.

## Isolated Dash Control page test

See [DASH_PAGE_CAN](docs/DASH_PAGE_CAN.md) for CAN wiring, console setup,
opt-in flags and bench validation. Only SPEEDO ROAD and VAC/BOOST are
controlled. All other controls are local previews, no real vehicle TX.
The original preview/demo and standalone SPEEDO CAN bench remain available.
