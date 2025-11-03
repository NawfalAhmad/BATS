🚌 BATS: Bus Attendance and Tracking System

BATS is an advanced, college-focused system for real-time bus attendance tracking and live location monitoring. Designed to enhance student safety and streamline attendance management, this project integrates hardware IoT devices with a robust backend, ensuring efficiency, reliability, and scalability for institutions with large bus fleets.

🌟 Features

Real-Time Bus Tracking
Live GPS location updates using NEO-6M GPS modules integrated with ESP32 microcontrollers.

Automated Attendance Management
Barcode scanning using Waveshare modules for instant student attendance logging.

Backend Management
Data stored and processed with Django and Firebase for fast, scalable operations.

Live Monitoring Dashboard
Track multiple buses simultaneously and view attendance in real time.

Hardware Integration
Optimized for ESP32 (38-pin), LM2596, AMS117, MAX485, TXS0108E, and other essential peripherals.

Scalable Design
Supports up to 75 buses and can be extended for larger institutions or fleets.

📦 Components Used

Hardware:

ESP32 (38-pin)

LM2596, AMS117 voltage regulators

NEO-6M GPS Module

SIM800L V2 GSM Module

Waveshare Barcode Scanner

MAX485 & TXS0108E Modules

Display, XH-A-2.5mm-4 pin, Screw Terminals

Capacitors: 1000 µF, 100 µF, 0.1 µF

Resistors: 10kΩ, 120Ω

Software:

Backend: Django

Database: Firebase

Barcode & Attendance Processing: Python (or chosen language)

GPS Tracking & Communication: ESP32 Firmware

🛠️ How It Works

Hardware Setup:
Each bus is equipped with an ESP32 module connected to GPS, GSM, and barcode scanning modules.

Live Tracking:
GPS coordinates are sent to the server in real time via SIM800L or Wi-Fi.

Attendance Logging:
Students scan their barcodes on entering/exiting the bus; the system logs attendance instantly.

Server & Dashboard:
Django backend receives data and updates the dashboard hosted on Firebase or web portal.

Monitoring & Reporting:
Admins can view bus locations, attendance reports, and generate analytics for optimization.

⚡ Benefits

Reduces manual attendance errors

Enhances student safety with live tracking

Saves administrative time

Scalable for large college fleets

Easily extensible for future smart features

📝 License

MIT License © 2025 Nawfal Ahmad
