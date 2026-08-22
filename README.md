# Bruce Gas Sensor — M5Stack CPlus2 + Unit MQ

**Gas sensor interface for M5Stack CPlus2 based on Bruce firmware.**

A dedicated gas monitoring interface for **M5Stack CPlus2** with **M5Stack Unit MQ**.

<p align="center">
  <img src="media/gas-sensor-cplus2.jpeg" alt="Bruce Gas Sensor — M5Stack CPlus2 and Unit MQ" width="600">
</p>

<p align="center">
  <a href="https://github.com/mvdemakov-lab/Bruce-Gas-Sensor/releases/latest">
    <img src="https://img.shields.io/badge/DOWNLOAD-FIRMWARE-brightgreen?style=for-the-badge" alt="Download Firmware">
  </a>
  <a href="https://github.com/mvdemakov-lab/Bruce-Gas-Sensor/releases">
    <img src="https://img.shields.io/badge/RELEASES-blue?style=for-the-badge" alt="Releases">
  </a>
  <a href="https://github.com/mvdemakov-lab/Bruce-Gas-Sensor">
    <img src="https://img.shields.io/badge/GITHUB-black?style=for-the-badge&logo=github" alt="GitHub">
  </a>
</p>

---

## 🧪 What is this?

**Bruce Gas Sensor** adds a dedicated gas monitoring interface to the Bruce firmware for the **M5Stack CPlus2** and **M5Stack Unit MQ**.

The sensor screen provides:

* real-time MQ sensor ADC value;
* sensor voltage;
* sensor temperature;
* baseline value;
* deviation from baseline;
* three gas-level states;
* visual warning indication;
* audible warning/alarm;
* sensor warm-up screen;
* mute control for the alarm;
* compact interface designed specifically for the CPlus2 display.

The current implementation uses the CPlus2 Grove/I²C connection:

```text
SDA = GPIO32
SCL = GPIO33
I²C = 400 kHz
```

The Unit MQ is initialized through the M5Stack Unit MQ library.

---

# 📟 Hardware

## Required

| Device          | Required |
| --------------- | :------: |
| M5Stack CPlus2  |     ✅    |
| M5Stack Unit MQ |     ✅    |
| Grove cable     |     ✅    |
| USB-C cable     |     ✅    |

The project is currently configured and tested for:

**M5Stack CPlus2 + M5Stack Unit MQ**

---

# 🖥️ Gas Sensor screen

The interface is designed around the CPlus2's **240 × 135** display.

The screen contains:

* status header;
* large sensor state indicator;
* ADC / voltage / temperature information;
* baseline and deviation information;
* A/B button controls.

The firmware uses three primary gas states.

## 🟢 NORMAL

The measured ADC value is below the warning threshold.

## 🟡 WARNING

The measured value has reached the warning range.

## 🔴 GAS ALARM

The measured value has reached the alarm threshold and remained there long enough to confirm the alarm.

The alarm is intentionally not triggered immediately when the threshold is crossed.

The current implementation requires the alarm-level reading to remain present for **5 seconds**.

---

# 🚨 Gas thresholds

The current firmware uses the following ADC thresholds:

```text
BASELINE_ADC = 27
WARNING_ADC  = 36
ALARM_ADC    = 41
```

Current behavior:

```text
ADC < 36
    │
    ▼
NORMAL


36 ≤ ADC < 41
    │
    ▼
WARNING


ADC ≥ 41
    │
    ▼
WARNING for 5 seconds
    │
    ▼
GAS ALARM
```

The threshold values are currently fixed in the source code and are intended as the initial configuration for this project.

> **Important:** These values should not be interpreted as calibrated gas concentration values such as ppm. They are firmware thresholds for the Unit MQ sensor's ADC output.

---

# 🔥 Sensor warm-up

When the Unit MQ is connected, the firmware initializes the sensor and enables continuous heating.

The screen displays:

```text
SENSOR READY

Heating sensor...
Please wait
```

The firmware waits for a startup period before beginning normal measurements.

This startup delay is intended to prevent the sensor from immediately producing an alarm while entering the sensor screen.

> **Important:** The startup delay in this project is **not a replacement for the full warm-up period recommended for the particular MQ sensor**.

MQ sensors can require substantially longer stabilization periods, especially after being powered off for a long time.

