This repository contains a complete Internet of Things (IoT) system focused on remotely controlling an LED using an ESP32.

The project is divided into three main components:
- SwiftUI Applications: User interfaces built with SwiftUI that allow users to turn the LED on and off remotely via MQTT communication.
- ESP-IDF Firmware: Low-level implementation running on the ESP32, responsible for connecting to Wi-Fi, subscribing to MQTT topics, and handling the LED control logic.
- MQTT Server: A broker that manages message exchange between the SwiftUI clients and the ESP32 device.
The architecture follows a publish/subscribe model, enabling a decoupled system that is scalable and easy to extend with additional devices or clients.

This project can serve as a foundation for home automation, IoT systems, and embedded device communication.