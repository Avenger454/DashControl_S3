# DASH CONTROL status

## 2026-12-24 - Main baseline and next development phase

All four local main branches advanced to bench-integration-2026-12-24
(Gateway 5b133f6, CAN-Simulator 87f8a2c, SPEEDO d5f2b08, DashControl
5b6cdb3). Only documentation changed after the tag. The tested firmware,
local configurations and CAN contracts remain unchanged. No new hardware
test or flash. The next development phase is 0.9.0. Carry forward the
CAN2 zero-header investigation and repeat the endurance test on soldered
hardware. Keep the tagged bench baseline available for comparison.

## 2026-12-24 - Four-device integration baseline

Local tag bench-integration-2026-12-24. Pre-baseline source revisions:
Gateway feature/v0.8.2 3916384, CAN-Simulator feature/v0.8.2 78d2395,
SPEEDO feature/speedo-dash-control 683cabf, DashControl feature/dash-control-can
d49900f plus the tested panel, touch and CAN changes. See Gateway
docs/BENCH_INTEGRATION_2026-12-24.md for flags, wiring and image hashes.
All four host suites passed with Zig. The combined test passed using
temporary peer source copies and a single byte-identical dash_can.h.
Shared telemetry and page headers and their dashboard contracts match.
Local IDF 5.5.6 images passed checksum and validation hash checks.
No rebuild, flash or new traffic in this review. Archive includes effective
build configs separately from Git. Retest the 13 excess raw CAN2 counts
on soldered hardware. Breadboard contact issues remain unconfirmed.

## 2026-12-24 - Segmented simulated endurance and page control

Gateway 0.8.2 COM12 and simulator 0.8.2 COM13 on isolated CAN2.
SPEEDO 683cabf COM8 and DashControl on isolated CAN1. Both 500 kbps.
15 individually started 120 s Gateway bench sessions with gaps, 30 min
cumulative. All deadline stops restored listen-only ESP_OK. No auto re-arm.
Simulator drive target 180 slots/s, about 167/s before suppression.
Estimated CAN2 utilization 3.7-4.5% before suppression and CAN1 0.6-0.8%
at 111-135 bits/frame. Each dropout suppressed group 31 after 3 s
and included a separate ~7 s simulator stop and restart. SPEEDO showed
F -> C -> F in all three, then 0 after every session. Sampled status
does not establish exact expiry latency, physical rendering or FPS.

Simulator attempts = submissions = TX successes = 298305. No failures
or rejections. CAN2 nine expected group counters total 308310 including
10005 prior cruise frames. Raw RX increased 298318, 13 extra. Final
zero_checks=zero_pending=13, zero_rejected=0. Counts correlate, cause
unconfirmed. No new suspect reads, SPI errors, overflow or queue drops.
Investigate ID 0/DLC 0 reads with independent capture before changing
MCP validation. No claim of exact raw CAN2 agreement.

Gateway CAN1 TX successes and SPEEDO accepted totals both 49865
(35571 dynamics, 7149 trip, 7145 odometer). No new malformed, duplicate,
jump or flush counts. Seven alternating page changes seq 6-12 during
session 15. Gateway CAN1 RX rose 14 to 21. COM9 left closed.
Simulator stopped, pending=0, drive/cruise restored. Gateway TX inactive.
No firmware or persistent settings changed. Isolated simulation only.

| Run | Scenario | Simulator TX | CAN2 raw | Gateway TX | SPEEDO accepted |
|---:|---|---:|---:|---:|---:|
| 1 | idle | 20540 | 20540 | 3323 | 3323 |
| 2 | accel | 20538 | 20540 | 3324 | 3324 |
| 3 | cruise | 20538 | 20539 | 3324 | 3324 |
| 4 | shift | 20538 | 20538 | 3321 | 3321 |
| 5 | dropout | 17284 | 17284 | 3329 | 3329 |
| 6 | idle | 20540 | 20540 | 3324 | 3324 |
| 7 | accel | 20538 | 20539 | 3322 | 3322 |
| 8 | cruise | 20539 | 20539 | 3324 | 3324 |
| 9 | shift | 20536 | 20537 | 3325 | 3325 |
| 10 | dropout | 17282 | 17282 | 3329 | 3329 |
| 11 | idle | 20537 | 20538 | 3321 | 3321 |
| 12 | accel | 20539 | 20542 | 3323 | 3323 |
| 13 | cruise | 20537 | 20538 | 3321 | 3321 |
| 14 | shift | 20537 | 20539 | 3324 | 3324 |
| 15 | dropout | 17282 | 17283 | 3331 | 3331 |

## 2026-12-24 - Isolated simulated cruise and page switching

