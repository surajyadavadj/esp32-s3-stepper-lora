#  ESP32-S3 LoRa + Stepper Motor Control

##  Project Overview

This project demonstrates **wireless communication using LoRa (SX1278)** with **ESP32-S3**, and controls a **Stepper Motor (86AM45)** based on received data.

  Two ESP32 devices are used:

* **TX (Transmitter)** → Sends data via LoRa
* **RX (Receiver)** → Receives data and controls stepper motor

---

## Features

✔ LoRa (SX1278) communication
✔ Bidirectional communication (ACK system)
✔ Stepper motor control (CW / CCW)
✔ GPIO-based pulse generation
✔ Modular code structure (separate `.c` and `.h` files)

##  Project Structure

```
esp32-s3-stepper-lora/
│
├── Tx/                 # Transmitter code
│   └── main/
│       ├── tx_main.c
│       ├── sx1278.c
│       └── sx1278.h
│
├── Rx/                 # Receiver code
│   └── main/
│       ├── rx_main.c
│       ├── stepper.c
│       ├── stepper.h
│       ├── sx1278.c
│       └── sx1278.h
│
├── .gitignore
└── README.md
```
##  Hardware Used

* ESP32-S3
* SX1278 LoRa Module
* Stepper Motor (86AM45)
* Stepper Driver (PUL, DIR, ENA type)
* External Power Supply (12V–24V)

##  Wiring Diagram

### LoRa (SX1278 → ESP32-S3)

```
MISO → GPIO13  
MOSI → GPIO11  
SCK  → GPIO12  
CS   → GPIO5  
RST  → GPIO14  
DIO0 → GPIO4  
```


### Stepper Driver → ESP32

```
PUL+ → GPIO18  
PUL- → GND  

DIR+ → GPIO5  
DIR- → GND  

ENA+ → GPIO21  
ENA- → GND  
```

Note:

* Use **common GND**
* Do NOT connect 5V directly to ESP32 GPIO

## How It Works

### TX Side

* Sends message like:

```
HELLO_1
HELLO_2
```

### RX Side

* Receives message
* If message = `HELLO_1` → special action
* Controls stepper motor

##  Example Logic

```c
if(strcmp((char*)buf, "HELLO_1") == 0)
{
    printf("I am robot 🤖\n");
}
```
##  Stepper Control

```c
stepper_rotate(2000, 1, 10);  // CW
stepper_rotate(2000, 0, 10);  // CCW
```
## Version
**Current Version:** `v0.1`
✔ Basic LoRa communication
✔ Stepper motor control working


## Future Improvements

* Interrupt-based LoRa RX
* FreeRTOS task separation
* Speed ramping (acceleration control)
* Web dashboard / MQTT integration

## Author

**Suraj Kumar**

