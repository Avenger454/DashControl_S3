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

## Isolated Dash Control page test (new branch)

See [DASH_PAGE_CAN](docs/DASH_PAGE_CAN.md) for CAN wiring, console setup,
opt-in flags and bench validation. Only SPEEDO ROAD and VAC/BOOST are
controlled. All other controls are local previews, no real vehicle TX.
The original preview/demo and standalone SPEEDO CAN bench remain available.
