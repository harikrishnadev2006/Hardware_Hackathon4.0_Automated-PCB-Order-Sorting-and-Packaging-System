# Onboard LED blink

ESP32-S3 GPIO LED firmware. GPIO 21 comes from the selected GLYPH board record; active-high polarity was supplied by the user and has not been physically validated.

## Behavior

Start inactive, wait 500 ms, then alternate ON/OFF every 500 ms (one-second full cycle). The existing ESP-IDF application task sleeps with FreeRTOS delay-until; other tasks remain schedulable. Missed deadlines restart the interval without catch-up bursts. GPIO errors stop blinking and attempt an inactive output.

## Files

- `configs/app_config.h`: raw LED pin and interval in milliseconds.
- `bsp/board.h`: dedicated board configuration, named pin and active level.
- `platforms/esp32/led_blink.c`: GPIO ownership, error handling and scheduling.
- `app/app.c`: application orchestration only.

## Build and validation

Build with the FirmGen Build action for ESP32-S3; use Build, flash & monitor when the device is available. Do not assign native USB GPIO 19/20 to peripherals.

Expected serial output: `BLINK_START gpio=21 active=1 interval_ms=500 initial=OFF`, followed by alternating `LED command=ON/OFF` lines. These record GPIO API commands, not physical light measurements. Confirm the onboard LED visually and measure GPIO 21 transitions with a logic analyzer for independent timing evidence.

Validation cases pending: initial inactive state; alternating 500 ms commands; active-high and active-low mapping; missed deadlines without bursts; scheduler tick rollover; GPIO setup/write failures and inactive recovery. Host tests have not run.

Hardware subsequently detected on COM6: ESP32-S3, 4 MB flash and 2 MB embedded PSRAM, differing from the selected board record. User approved 4 MB flash with PSRAM disabled and retaining GPIO 21 active-high. Build and flash succeeded. Fresh startup identified onboard_led_blink, ELF SHA256 prefix 073e01868. The 10-second capture showed BLINK_START at 237 ms and alternating ON/OFF commands at 737, 1237, 1737 ms and subsequent 500 ms intervals through 9737 ms, without detected runtime faults. Evidence: observation:93050e88-16b6-4544-b3d7-d7b9f2c93e0b. This establishes software command scheduling. The user subsequently confirmed that the onboard LED visibly blinks. Independent electrical timing measurement remains unperformed; the 500 ms timing evidence comes from serial timestamps, not a logic analyzer.
