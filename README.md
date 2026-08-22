# Bruce Gas Sensor — M5Stack CPlus2 + Unit MQ
<p align="center">
  <img src="media/gas-sensor-cplus2.jpeg" alt="Bruce Gas Sensor on M5Stack CPlus2" width="600">
</p>

<p align="center">
  <a href="https://github.com/mvdemakov-lab/Bruce-Gas-Sensor/releases/latest/download/Bruce-m5stack-cplus2.bin">
    <img src="https://img.shields.io/badge/Download-Firmware-brightgreen?style=for-the-badge" alt="Download Firmware">
  </a>
  <a href="https://github.com/mvdemakov-lab/Bruce-Gas-Sensor/releases">
    <img src="https://img.shields.io/badge/Releases-GitHub-blue?style=for-the-badge" alt="GitHub Releases">
  </a>
</p>


<p align="center">

**Gas sensor interface for M5Stack CPlus2 based on Bruce firmware**

A dedicated gas monitoring screen for **M5Stack CPlus2** with **M5Stack Unit MQ**.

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
* clean, compact interface designed specifically for the CPlus2 display.

The current implementation uses the CPlus2 Grove/I²C connection with:

```text
SDA = GPIO32
SCL = GPIO33
I²C = 400 kHz
```

The Unit MQ is initialized through the M5Stack Unit MQ library.

---

## 📟 Hardware

### Required

| Device          | Required |
| --------------- | -------- |
| M5Stack CPlus2  | ✅        |
| M5Stack Unit MQ | ✅        |
| Grove cable     | ✅        |
| USB-C cable     | ✅        |

The project is currently configured and tested for:

**M5Stack CPlus2 + M5Stack Unit MQ**

---

## 🖥️ Gas Sensor screen

The interface is designed around the CPlus2's **240 × 135** display.

The screen contains:

* status header;
* large sensor state indicator;
* ADC / voltage / temperature information;
* baseline and deviation information;
* A/B button controls.

The current UI uses three primary states:

### 🟢 NORMAL

The measured ADC value is below the warning threshold.

### 🟡 WARNING

The measured value has reached the warning range.

### 🔴 GAS ALARM

The measured value has reached the alarm threshold and remained there long enough to confirm the alarm.

The alarm is intentionally not triggered immediately when the threshold is crossed. The current implementation requires the alarm-level reading to remain present for **5 seconds**.

---

## 🚨 Gas thresholds

The current firmware uses the following ADC thresholds:

```text
BASELINE_ADC = 27
WARNING_ADC  = 36
ALARM_ADC    = 41
```

Current behavior:

```text
ADC < 36
    ↓
NORMAL

36 ≤ ADC < 41
    ↓
WARNING

ADC ≥ 41
    ↓
WARNING for 5 seconds
    ↓
GAS ALARM
```

The threshold values are currently fixed in the source code and are intended as the initial configuration for this project.

> **Important:** These values should not be interpreted as calibrated gas concentration values such as ppm. They are firmware thresholds for the Unit MQ sensor's ADC output.

---

## 🔥 Sensor warm-up

When the Unit MQ is connected, the firmware first initializes the sensor and enables continuous heating.

The screen then displays:

```text
SENSOR READY

Heating sensor...
Please wait
```

The firmware waits for a short startup period before beginning normal measurements.

This startup delay is intended to prevent the sensor from immediately producing an alarm while entering the screen.

> **Important:** The startup delay in this project is **not a replacement for the full warm-up period recommended for the particular MQ sensor**. MQ sensors can require substantially longer stabilization periods, especially after being powered off for a long time.

---

## 🔊 Alarm sounds

The sensor has two audible warning levels.

### WARNING

A short warning tone is played approximately every 2 seconds.

### GAS ALARM

A faster, higher-pitched alarm is generated when the alarm state is confirmed.

The alarm can be muted using the **A / UP** button while the sensor is in the alarm state.

Returning to the normal state re-arms the alarm sound.

---

## 🎮 Controls

| Button         | Function                |
| -------------- | ----------------------- |
| **A / UP**     | Mute / unmute alarm     |
| **B / SELECT** | Leave Gas Sensor screen |
| **ESC**        | Leave Gas Sensor screen |

The sensor screen continuously checks for the back/exit buttons while communicating with the Unit MQ.

---

# 🛠️ Building the firmware

## Requirements

You will need:

* Windows / Linux / macOS;
* Visual Studio Code;
* PlatformIO;
* M5Stack CPlus2;
* Unit MQ.

### Recommended setup

## ⚡ Installation

### Option 1 — Flash the pre-built firmware

The easiest way to get started is to use the pre-built firmware from the latest release.

1. Download **`Bruce-m5stack-cplus2.bin`** using the **Download Firmware** button above.
2. Connect the **M5Stack CPlus2** to your computer using USB.
3. Put the device into bootloader mode if required.
4. Flash the firmware to the device.

You can use **esptool** from a terminal:

