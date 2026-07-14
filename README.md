# IoT Security System using ESP32

## Wokwi Link
https://wokwi.com/projects/469521191593210881

## Overview

This project is an IoT-based Intruder Detection System developed using ESP32. It detects motion using a PIR sensor and immediately activates a visual and audio alarm. An MQTT alert is also sent to notify the user remotely.

## Features

- Motion detection using PIR sensor
- OLED status display
- LED alarm indicator
- Buzzer alarm
- MQTT-based real-time alerts
- ESP32 Wi-Fi connectivity

## Components Used

- ESP32
- PIR Motion Sensor
- SSD1306 OLED Display
- LED
- 220Ω Resistor
- Buzzer

## Working

1. ESP32 connects to Wi-Fi.
2. PIR sensor continuously monitors motion.
3. When motion is detected:
   - OLED displays **INTRUDER DETECTED**
   - LED turns ON.
   - Buzzer sounds.
   - MQTT publishes **MOTION_DETECTED**.
4. When no motion is detected:
   - OLED displays **SYSTEM SAFE**
   - LED and buzzer remain OFF.

## MQTT Configuration

Broker

```
broker.hivemq.com
```

Topic

```
arman/security
```

## Simulation

- Wokwi Simulator
- HiveMQ MQTT Broker

## Future Scope

- Add ESP32-CAM for image capture.
- Send notifications to a mobile application.
- Store event logs in the cloud.
- Integrate email/SMS alerts.

## Author

Arman Reza
