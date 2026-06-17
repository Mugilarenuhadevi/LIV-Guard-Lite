# LIV-GUARD Lite

## Overview
LIV-GUARD Lite is an IoT-based health monitoring system designed to assess liver-related health risks using physiological and environmental parameters. The system collects SpO₂ (Blood Oxygen Level) and NH₃ (Ammonia Gas Level) data through sensors connected to an ESP32 microcontroller. Data is processed to calculate a risk score and classify patients into Normal, Medium, or High-Risk categories.

The collected information is stored in Firebase Realtime Database and visualized through a web-based dashboard for real-time monitoring, analysis, and report generation.

---

## Features

- Real-time patient health monitoring
- Multi-patient selection and tracking
- Automated risk score calculation
- Risk classification (Normal / Medium / High)
- Firebase cloud data storage
- Real-time dashboard visualization
- Patient-wise data filtering
- Liver stress trend analysis
- Risk distribution graphs
- High-risk voice and warning alerts
- CSV report export functionality

---

## System Workflow

Sensors → ESP32 → Risk Calculation → Firebase Realtime Database → Web Dashboard → Graphs & Alerts → CSV Report Generation

---

## Hardware Components

- ESP32
- MAX30102 Sensor (SpO₂ Monitoring)
- MQ-135 Sensor (Ammonia Gas Detection)
- Push Button Module

---

## Software Technologies

- Python
- HTML
- CSS
- JavaScript
- Firebase Realtime Database

---

## Risk Assessment Logic

The system evaluates patient condition using sensor readings:

- High SpO₂ + Low NH₃ → Normal
- Moderate readings → Medium Risk
- Low SpO₂ + High NH₃ → High Risk

The calculated risk score and status are stored in the cloud database for monitoring and analysis.

---

## Dashboard Functionalities

### Patient Statistics
- Total Patients Screened
- Safe Patients
- Medium Risk Patients
- High Risk Patients

### Patient Monitoring
- Patient-wise filtering using dropdown selection
- Real-time health status updates

### Data Visualization
- Liver Stress Trend Graph
- Risk Distribution Chart

### Alerts
- High-Risk Warning Messages
- Voice Alert Notifications

### Reports
- Export patient records as CSV files

---

## Project Architecture

ESP32 collects sensor data and performs risk analysis. Processed data is transmitted to Firebase Realtime Database through Wi-Fi. The web dashboard retrieves and visualizes data in real time, enabling monitoring, analytics, alerts, and report generation.


---

## My Contribution

- Developed the web dashboard interface
- Integrated Firebase Realtime Database
- Implemented patient monitoring features
- Designed data visualization graphs
- Developed CSV report generation functionality
- Implemented alert and notification system

---

