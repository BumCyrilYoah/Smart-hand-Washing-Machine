
# 🧼 Smart Automated Hand-Washing Machine

An intelligent **Arduino-based automatic hand-washing system** designed to make hand washing more hygienic, convenient, and completely touch-free.

The system detects when a user's hands are placed near the washing area and automatically activates the washing process. LEDs provide real-time system status, while an ultrasonic sensor is used to detect the user's presence.

---

## 🚀 Project Overview

Traditional hand-washing systems often require users to physically touch taps, soap dispensers, or other surfaces. This can increase the possibility of transferring germs.

This project solves that problem by creating a **contactless automated hand-washing machine**.

When a user approaches the system:

1. The ultrasonic sensor detects the user's hands.
2. The system confirms that the hands are within the predefined detection distance.
3. The washing system is activated automatically.
4. Status LEDs indicate the current operating state.
5. After the washing cycle, the system returns to standby mode.

The project demonstrates practical applications of **embedded systems, automation, sensors, actuators, and human-machine interaction**.

---

## 🎯 Objectives

* Build a completely contactless hand-washing system.
* Automatically detect the user's hands.
* Reduce unnecessary physical contact.
* Provide clear visual feedback using LEDs.
* Demonstrate sensor-based automation using Arduino.
* Develop a practical embedded-systems solution to a real-world problem.

---

## ⚙️ Main Features

### 🔹 Automatic Hand Detection

An **HC-SR04 ultrasonic sensor** continuously measures the distance between the sensor and the user's hands.

A detection distance of approximately **15 cm** is used as the activation threshold.

### 🔹 Automatic Washing Cycle

Once the user's hands are detected, the controller automatically starts the washing process.

### 🔹 LED Status Indicators

| LED      | Status                          |
| -------- | ------------------------------- |
| 🔵 Blue  | System idle / waiting           |
| 🔴 Red   | Washing system active           |
| 🟢 Green | Washing cycle completed / ready |

### 🔹 Touch-Free Operation

The user does not need to physically press a button or touch the system to start the process.

### 🔹 Embedded Control

An Arduino microcontroller coordinates the sensor, LEDs, and washing mechanism.

---

## 🧰 Hardware Components

* Arduino Uno
* HC-SR04 Ultrasonic Sensor
* Water Pump
* Relay Module or MOSFET driver
* Blue LED
* Red LED
* Green LED
* Resistors
* Water reservoir
* Water tubing
* Power supply
* Breadboard
* Jumper wires

> **Note:** The water pump should not be powered directly from an Arduino GPIO pin. Use an appropriate driver such as a relay module or MOSFET and provide a suitable external power supply.

---

## 🔌 System Architecture

```text
                ┌─────────────────────┐
                │   HC-SR04 Sensor    │
                │  Hand Detection     │
                └──────────┬──────────┘
                           │
                           ▼
                ┌─────────────────────┐
                │    Arduino Uno      │
                │                     │
                │  Decision & Control │
                └──────┬───────┬──────┘
                       │       │
              ┌────────┘       └────────┐
              ▼                         ▼
       ┌─────────────┐           ┌─────────────┐
       │ Status LEDs │           │ Pump Driver │
       └─────────────┘           └──────┬──────┘
                                        │
                                        ▼
                                  ┌───────────┐
                                  │ Water Pump│
                                  └─────┬─────┘
                                        │
                                        ▼
                                  💧 Water Flow
```

---

## 🧠 Operating Principle

The Arduino continuously reads the distance measured by the ultrasonic sensor.

A simplified control logic is:

```text
START
  │
  ▼
Initialize system
  │
  ▼
Turn ON BLUE LED
  │
  ▼
Measure distance
  │
  ▼
Is distance ≤ 15 cm?
  │
 ┌┴──────────────┐
NO               YES
 │                │
 ▼                ▼
Continue       Turn OFF BLUE
monitoring     Turn ON RED
                  │
                  ▼
             Activate Pump
                  │
                  ▼
             Washing Cycle
                  │
                  ▼
             Stop Pump
                  │
                  ▼
             Turn OFF RED
                  │
                  ▼
             Turn ON GREEN
                  │
                  ▼
             Return to IDLE
```

---

## 💻 Software

The system is programmed using **Arduino C/C++**.

### Main software responsibilities

* Initialize hardware components.
* Read ultrasonic distance.
* Determine whether hands are present.
* Control the water pump.
* Control the status LEDs.
* Manage the washing cycle.
* Return the machine to standby mode.

---

## 📏 Detection Logic

The ultrasonic sensor calculates distance using the time taken for an ultrasonic pulse to travel to an object and return.

The basic relationship is:

```text
Distance = (Echo Time × Speed of Sound) / 2
```

The division by 2 is required because the sound travels **to the object and back**.

For this project:

```cpp
if (distance <= 15) {
    // Start washing cycle
}
```

The threshold can be modified depending on the physical design of the machine.

---

## 🔄 System States

The project can be implemented using a simple state-machine architecture.

### IDLE

* Blue LED ON
* Pump OFF
* System waiting for a user

### WASHING

* Blue LED OFF
* Red LED ON
* Pump ON
* Washing process active

### COMPLETED

* Pump OFF
* Red LED OFF
* Green LED ON
* System indicates completion

After completion, the system returns to the **IDLE** state.

---

## 🛠️ Possible Improvements

This project can be expanded significantly.

Future versions could include:

* 🧴 Automatic soap dispensing
* 💧 Automatic water dispensing
* 🌡️ Water temperature monitoring
* ⏱️ Configurable washing duration
* 📺 LCD/TFT user interface
* 📡 IoT monitoring using ESP32
* 📊 Water consumption monitoring
* 🔋 Battery/solar-powered operation
* 🚨 Low-water-level detection
* 📱 Mobile application
* ☁️ Cloud data logging
* 🧠 Intelligent hand-presence detection
* 🌐 Remote monitoring using MQTT

---

## 🌍 Real-World Applications

The system could be deployed in:

* Schools
* Hospitals
* Restaurants
* Offices
* Public buildings
* Laboratories
* Shopping centers
* Industrial facilities
* Public health facilities

The project is particularly useful in environments where **hygiene and minimizing physical contact** are important.

---

## 📸 Project Demonstration

Add project images or videos here:

```text
docs/
├── circuit-diagram.png
├── prototype.jpg
├── wiring.jpg
└── demonstration.mp4
```

Example:

```markdown
![Smart Hand-Washing Machine](docs/prototype.jpg)
```

---

## 📂 Project Structure

```text
Smart-Automated-Hand-Washing-Machine/
│
├── Smart_Hand_Washing_Machine.ino
├── README.md
│
├── docs/
│   ├── circuit-diagram.png
│   ├── wiring.png
│   └── prototype.jpg
│
└── LICENSE
```

---

## 👨‍💻 Developer

**Cyril Yoah Bum**

Embedded Systems | Arduino | C/C++ | Electronics | Robotics

This project was developed as a practical demonstration of **embedded-system design, automation, sensor integration, and hardware control**.

---

## ⭐ Key Engineering Concepts Demonstrated

* Embedded programming
* Arduino development
* C/C++
* Ultrasonic sensing
* Digital input/output
* Actuator control
* Pump control
* State-machine design
* Hardware interfacing
* Automation
* Human-machine interaction
* Real-world problem solving

---

## 📜 License

This project is open for educational and research purposes.

If you find this project useful, consider giving the repository a ⭐ and sharing your feedback.

---

### 💡 Think Local. Build Global.

> **Engineering is not only about writing code.
> It is about identifying real problems and building systems that solve them.**