```powershell
esptool --chip esp32 --port COM3 --baud 921600 write-flash 0x0 Bruce-m5stack-cplus2.bin
```

Replace `COM3` with the actual COM port assigned to your M5Stack.

If `esptool` is not available as a system command, you can also use the PlatformIO environment or the bundled `esptool` package.

### Option 2 — Build from source

Clone this repository:

```bash
git clone https://github.com/mvdemakov-lab/Bruce-Gas-Sensor.git
cd Bruce-Gas-Sensor
```

Open the project in **VS Code with PlatformIO** and build the `m5stack-cplus2` environment.

The resulting firmware can then be uploaded directly to the M5Stack CPlus2.

---

## 🔥 Unit MQ warm-up

The **M5Stack Unit MQ** gas sensor requires a warm-up period before measurements become stable.

After connecting the sensor, the firmware displays a warm-up screen while the sensor heater is running.

Do not treat the first readings as reliable measurements.

The exact warm-up time depends on the sensor, environment and previous operating state.

For best results:

* allow the sensor to warm up before evaluating readings;
* keep environmental conditions reasonably stable;
* allow additional time after powering the sensor on if accurate relative measurements are important;
* use the baseline and deviation values shown by the firmware as relative indicators rather than calibrated gas concentration values.

> **Important:** This project is intended for experimentation and monitoring. It is **not a certified gas detection or safety device**.


Install:

**Visual Studio Code**

https://code.visualstudio.com/

Then install the **PlatformIO IDE** extension.

---

## 📂 Clone the repository

```bash
git clone https://github.com/mvdemakov-lab/Bruce-Gas-Sensor.git
cd Bruce-Gas-Sensor
```

Open the project directory in Visual Studio Code.

---

## ⚙️ Select the CPlus2 environment

The PlatformIO environment used by this project is:

```text
m5stack-cplus2
```

Build it with:

```bash
pio run -e m5stack-cplus2
```

If `pio` is not available as a standalone PowerShell command, use the PlatformIO terminal inside Visual Studio Code or run the PlatformIO task from the IDE.

---

# ⚡ Flashing the M5Stack CPlus2

Connect the CPlus2 to your computer using USB-C.

Check Windows Device Manager for the USB serial device.

Depending on the USB-UART chip and driver, it may appear as something similar to:

```text
USB-Enhanced-SERIAL CH9102 (COM3)
```

Then upload the firmware using PlatformIO.

The firmware binary is generated as:

```text
.pio/build/m5stack-cplus2/firmware.bin
```

The project also generates a combined factory image:

```text
Bruce-m5stack-cplus2.bin
```

---

# 🔌 Connecting Unit MQ

Connect the Unit MQ to the CPlus2 Grove/I²C interface.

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

and uses the Unit MQ I²C base address provided by the M5Stack Unit MQ library.

---

# 📊 What the sensor screen displays

The interface displays the following sensor information:

### ADC

Raw 12-bit MQ sensor reading.

### mV

Sensor voltage reported by the Unit MQ.

### TEMP

Temperature measured using the Unit MQ NTC.

### BASELINE

Configured reference ADC value.

### DEVIATION

Percentage difference between the current ADC reading and the configured baseline.

---

# ⚠️ Important safety information

**This project is not a certified gas detector.**

It should **not** be used as:

* a life-safety device;
* a certified gas alarm;
* an industrial gas monitoring system;
* a replacement for a certified household gas detector;
* a replacement for professional gas detection equipment.

MQ-type sensors are affected by environmental conditions, temperature, humidity, sensor aging, previous exposure and warm-up time.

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

### Current status

**Working / tested**

* [x] M5Stack CPlus2 support
* [x] Unit MQ communication
* [x] Sensor initialization
* [x] Continuous sensor heating
* [x] Warm-up screen
* [x] Real-time ADC readings
* [x] Voltage display
* [x] Temperature display
* [x] Baseline / deviation display
* [x] NORMAL state
* [x] WARNING state
* [x] GAS ALARM state
* [x] Alarm confirmation delay
* [x] Audible warning
* [x] Alarm mute
* [x] Back/exit controls
* [x] CPlus2-oriented UI

---

# 🚀 Future improvements

Possible future improvements include:

* configurable gas thresholds;
* configurable warm-up time;
* sensor calibration screen;
* storing calibration data;
* selectable MQ sensor profiles;
* historical readings;
* graph of ADC values;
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
* support additional M5Stack hardware;

feel free to open an issue or pull request.

---

# 📜 License

This project is based on the Bruce firmware project.

Please see:

```text
LICENSE
THIRD_PARTY.md
```

for licensing and third-party component information.

---

# ⭐ Project

GitHub:

https://github.com/mvdemakov-lab/Bruce-Gas-Sensor

If this project is useful to you, consider giving it a ⭐ on GitHub.

---

<p align="center">

**M5Stack CPlus2 · Unit MQ · Bruce**

</p>