COM13 simulator 0.8.2 drive/cruise on CAN2, COM12 Gateway 0.8.2,
COM8 SPEEDO 683cabf and DashControl on separate CAN1, both 500 kbps.
Source stopped at 60.03 s. Target 180 slots/s, achieved ~167 frames/s.
10005 attempts, submissions and TX successes, 0 failed/rejected. CAN2
received 10005 with no new suspect reads, overflow or SPI errors.
Approximate utilization at 111-135 bits/frame: CAN2 3.7-4.5%, CAN1
0.6-0.8% at ~28 frames/s. CAN1 Gateway submitted and completed 1797,
0 failed/rejected. SPEEDO accepted 1282 dynamics + 258 trip + 257 odo,
0 malformed, duplicates or jumps. Six page changes seq 0..5, four during
cruise and two after dynamics expired. Validity F -> C -> 0. Status
sampling does not prove exact expiry latency or displayed values.
Simulator stopped, pending=0. Gateway stop/listen-only ESP_OK, TX inactive.
No COM9 reopen, firmware changes or vehicle validation. Simulator left
in stopped drive/cruise profile.
Owner confirmed speed, vacuum and needle movement looked correct during
simulated cruise. Visual check only. No independent calibration or FPS measurement.

## 2026-12-24 - DashControl page switching verified after wiring correction

Owner found reversed DashControl TX/RX, corrected wiring and confirmed
control works. No firmware change. On the isolated bench COM9 logged
local TX success for sequences 6 through 10. COM8 applied all five in
order: VAC/BOOST, ROAD, VAC/BOOST, ROAD, VAC/BOOST. Gateway COM12 CAN1
frame count rose from 0 to 5 with zero bus errors. DashControl cumulative
bus_errors=7 and tx_failed=6 stayed unchanged across those successes.
TEC fell to 171, still error passive. Verify recovery on a fresh boot
with DashControl CAN disconnected through startup before longer testing.
This test covered page control without live telemetry.

## 2026-12-24 - Isolated page TX failure confirmed

Synchronized COM9/12/8 capture. DashControl started running with zero
errors. Five alternating page submissions seq 0..4 all failed locally.
First alert 0x1700 included error-passive, then 0x600 bus error + TX
failure. TEC 136 to 168, REC 0, bus_errors 6, tx_failed 5. No success
or bus-off alert in this sample. Gateway CAN1 TX off, zero frames and
zero bus errors. No SPEEDO page change logged. Owner confirmed ROAD.
Check DashControl TXD/CTX and RXD/CRX routing, transceiver supply,
ground and enable, then CAN pair and termination before further tests.
No specific wiring fault established. Prior offline cause unconfirmed.

## 2026-12-24 - CAN offline diagnostics

Owner saw CAN OFFLINE after earlier failed page test. Exact cause unknown.
Added TWAI state, TEC/REC, TX failures, bus errors, pending count, alerts
and status failure logging. No automatic retry, recovery or command changes.
Host tests passed including stopped, bus-off, recovering and status failure.
IDF 5.5.6 build passed with CAN bench, LCD 21 and CST820 on. Isolated COM9
app flash verified 1835FE3F9E037A3F7B8044467C8BFA05F88F4040DD5A8B2FE381DA4A8FA68E87.
LCD and touch initialized. 123 s three-port capture showed running and
zero error counters but no touches or submissions. No loaded test result.
COM9 uptime appeared to restart between monitor sessions. Keep CAN isolated
when opening monitor and through boot. Reconnect after UI startup and
capture page requests while monitoring. Local success does not prove delivery.

## 2026-12-24 - Isolated CAN1 three-board page test

Owner confirmed shared bus. During 103 s of simultaneous monitoring,
DashControl COM9 submitted ROAD seq 13, BOOST 14 and ROAD 15.
Further touches had no logged submission. Gateway COM12 TX inactive,
CAN1 listen-only 500 kbps, frames and bus errors zero at all 11 checks
through 100 s. SPEEDO COM8 logged no page change. Owner confirmed no visible change.
Submission does not prove transmission. Check DashControl TWAI state,
TX failures, TXD/RXD routing and transceiver before changing protocol.

## 2026-12-24 - Page test visual confirmation

Owner confirmed SPEEDO remained on ROAD throughout the alternating requests.
DashControl transceiver powered and USB-UART unplugged per owner.
COM12 Gateway 0.8.2 subsequently reported CAN1 500 kbps, TX inactive,
frames=0 and bus_errors=0. No synchronized capture in the original test.
Verify shared bus connection and correlate COM9 submissions with CAN1 RX
and COM8 page changes before assigning the fault to either endpoint.

## 2026-12-24 - Isolated page switching test

100 s passive serial capture. COM9 reported taps and eight alternating
ROAD / VAC-BOOST requests, sequences 5 through 12. COM8 continued status
every 5 s, flush=1 and no page-applied logs. No telemetry expected.
Shared command headers identical. SPEEDO image contains page-change log.
Submission does not prove bus delivery. Repeated current pages and invalid
0x510 frames produce no change log. No independent CAN capture.
Check transceiver wiring and observe 0x510 with a passive monitor next.

## 2026-12-24 - Waveshare 2.1-inch LCD profile on COM9

