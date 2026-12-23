# 🚗 ARM-Based Real-Time Digital Automotive Instrument Cluster

![ARM-Based Real-Time Digital Automotive Instrument Cluster banner](banner.svg)

![Platform](https://img.shields.io/badge/Platform-LPC2129-0F766E?style=for-the-badge&logo=arm&logoColor=white) ![Language](https://img.shields.io/badge/Language-Embedded_C-2563EB?style=for-the-badge) ![Communication](https://img.shields.io/badge/Communication-CAN-7C3AED?style=for-the-badge) ![IDE](https://img.shields.io/badge/IDE-Keil-DB2777?style=for-the-badge)

> **A two-node embedded system that monitors vehicle parameters and handles control commands using CAN bus communication.**

---

## 📌 Project Overview

---

This project is developed using the **NXP LPC2129 ARM7 microcontroller** and Embedded C. It contains two CAN-connected nodes:

| Node | Role | Main responsibility |
|:---:|---|---|
| 🟦 **Node A** | Transmitter | Reads temperature, speed and fuel-level inputs, then sends data over CAN. It also sends control commands when external interrupts occur. |
| 🟩 **Node B** | Receiver | Receives CAN messages, controls three LEDs and displays sensor readings through UART0. |

The transmitter sends sensor information periodically, while the receiver processes both sensor and control messages.

## ✨ Key Features

---

| 🌡️ Sensor monitoring | 🚗 Speed input | ⛽ Fuel estimation |
|:---:|:---:|:---:|
| ADC channel 1 | ADC channel 2 | Ultrasonic echo timing |

| 🔁 CAN communication | 💡 LED control | 🖥️ UART monitoring |
|:---:|:---:|:---:|
| 125 kbps | 3 receiver LEDs | 9600 baud |


- CAN1 communication between two LPC2129 nodes.
- Temperature reading using ADC channel 1.
- Speed input reading using ADC channel 2.
- Fuel-level percentage estimation using an ultrasonic sensor.
- External interrupt-based control commands.
- Three LED outputs controlled by received CAN messages.
- UART0 output for displaying sensor values.
- Timer-based periodic display flag on the receiver.

## 🧩 System Architecture

---

```mermaid
flowchart LR
    subgraph A["NODE A — TRANSMITTER"]
        A1["Temperature sensor\nADC CH1"]
        A2["Speed input\nADC CH2"]
        A3["Ultrasonic sensor\nFuel level"]
        A4["External interrupts"]
        A5["LPC2129\nCAN1 Transmitter"]
        A1 --> A5
        A2 --> A5
        A3 --> A5
        A4 --> A5
    end

    A5 -- "CAN Bus · 125 kbps" --> B5

    subgraph B["NODE B — RECEIVER"]
        B5["LPC2129\nCAN1 Receiver"]
        B6["CAN message processing"]
        B7["LED 1 · LED 2 · LED 3"]
        B8["UART0 · 9600 baud"]
        B5 --> B6
        B6 --> B7
        B6 --> B8
    end

    B8 --> C["PC / Serial Terminal"]

    classDef tx fill:#DBEAFE,stroke:#2563EB,color:#1E3A8A,stroke-width:2px
    classDef rx fill:#DCFCE7,stroke:#16A34A,color:#14532D,stroke-width:2px
    classDef output fill:#F3E8FF,stroke:#9333EA,color:#581C87,stroke-width:2px
    class A1,A2,A3,A4,A5 tx
    class B5,B6,B7 rx
    class B8,C output
```

## 🔄 Working Principle

---

### 🟦 Node A — Transmitter

1. Initializes external interrupts, ADC and CAN1.
2. Reads temperature from ADC channel 1 using 30 samples.
3. Reads speed input from ADC channel 2 using 30 samples.
4. Measures the ultrasonic sensor's echo duration to estimate fuel percentage.
5. Packs temperature, speed and fuel values into a CAN message with ID `0x143`.
6. Transmits sensor data every **100 ms**.
7. External interrupt handlers toggle control states and send commands using CAN ID `0x123`.

### 🟩 Node B — Receiver

1. Initializes Timer1, CAN1, UART0 and three LED outputs.
2. Uses the CAN receive interrupt to capture incoming messages.
3. Processes control messages with ID `0x123` and updates the corresponding LED.
4. Processes sensor messages with ID `0x143`.
5. Displays temperature, speed and fuel values through UART0 when the timer flag is set.

## 📡 CAN Communication Details

---

### CAN message identifiers and data format


| CAN ID | Message type | Purpose |
|:---:|---|---|
| `0x123` | Control | LED/control commands |
| `0x143` | Sensor data | Temperature, speed and fuel information |

### Control commands — CAN ID `0x123`

| Command byte | Receiver action |
|:---:|---|
| `0x10` | LED1 ON (`CL=0`) |
| `0x11` | LED1 OFF (`CL=1`) |
| `0x12` | LED2 ON (`HL=0`) |
| `0x13` | LED2 OFF (`HL=1`) |
| `0x14` | LED3 ON (`IND=0`) |
| `0x15` | LED3 OFF (`IND=1`) |

### Sensor data — CAN ID `0x143`

| CAN data field | Stored information |
|---|---|
| `byteA[15:0]` | Accumulated temperature reading |
| `byteA[31:16]` | Accumulated speed reading |
| `byteB` | Fuel percentage |

The receiver extracts the two 16-bit values from `byteA` and divides temperature and speed by 30, matching the transmitter's 30-sample accumulation.


## 🛠️ Hardware Requirements

---

- LPC2129 microcontroller boards — two nodes
- CAN transceiver/interface hardware
- Temperature sensor connected to ADC channel 1
- Potentiometer-based speed input connected to ADC channel 2
- Ultrasonic sensor for fuel-level measurement
- Three LEDs connected to receiver pins P0.17, P0.18 and P0.19
- UART-to-USB interface or serial terminal connection
- Suitable power supply and connecting wires


## 💻 Software Requirements

---

| Software / Tool | Purpose |
|---|---|
| Keil µVision | Embedded C development and compilation |
| LPC2129 device support | Target microcontroller support |
| Proteus | Circuit simulation, if used |
| Serial terminal | Viewing UART0 output |

## 📁 Project Folder Structure

---

```text
Automotive-Monitoring-and-Control-System/
│
├── 📂 Transmitter/
│   ├── main_tx.c
│   ├── sensors_tx.c
│   ├── adc_driver_tx.c
│   ├── can1_tx_driver.c
│   ├── delay_tx.c
│   └── header.h
│
├── 📂 Receiver/
│   ├── main_rx.c
│   ├── can1_rx_driver.c
│   ├── uart0_rx_driver.c
│   ├── delay_rx.c
│   └── header.h
│
├── 📂 Simulation/
│   └── p1.ini
│
└── README.md
```

**Important:** The uploaded receiver header is named `header(1).h`. Rename it to `header.h` when arranging the folders above. Keep the transmitter and receiver header files in their respective folders because they declare different driver interfaces.

## 🧰 Driver File Description

---

### Transmitter source files

| File | Description |
|---|---|
| `main_tx.c` | Main transmitter loop and external interrupt handlers |
| `sensors_tx.c` | Temperature, speed and fuel calculations |
| `adc_driver_tx.c` | ADC initialization and ADC channel reading |
| `can1_tx_driver.c` | CAN1 initialization and message transmission |
| `delay_tx.c` | Millisecond and microsecond delay functions |
| `header.h` | Data types and transmitter driver declarations |


### Receiver source files

| File | Description |
|---|---|
| `main_rx.c` | CAN message processing, LED control and sensor display |
| `can1_rx_driver.c` | CAN1 reception and receive interrupt configuration |
| `uart0_rx_driver.c` | UART0 initialization and serial output functions |
| `delay_rx.c` | Millisecond delay function |
| `header.h` | Data types and receiver driver declarations |


## ▶️ Build and Run

---

1. Open Keil µVision and create an LPC2129 project for the transmitter.
2. Add all transmitter source files and the transmitter `header.h`.
3. Build the transmitter project.
4. Create a separate LPC2129 project for the receiver.
5. Add all receiver source files and the receiver `header.h`.
6. Build the receiver project.
7. Program both LPC2129 nodes, or load their compiled outputs into the corresponding Proteus microcontroller models.
8. Connect the CAN interface between both nodes and ensure both use **125 kbps**.
9. Connect receiver UART0 to a PC serial terminal configured for **9600 baud**.
10. Power the setup and observe sensor readings and LED responses.

## 🖥️ Expected UART Output

---

The receiver initializes UART0 at 9600 baud and sends output in this general format:

```text
nodeB

Temperature: 25 C (example)
Speed: 60 (example)
Fuel: 75% (example)
```

Control-message reception also prints messages such as:

```text
CL=0
HL=1
IND=0
```

## ⚙️ Important Configuration

---

| Parameter | Configuration in source |
|---|---|
| Microcontroller | LPC2129 |
| CAN controller | CAN1 |
| CAN baud rate | 125 kbps |
| UART baud rate | 9600 |
| Transmitter sensor interval | 100 ms |
| Temperature ADC channel | 1 |
| Speed ADC channel | 2 |
| Fuel tank height used in calculation | 20 units |
| Receiver LED pins | P0.17, P0.18, P0.19 |


## 🚀 Future Improvements

---

- Add sensor calibration and filtering.
- Add CAN communication error handling and message timeouts.
- Validate sensor readings before transmission.
- Add an LCD to display vehicle parameters.
- Include a circuit wiring diagram and Proteus screenshots.

---

### 📘 Embedded Systems Project

**LPC2129 · Embedded C · CAN Bus · UART**

*Developed as an embedded systems learning project.*
