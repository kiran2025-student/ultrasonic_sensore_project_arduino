# 🔊 Ultrasonic Sensor Arduino Projects

![Arduino](https://img.shields.io/badge/Arduino-Uno-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/Language-C%2B%2B-blue?style=for-the-badge&logo=c%2B%2B)
![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Active-brightgreen?style=for-the-badge)

> A collection of Arduino projects using the **HC-SR04 Ultrasonic Sensor** — featuring distance-based LED lighting control and more.

---

## 📁 Project Structure

```
ultrasonic-sensor-project-arduino/
│
├── src/
│   └── led_distance_wise_lighting/
│       └── led_distance_wise_lighting.ino   ← Main Arduino sketch
│
├── docs/
│   └── Ultrasonic_sensor_connection_and_working.docx
│
├── images/
│   └── circuit_diagram.png                  ← Wiring reference
│
└── README.md
```

---

## 📦 Projects Included

### 💡 1. LED Distance-Wise Lighting

Control LEDs based on how close an object is to the ultrasonic sensor. The closer the object, the more LEDs light up — like a proximity indicator or reverse parking sensor.

| Distance Range | LED Behavior        |
|---------------|---------------------|
| > 30 cm       | All LEDs OFF        |
| 20–30 cm      | 1 LED ON (Green)    |
| 10–20 cm      | 2 LEDs ON (Yellow)  |
| < 10 cm       | 3 LEDs ON (Red)     |

---

## 🔧 Hardware Required

| Component              | Quantity |
|------------------------|----------|
| Arduino Uno / Nano     | 1        |
| HC-SR04 Ultrasonic Sensor | 1     |
| LEDs (Red, Yellow, Green) | 3+   |
| 220Ω Resistors         | 3+       |
| Breadboard             | 1        |
| Jumper Wires           | Several  |

---

## 🔌 Wiring / Pin Connection

### HC-SR04 → Arduino

| HC-SR04 Pin | Arduino Pin |
|------------|-------------|
| VCC        | 5V          |
| GND        | GND         |
| TRIG       | Pin 9       |
| ECHO       | Pin 10      |

### LEDs → Arduino

| LED Color | Arduino Pin | Resistor |
|-----------|-------------|----------|
| Green     | Pin 2       | 220Ω     |
| Yellow    | Pin 3       | 220Ω     |
| Red       | Pin 4       | 220Ω     |

> ⚠️ Always use a current-limiting resistor (220Ω) in series with each LED to avoid burning them out.

---

## 🚀 Getting Started

### 1. Clone the Repository

```bash
git clone https://github.com/kiran2025-student/ultrasonic-sensor-project-arduino-.git
cd ultrasonic-sensor-project-arduino-
```

### 2. Open in Arduino IDE

- Open `src/led_distance_wise_lighting/led_distance_wise_lighting.ino`
- Select your board: **Tools → Board → Arduino Uno**
- Select the correct port: **Tools → Port → COMX**

### 3. Upload

- Click the **Upload** button (→) in Arduino IDE
- Open **Serial Monitor** (9600 baud) to see live distance readings

---

## 📟 How It Works

The **HC-SR04** sensor sends out a 40kHz ultrasonic pulse via the **TRIG** pin. When the pulse bounces off an object and returns, the **ECHO** pin goes HIGH for the duration of the round trip.

```
Distance (cm) = (Echo Duration in µs) / 58
```

Based on the measured distance, the Arduino turns LEDs ON or OFF to give a visual proximity indication.

---

## 📷 Circuit Diagram

> *(Add your circuit diagram image to the `images/` folder and it will display here)*

```
[Place circuit_diagram.png in /images/ folder]
```

---

## 🤝 Contributing

Contributions are welcome! Feel free to:
- ⭐ Star this repo
- 🐛 Open an issue for bugs
- 🔀 Submit a pull request with improvements or new projects

---

## 📄 License

This project is licensed under the **MIT License** — feel free to use, modify, and distribute.

---

## 👨‍💻 Author

**Kiran** — [@kiran2025-student](https://github.com/kiran2025-student)

---

> 💬 *"Learning electronics one sensor at a time."*