DASH_CONTROL_LCD_21=ON selects the 2.1-inch ST7701 table, reset and
chip-select sequencing and vertical timing. Default OFF retains prior LCD.
Compared all 214 operations in st7701_21.inc with Waveshare ESP-IDF demo.
No GPIO changes. Host tests passed. ESP-IDF 5.5.6 build passed with
DASH_CONTROL_CST820 and DASH_CONTROL_CAN_BENCH ON, native USB console.
App-only flash verified, SHA256
647E5F83BCFC55B4DF2531546AC737C141F7AD621084FC49150F178D881F8AAD.
Boot log confirmed 2.1 profile, RGB init, CST820 B7 and TWAI ESP_OK.
No polling errors logged over 15 seconds. CAN disconnected.
Owner confirmed UI visible and local menu taps working on this build.
No tap coordinates captured during serial monitoring. Full-screen touch
alignment and end-to-end SPEEDO page control remain unverified.

## 2026-12-24 - Backlit blank screen after CST820 build

Owner confirms backlight glows but no UI. Compared LCD_Driver/ST7701S.c
with ESP-IDF sources in the Waveshare ESP32-S3-Touch-LCD-2.1-Demo.zip.
GPIO definitions match. Repository selects a 2.8-inch command table.
Vendor 2.1-inch table differs, including sleep-out wait 480 ms vs 120 ms,
chip select/reset sequence, vertical back porch 8 vs 18 and pulse 3 vs 2.
Possible panel initialization mismatch. No visual proof of cause.
Next test is an isolated 2.1-inch profile with CAN disconnected.

## 2026-12-24 - CST820 bench adapter

Use -D DASH_CONTROL_CST820=ON for the COM9 board. Default OFF keeps
GT911. New adapter uses the shared LVGL interface and existing EXIO2 reset.
Accept only ID B7 at 0x15 and one in-range point. Assume native orientation.
First build had periodic polling failures. Disabling controller auto sleep
at runtime (FE=01) eliminated logged polling failures over 15 s after reset.
Host suite including point decoding passed. ESP-IDF 5.5.6 build with
DASH_CONTROL_CAN_BENCH=ON and native USB console passed. COM9 app verified
B11E394E2B2EA9F009C587E558E7E43736832BD66C6B1527DBD6C076072CDE88.
CST820 ID B7 and CAN init OK. CAN disconnected. Check physical display,
tap alignment and long idle recovery before testing remote page control.

## 2026-12-24 - Isolated DashControl COM9 diagnosis

On feature/dash-control-can d49900f, ESP-IDF 5.5.6 ESP32-S3,
DASH_CONTROL_CAN_BENCH=ON with a separate USB Serial/JTAG sdkconfig.
CAN disconnected. TWAI failed interrupt allocation with ESP_ERR_NOT_FOUND.
Allowed low/medium C interrupts and extended the host stub and test.
Host startup, callbacks and CAN tests passed. App hash verified on flash.
COM9 boot reported 500 kbps GPIO43/44 ESP_OK after the change.
No physical CAN traffic test. SPEEDO still needs a page-enabled build.

Owner reported previously working Waveshare ESP32-S3-Touch-LCD-2.1
and blank/abnormal display after flash. GT911 did not respond at 0x5D
or 0x14. Temporary probe read B7 98 03 FF at 0x15 from register A7,
consistent with CST820. 201 I2C read errors in seven seconds with GT911.
Probe removed from source. Verify panel variant, UI and touch separately.
Keep CAN isolated at boot and during flash. No GPIO or LCD driver changes.

## 2026-12-23 · DASH CONTROL / SPEEDO CAN page bench

Branch: feature/dash-control-can from cffae0f (cleanup).
New shared contract docs/DASH_PAGE_CAN.md; original CAN1 telemetry unchanged.
Opt-in bench only, ID 0x510 marker/version/target/page/reserved validation,
absolute ROAD and VAC/BOOST. No TCU, ECU, remote brightness or other
gauge commands; no changes to accounting, partition tables or flash config.
Dash Control uses NO_ACK single-shot nonblocking requests only on user
actions; no startup TX; label indicates unconfirmed submissions. Defaults
requests ROAD and opens SPEEDO submenu. SPEEDO remains listen-only, fixed
ROAD startup and remote selection with extra flag; normal demo and standalone
CAN rotation retained. On receiver queue discontinuity/fault, reset ROAD.
Waveshare 2.1 UART pins 43/44 verified in published schematic and interface
mapping; USB-UART mux requires native USB and primary USB Serial/JTAG console.
Disconnect Dash Control CAN at its boot/flash due to boot UART activity.
Actual board revision, mux, bus signals and SDK build not verified.
Host regression passed for both repositories: default startup/actions/demo,
new bench callbacks/sender frames/failure cases, page parser malformed
frames/queue reset, telemetry and existing cross-repo encoder/decoder tests.
Host stubs do not validate firmware linkage or display appearance. ESP-IDF
not available, no build/flash/touch/FPS or physical CAN traffic. Main untouched.
See docs/DASH_PAGE_CAN.md for exact flags, wiring and bench checklist.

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
