# 🦯 Smart Blind Stick

A walking stick that **warns a visually impaired user about obstacles by vibrating**, and shares its location
over Wi-Fi so a caregiver can follow it on a web page. Built with an Arduino Uno, an ultrasonic sensor, a GPS
module and an ESP8266.

<p align="center">
  <img src="docs/blind-stick.jpg" alt="The finished stick, with the ultrasonic sensor near the base and the electronics case below the handle" height="460"/>
  <img src="docs/electronics-case.jpg" alt="Close-up of the electronics case with the GPS antenna on top" height="460"/>
</p>
<p align="center"><sub>The finished stick, and the electronics case with the GPS antenna on top</sub></p>

## How it works

```mermaid
flowchart LR
    US["Ultrasonic sensor<br/>near the base"] --> UNO["Arduino Uno"]
    UNO --> VM["Coin vibration<br/>motor"]
    GPS["NEO-6M GPS"] --> ESP["ESP8266<br/>NodeMCU"]
    ESP -- "Wi-Fi" --> WEB["Live location<br/>on a web page"]
```

The sensor sits a little above the base of the stick. The closer the obstacle, the stronger the vibration:

| Distance to obstacle | Vibration |
|---|---|
| 50 to 100 cm | Low intensity, high frequency |
| 30 to 50 cm | Medium intensity, medium frequency |
| Under 30 cm | High intensity, low frequency |

Vibration was chosen over a buzzer because it is silent.

## Circuit

<p align="center">
  <img src="hardware/circuit.png" alt="Arduino Uno wired to an HC-SR04 ultrasonic sensor, a vibration motor and a 9 V battery" width="640"/>
</p>

| From | To |
|---|---|
| HC-SR04 TRIG | Uno D8 |
| HC-SR04 ECHO | Uno D9 |
| HC-SR04 VCC, GND | Uno 5V, GND |
| Vibration motor | Uno D10 (PWM), GND |
| NEO-6M TX | NodeMCU D6 |
| NEO-6M RX | NodeMCU D7 |
| NEO-6M VCC, GND | NodeMCU 3.3V, GND |

## Firmware

| Sketch | Board | What it does |
|---|---|---|
| [`obstacle_alert`](firmware/obstacle_alert/) | Arduino Uno | Measures the distance about 16 times a second, ignores single bad echoes and pulses the motor using the table above |
| [`gps_tracker`](firmware/gps_tracker/) | ESP8266 NodeMCU | Reads the GPS, rejects damaged or no-fix data, and shows the location on a web page with a Google Maps link |

To use the tracker, put your Wi-Fi name and password at the top of `gps_tracker.ino`, upload it, and open the
address it prints in the serial monitor (115200 baud) from a phone on the same Wi-Fi.

> **Status:** the Uno sketch compiles and the distance and GPS logic passes
> [`logic_test.cpp`](firmware/test/logic_test.cpp). This version has not been tested on the stick yet.

## 3D-printed case

The case holds the Arduino, GPS and Wi-Fi modules together. It was designed in Tinkercad, sliced in Creality
Slicer and printed in the college Idea Lab.

<p align="center">
  <img src="hardware/case-3d.png" alt="Tinkercad model of the case and its lid" width="640"/>
</p>

## Parts

| Part | Cost (₹) |
|---|---|
| Arduino Uno | 450 |
| ESP8266 NodeMCU | 400 |
| NEO-6M GPS module | 500 |
| Ultrasonic sensor (HC-SR04) | 139 |
| Coin vibration motor | 30 |

Powered by a 9 V battery.

## Known limits

- The GPS does not always get a location.
- Data transfer between the GPS and the Wi-Fi module is not always smooth.
- The battery is not rechargeable, and the stick is heavier than a normal cane.
- The motor runs straight from an Arduino pin. A transistor driver would be safer for the pin.

This is a student prototype, not a certified mobility aid.

## Team

Gokul Sooraj, Harikrishnan V, Harinand K and Joshua Joseph. First-year Idea Lab project, TKM College of
Engineering, Kollam, 2024–25.
