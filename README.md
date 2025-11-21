People Counter using Arduino, IR Sensors, and I2C LCD

A real-time people counter using Arduino, IR sensors, and an I2C LCD to automatically track room occupancy.

📌 Overview

This project is a smart People Counting System that detects individuals entering and exiting a room using two IR obstacle sensors. The system processes these signals using an Arduino Uno and displays the current number of people inside on a 16×2 I2C LCD.
It includes debouncing, false-trigger prevention, and supports very large counts using unsigned long.

🧩 Features

✔️ Real-time people entry/exit detection

✔️ I2C LCD display for live count

✔️ Debounce logic to avoid false triggers

✔️ Serial monitor logs for debugging

✔️ Simple hardware wiring

✔️ Supports counts up to 4.29 billion

✔️ Low power and highly reliable

⚙️ Hardware Requirements

Arduino Uno (or compatible board)

16×2 I2C LCD Display (Address: 0x27)

2× IR Obstacle Detection Sensors

Jumper wires

Breadboard / PCB

USB Cable or 9–12V Adapter

🔌 Circuit Connections
Component	Arduino Pin	Description
IR Sensor (Entry)	D2	Detects people entering
IR Sensor (Exit)	D4	Detects people exiting
LCD SDA	A4	I2C Data line
LCD SCL	A5	I2C Clock line
All VCC	5V	Power supply
All GND	GND	Common ground
🧠 How It Works

IR sensors detect movement at the door.

When the entry sensor triggers → count increments.

When the exit sensor triggers → count decrements.

A debounce delay prevents double-counting.

The LCD updates instantly with the new count.

All logs appear on the Serial Monitor for debugging.

The count is stored in:

unsigned long peopleCount = 0;


allowing a maximum of 4,294,967,295 people without overflow.

📟 Output Example
People in Room:
Count: 5 ##


## = room occupied

[] = room empty

🧾 Code

Include your .ino file or link to the source code here.

🛠️ Future Improvements

Save count to EEPROM (retain data after power loss)

Add Wi-Fi module (ESP8266/ESP32) for IoT dashboard

Add ultrasonic sensors for more accuracy

Add buzzer/LED alert when room is full