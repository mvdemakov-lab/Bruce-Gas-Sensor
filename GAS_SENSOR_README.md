# Bruce 1.16.1 + MQ-5 Gas Sensor for M5StickC PLUS2

This is the Bruce 1.16.1 source tree prepared as a starting point for integrating
the M5Stack Unit MQ gas sensor.

## Added application

Main menu:
- Gas Sensor

Hardware:
- M5StickC PLUS2
- M5Stack Unit MQ (SKU U199)
- Grove I2C: SDA GPIO32, SCL GPIO33

## Tested prototype thresholds

These are the values validated with the standalone prototype:

- BASELINE_ADC = 27
- WARNING_ADC = 36
- ALARM_ADC = 41
- ALARM_CONFIRM_MS = 5000

Behavior:
- Green = NORMAL
- Yellow = WARNING + periodic beep
- Red = GAS ALARM + siren
- A / UP button = mute/unmute alarm
- B / SELECT button = back
- Esc = back
- Full screen is repainted only when the alarm state changes; the data region
  is updated in place to avoid the flicker seen in the standalone prototype.

## PlatformIO

The project already contains the official Bruce `m5stack-cplus2` environment.

Build:

    pio run -e m5stack-cplus2

Build the firmware image:

    pio run -e m5stack-cplus2 -t build-firmware

The Unit MQ dependency is pinned to the official M5Stack `M5Unit-MQ` 1.0.0 tag.

## Important

This is an integration starting point, not a certified gas alarm. MQ-5/Unit MQ
readings require warm-up and calibration and should not be the sole safety device
for natural-gas protection.
