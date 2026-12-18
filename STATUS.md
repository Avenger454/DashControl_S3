# DASH CONTROL status

## 2026-12-18 · Local control preview cleanup

Branch: feature/dash-control-cleanup. Baseline: feature/dash-control-ui
`5b5fa865195c6bfcd9fcf92ead061689857d51ea`. Main (`1f68a70`) is the older AFR/boost UART receiver and
was deliberately not used as the cleanup baseline. No merge to main.

### Scope and changes

User requested the same cleanup as SPEEDO/TACH/INFO1/INFO2, preserving visuals
and existing demo/local preview behavior. The UI feature branch already removed
the old UART receiver and AFR/boost/lap application logic; those removals are
prior work, not changes made in this cleanup.

- Removed unused SD_Card read/write/mount example source and header.
- Removed unused alternate UI CMake and unrelated explicit dependencies: FATFS,
  VFS, Wi-Fi, Bluetooth, NVS, SPI flash and ADC. The retained direct requirements
  are driver, esp_timer, esp_lcd, freertos and lvgl. No SDK/config upgrade.
- Preserved Buzzer source/include because EXIO_Init calls Buzzer_Off. Preserved
  actual EXIO/I2C/LCD/GT911/LVGL driver source and their startup behavior.
- main.c changed only to clarify local preview scope in a comment.
- All menus/layout/fonts/artwork are unchanged. Gauge/page selections and mode
  1..8 remain local and labeled offline. No CAN/UART sender/receiver was added.
- Local backlight slider, night mode, 75 percent startup brightness, fixed page
  defaults and UI-before-LVGL-task serialization remain unchanged.
- No radio networking, persistent records, vehicle acquisition or accounting.
- Existing placeholder page names are retained as previews, not represented as
  implemented pages on the four main gauges. Mode controls never select PRND.

### Verification

- Host C warnings-as-errors checks passed against actual startup source and
  extracted actual state/action/brightness callbacks with fake hardware/LVGL.
- Checked initialization order I2C, EXIO, LCD, touch, backlight off, LVGL, UI,
  LVGL task creation (8192 stack, priority 5, core 1), then 75 percent backlight.
- Checked mode lower/upper bounds 1..8, all four gauge selections, page wrap,
  default reset, local brightness and night/day brightness restoration.
- 36 retained UI/driver/config files are byte-identical to the baseline;
  source paths exist and unused SD build references were removed.
- git diff --check passed. Hardware-dependent config/assets remain untouched.
- ESP-IDF is unavailable here: firmware build NOT run. Host tests do not render
  LVGL or validate touch, PSRAM startup, SDK dependency linkage, FPS or CPU.
- No flash, serial session, physical CAN/UART traffic or storage writes.

### VS Code handoff

1. Save local edits; fetch and switch to feature/dash-control-cleanup.
2. Run idf.py build in the existing ESP-IDF environment for esp32s3. Preserve
   local sdkconfig, PSRAM, COM port, touch/display config and dependency versions.
3. After authorized flashing, compare home/submenus, gauge and page previews,
   mode limits 1..8, BACK/default actions, brightness slider, night restore,
   touch edges and performance overlay against feature/dash-control-ui.
4. Confirm offline labels and that previews do not operate remote equipment.
5. Record build/flash revision, visual/touch results and FPS/CPU in this file.
6. Coordinate real display/Gateway/TCU messaging separately before implementation.

The accepted SPEEDO demo/FPS result does not validate this S3 touchscreen build.
