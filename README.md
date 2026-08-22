# Bruce Gas Sensor — M5Stack CPlus2 + Unit MQ

**Gas sensor interface for M5Stack CPlus2 based on Bruce firmware.**

A dedicated gas monitoring interface for **M5Stack CPlus2** with **M5Stack Unit MQ**.

<p align="center">
  <img src="media/gas-sensor-cplus2.jpeg" alt="Bruce Gas Sensor — M5Stack CPlus2 + Unit MQ" width="700">
</p>

<p align="center">
  <a href="https://github.com/mvdemakov-lab/Bruce-Gas-Sensor/releases/latest">
    <img src="https://img.shields.io/github/v/release/mvdemakov-lab/Bruce-Gas-Sensor?label=Latest%20Release" alt="Latest Release">
  </a>
  <a href="https://github.com/mvdemakov-lab/Bruce-Gas-Sensor">
    <img src="https://img.shields.io/github/stars/mvdemakov-lab/Bruce-Gas-Sensor?style=flat" alt="GitHub Stars">
  </a>
  <a href="https://github.com/mvdemakov-lab/Bruce-Gas-Sensor/blob/main/LICENSE">
    <img src="https://img.shields.io/github/license/mvdemakov-lab/Bruce-Gas-Sensor" alt="License">
  </a>
</p>

---

## 🧪 What is this?

**Bruce Gas Sensor** adds a dedicated gas monitoring interface to the Bruce firmware for:

- **M5Stack CPlus2**
- **M5Stack Unit MQ**

The sensor screen provides:

- real-time MQ sensor ADC value;
- sensor voltage;
- sensor temperature;
- baseline value;
- deviation from baseline;
- three gas-level states;
- visual warning indication;
- audible warning/alarm;
- sensor warm-up screen;
- alarm mute control;
- compact UI optimized for the CPlus2 display.

The current implementation uses the CPlus2 Grove/I²C connection:

```text
SDA = GPIO32
SCL = GPIO33
I²C = 400 kHz