For reliable relative measurements, allow the sensor to warm up before evaluating readings.

---

# 🔊 Alarm sounds

The sensor has two audible warning levels.

## WARNING

A short warning tone is played approximately every 2 seconds.

## GAS ALARM

A faster, higher-pitched alarm is generated when the alarm state is confirmed.

The alarm can be muted using the **A / UP** button while the sensor is in the alarm state.

Returning to the normal state re-arms the alarm sound.

---

# 🎮 Controls

| Button         | Function                |
| -------------- | ----------------------- |
| **A / UP**     | Mute / unmute alarm     |
| **B / SELECT** | Leave Gas Sensor screen |
| **ESC**        | Leave Gas Sensor screen |

The sensor screen continuously checks for the back/exit buttons while communicating with the Unit MQ.

---

# ⚡ Installation

There are two ways to use this project.

## Option 1 — Flash the pre-built firmware

The easiest way to get started is to use the pre-built firmware from the latest GitHub release.

### 1. Download the firmware

Open:

https://github.com/mvdemakov-lab/Bruce-Gas-Sensor/releases/latest

Download:

```text
Bruce-m5stack-cplus2.bin
```

### 2. Connect the M5Stack CPlus2

Connect the CPlus2 to your computer using USB-C.

On Windows, the device may appear as:

```text
USB-Enhanced-SERIAL CH9102 (COM3)
```

The COM number may be different on your computer.

### 3. Flash the firmware

The combined firmware image is intended to be flashed at:

```text
0x0
```

For example, using `esptool`:

```text
esptool --chip esp32 --port COM3 --baud 921600 write-flash 0x0 Bruce-m5stack-cplus2.bin
```

Replace `COM3` with the actual COM port assigned to your M5Stack.

> **Note:** If `esptool` is not available as a system command, use the PlatformIO environment or the `esptool` package bundled with PlatformIO.

---

# 🛠️ Building from source

## Requirements

You will need:

* Windows, Linux or macOS;
* Visual Studio Code;
* PlatformIO;
* M5Stack CPlus2;
* M5Stack Unit MQ.

### Visual Studio Code

https://code.visualstudio.com/

Install the **PlatformIO IDE** extension in Visual Studio Code.

---

# 📂 Clone the repository

Clone the project:

```text
git clone https://github.com/mvdemakov-lab/Bruce-Gas-Sensor.git
cd Bruce-Gas-Sensor
```

Open the project directory in **Visual Studio Code**.

---

# ⚙️ Select the CPlus2 environment

The PlatformIO environment used by this project is:

```text
m5stack-cplus2
```

Build the project with:

```text
pio run -e m5stack-cplus2
```

If `pio` is not available as a standalone PowerShell command, use the PlatformIO terminal inside Visual Studio Code or run the PlatformIO build task from the IDE.

---

# 🔨 Build output

After a successful build, PlatformIO creates:

```text
.pio/build/m5stack-cplus2/firmware.bin
```

The project also creates a combined factory image:

```text
Bruce-m5stack-cplus2.bin
```

The combined image contains the bootloader, partition table and firmware and can be flashed at offset:

```text
0x0
```

---

# ⚡ Flashing with PlatformIO

The firmware can also be uploaded directly from Visual Studio Code using PlatformIO.

Connect the M5Stack CPlus2 via USB-C and make sure the correct COM port is selected.

Then use:

```text
PlatformIO → Upload
```

or:

```text
pio run -e m5stack-cplus2 -t upload
```

If the upload fails with an error such as:

```text
Could not open COM3
The port is busy or doesn't exist
```

check that:

* the correct COM port is selected;
* no serial monitor is currently using the port;
* another terminal application is not connected to the device;
* the USB cable supports data;
* the CH9102 driver is installed correctly.

---

# 🔌 Connecting Unit MQ

Connect the **M5Stack Unit MQ** to the CPlus2 Grove/I²C interface.

The firmware expects:

```text
Unit MQ
   │
   └── I²C
       ├── SDA → GPIO32
       └── SCL → GPIO33
```

The firmware initializes the I²C bus at:

```text
400 kHz
```

The Unit MQ I²C address is handled by the M5Stack Unit MQ library.

---

# 📊 What the sensor screen displays

## ADC

Raw 12-bit MQ sensor reading.

## mV

