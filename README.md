# Arduino Bluetooth RC Car (Arducoche)

A 2WD Bluetooth-controlled vehicle built with an **Arduino Uno**, an **L298N H-bridge**, an **HC-SR04 ultrasonic parking sensor**, LED lighting, and a **3D-printed body**. Developed as a hands-on hardware and embedded systems project at the University of Jaén (UJA).

![Final build - side view](media/car_3d_body.jpeg)

<details>
<summary>View front and rear 3D-printed body angles</summary>

![Final build - front view](media/car_3d_body_front.jpeg)
![Final build - rear view](media/car_3d_body_back.jpeg)

</details>

---

## Working Prototype Demo

https://github.com/user-attachments/assets/97c829da-b222-4535-92e1-3b418679d900

---

## Features
- **Wireless Control:** Real-time remote driving (forward, reverse, left/right spin, stop) over serial Bluetooth from a mobile controller app.
- **Lighting System:** Independent control for front headlights (2× yellow LEDs) and rear light (1× red LED).
- **Acoustic Horn:** PWM-driven buzzer triggered on demand.
- **Ultrasonic Parking Assist:** Activates the HC-SR04 sensor for a 30-second window and triggers an acoustic alert when an obstacle is detected within `< 5 cm`.
- **Custom 3D-Printed Enclosure:** Adapted to fit the 2WD acrylic chassis while leaving the ultrasonic sensor and LEDs exposed.

---

## Hardware Architecture

![Internal wiring closeup](media/wiring_closeup.jpeg)

### Components
- **Microcontroller:** Arduino Uno R3
- **Motor Driver:** L298N Dual H-Bridge
- **Actuators:** 2× DC gear motors + front caster wheel (2WD acrylic chassis)
- **Communication:** 5V Bluetooth serial module (HC-05/HC-06 compatible)
- **Sensors & Peripherals:** HC-SR04 ultrasonic sensor, buzzer, 2× yellow LEDs, 1× red LED
- **Power Supply:** Dual battery pack setup (6× AA 9V for Arduino, 4× AA 6V for the L298N motor stage)

### Pinout Mapping

| Component | Signal / Function | Arduino Pin |
|---|---|---|
| **Bluetooth Module** | RX (connects to module TX) | `D10` (`SoftwareSerial`) |
| **Bluetooth Module** | TX (connects to module RX) | `D11` (`SoftwareSerial`) |
| **L298N H-Bridge** | Motor A (`IN1`, `IN2`) | `D2`, `D3` |
| **L298N H-Bridge** | Motor B (`IN3`, `IN4`) | `D5`, `D6` |
| **Front Headlights** | Yellow LEDs (`la1`, `la2`) | `D8`, `D7` |
| **Rear Light** | Red LED (`lr`) | `D12` |
| **Horn / Alert** | Buzzer (`PWM`) | `D9` |
| **HC-SR04 Sensor** | `Trigger` / `Echo` | `D4` / `D13` |

---

## Bluetooth Command Protocol

The firmware listens at `9600 baud` over `SoftwareSerial` and decodes single-character commands sent by the mobile app:

| Command | Action |
|---|---|
| `B` | Move forward *(mapped to match physical motor wiring polarity)* |
| `F` | Move backward |
| `R` / `L` | Turn right / Turn left |
| `S` | Stop motors |
| `M` / `m` | Front headlights ON / OFF |
| `N` / `n` | Rear light ON / OFF |
| `X` | Sound horn |
| `Y` | Enable ultrasonic parking sensor (30s active window) |

![Mobile control interface](media/app_interface.jpeg)

---

## Repository Structure

```text
arduino-bluetooth-rc-car/
├── README.md
├── LICENSE
├── src/
│   └── arducoche.ino          # Arduino firmware
├── docs/
│   └── memoria.pdf            # Project technical report (Spanish)
└── media/
    ├── car_3d_body.jpeg           # Final assembled vehicle (side view)
    ├── car_3d_body_front.jpeg          # Final assembled vehicle (front view)
    ├── car_3d_body_back.jpeg           # Final assembled vehicle (rear view)
    ├── wiring_closeup.jpeg     # Internal electronics & wiring
    └── app_interface.jpeg      # Mobile controller layout
```

---

## Possible Future Improvements
- **Non-blocking audio & timeouts:** Replace blocking `delay(100)` calls with `millis()` timers and add a timeout parameter to `pulseIn()` so the main loop never stalls if no echo is received.
- **PWM speed control:** Wire the L298N `ENA`/`ENB` pins to PWM outputs for variable speed control instead of fixed on/off driving.
- **Consistent buzzer driving:** Use `tone()` / `noTone()` or consistent `analogWrite()` calls instead of mixing `analogWrite()` and `digitalWrite()`.

---

## Credits & License
- **Authors:** Manuel Garrido Fúnez & Pablo José Redondo Silva (University of Jaén)
- **3D Body Model:** Based on [*Fighttech Small Military Car* (Cults3D)](https://cults3d.com/es/modelo-3d/juegos/fighttech-small-military-car-hbs-6mm)
- **Assembly Reference:** [YouTube build tutorial](https://youtu.be/Uc3Aj_q0HEs)
- **License:** Distributed under the MIT License. See `LICENSE` for details.