Sensor voltage reported by the Unit MQ.

## TEMP

Temperature measured using the Unit MQ NTC.

## BASELINE

Configured reference ADC value.

The current baseline is:

```text
27
```

## DEVIATION

Percentage difference between the current ADC reading and the configured baseline.

---

# 🧪 Unit MQ warm-up

The **M5Stack Unit MQ** gas sensor requires a warm-up period before measurements become stable.

After connecting the sensor, the firmware displays a warm-up screen while the sensor heater is running.

Do not treat the first readings as reliable measurements.

The exact warm-up time depends on:

* the sensor;
* environment;
* temperature;
* humidity;
* previous operating state;
* how long the sensor has been powered off.

For best results:

* allow the sensor to warm up before evaluating readings;
* keep environmental conditions reasonably stable;
* allow additional time after powering the sensor on;
* use the baseline and deviation values as relative indicators;
* do not interpret the ADC value directly as ppm.

---

# ⚠️ Important safety information

**This project is not a certified gas detector.**

It should **not** be used as:

* a life-safety device;
* a certified gas alarm;
* an industrial gas monitoring system;
* a replacement for a certified household gas detector;
* a replacement for professional gas detection equipment.

MQ-type sensors are affected by:

* temperature;
* humidity;
* environmental conditions;
* sensor aging;
* previous exposure;
* warm-up time;
* power conditions;
* sensor-to-sensor variation.

The values displayed by this project are intended for **experimental, educational and development purposes**.

For real-world safety applications, use an appropriate **certified gas detection system**.

---

# 🧰 Development

The Gas Sensor implementation is located in:

```text
src/core/menu_items/GasSensorMenu.cpp
```

The implementation contains:

* Unit MQ initialization;
* I²C configuration;
* sensor warm-up handling;
* gas-state classification;
* display rendering;
* alarm confirmation;
* audio warnings;
* button handling.

The sensor state machine is intentionally simple:

```text
                ┌───────────┐
                │  NORMAL   │
                └─────┬─────┘
                      │
                  ADC ≥ 36
                      │
                      ▼
                ┌───────────┐
                │  WARNING  │
                └─────┬─────┘
                      │
                  ADC ≥ 41
                      │
                 5 seconds
                      │
                      ▼
                ┌───────────┐
                │ GAS ALARM │
                └───────────┘
```

Returning below the warning threshold resets the alarm confirmation timer.

---

# 🧪 Project status

## Current status

**Working / tested:**

* ✅ M5Stack CPlus2 support
* ✅ Unit MQ communication
* ✅ Sensor initialization
* ✅ Continuous sensor heating
* ✅ Warm-up screen
* ✅ Real-time ADC readings
* ✅ Voltage display
* ✅ Temperature display
* ✅ Baseline / deviation display
* ✅ NORMAL state
* ✅ WARNING state
* ✅ GAS ALARM state
* ✅ Alarm confirmation delay
* ✅ Audible warning
* ✅ Alarm mute
* ✅ Back/exit controls
* ✅ CPlus2-oriented UI

The project has been tested on:

**M5Stack CPlus2 + M5Stack Unit MQ**

---

# 🚀 Future improvements

Possible future improvements include:

* configurable gas thresholds;
* configurable warm-up time;
* sensor calibration screen;
* storing calibration data;
* selectable MQ sensor profiles;
* historical readings;
* ADC graph;
* maximum/minimum readings;
* adjustable alarm sound;
* additional M5Stack devices;
* additional Unit MQ sensor types.

Pull requests and improvements are welcome.

---

# 🤝 Contributing

If you have a better way to:

* calibrate the sensor;
* reduce false alarms;
* improve the UI;
* improve the warm-up process;
* improve sensor stability;
* support additional M5Stack hardware;

feel free to open an issue or pull request.

Issues, testing reports and hardware feedback are also welcome.

---

# 📜 License

This project is based on the **Bruce firmware project**.

Please see:

```text
LICENSE
THIRD_PARTY.md
```

for licensing information and third-party component information.

---

# ⭐ Project

GitHub repository:

https://github.com/mvdemakov-lab/Bruce-Gas-Sensor

If this project is useful to you, consider giving it a ⭐ on GitHub.

---

<p align="center">

**M5Stack CPlus2 · Unit MQ · Bruce**

</p>
