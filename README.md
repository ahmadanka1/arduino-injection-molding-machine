# ⚙️ Arduino-Controlled Plastic Injection Molding Machine

A functional plastic injection molding machine built from scratch and controlled by two Arduino boards communicating over UART. The machine melts recycled plastic and injects it into a mold through a motor-driven injector mechanism — all operated via a keypad and LCD interface.

This was a **senior graduation project** built at Lebanese University, combining custom-fabricated hardware (metal tube, welded frame, gearbox, injector screw) with embedded systems programming.

---

## 🎥 Demo

> *Photos of the physical machine are available in the [`docs/`](docs/) folder and in the [project report](docs/Project_Report.pdf).*

---

## 🔧 How It Works

The machine is split into two independent Arduino units communicating via the UART serial protocol:

### Arduino 1 — Control Unit (`master.ino`) — Arduino UNO
The operator-facing unit. Handles authentication and command input via a 4×4 keypad and a 16×2 I2C LCD display.

1. Displays a welcome screen and prompts for a 4-digit passcode (`1234`)
2. After successful login, presents two modes:
   - **Mode 1 – Activate**: prompts for the number of parts to print, then sends that number over serial to Arduino 2
   - **Mode 2 – Maintenance**: reserved for testing individual components (stub, future enhancement)
3. Displays "Please wait..." while the main machine runs

### Arduino 2 — Machine Unit (`mega.ino`) — Arduino Mega
Controls all physical components of the machine. Receives the number of parts from Arduino 1 and runs the full injection cycle:

1. **Preheats** the heating element
2. **Initializes** the injector to its starting position
3. **Checks the plastic level** via an LDR sensor in the funnel (green LED = OK, red LED = refill needed)
4. **Moves the injector forward** to compress the plastic into the heating zone
5. **Applies heat** for a set duration, then injects plastic into the mold
6. **Stops** when the limit switch signals the mold is full
7. **Waits** for the operator to remove the part and press the continue button
8. **Repeats** until the requested number of parts is produced
9. **Returns** the injector to its home position and signals completion

---

## 🧰 Components

### Electronic Parts
| Component | Purpose |
|-----------|---------|
| Arduino UNO | Control unit (keypad + LCD) |
| Arduino Mega | Machine unit (motor + sensors + actuators) |
| 4×4 Keypad | Operator input |
| 16×2 I2C LCD | Display feedback |
| DC Motor (6V) | Drives the injector screw |
| Relay Module (multi-channel) | Controls motor direction, heater, fan |
| NMOS Transistor | Motor speed control via PWM |
| LDR Sensor | Plastic level detection in funnel |
| Potentiometer | Injector position tracking (0–100 scale) |
| Limit Switch | Detects fully injected mold |
| Push Button | Operator "continue" signal after part removal |
| Buzzer | Audio feedback for machine events |
| 12V DC Fan | Cooling |
| LEDs (green/red) | Plastic level indicator |

### Custom Hardware (hand-fabricated)
- ½ inch metal tube with glass fiber insulation (heating barrel)
- Custom tube stands (welded metal)
- Injector rod and nozzle
- Threaded injector screw
- Gearbox with custom gears and shafts
- Motor and gearbox housing (welded steel frame)
- Sheet metal plastic filling funnel

---

## 📁 Repository Structure

```
arduino-injection-molding-machine/
│
├── src/
│   ├── master.ino          ← Arduino UNO: keypad/LCD control unit
│   └── mega.ino            ← Arduino Mega: machine control unit
│
├── circuits/
│   ├── design-1.png        ← Tinkercad circuit diagram (Sheet 1/2): machine unit
│   ├── design-2.png        ← Tinkercad circuit diagram (Sheet 2/2): control unit
│   └── machine.png         ← Full Tinkercad breadboard view
│
├── diagrams/
│   └── main_chart.png      ← UML activity flowchart of the printing process
│
├── docs/
│   ├── Project_Report.pdf  ← Full technical report (components, code, results)
│   ├── design.pdf          ← Circuit schematics (PDF export from Tinkercad)
│   └── machine.pdf         ← Single-sheet circuit overview
│
└── README.md
```

---

## ⚡ Circuit Design

The circuit was designed in **Tinkercad** and is split across two sheets:

- **Sheet 1** (`design-1.png`) — Machine unit: DC motor, relays, NMOS transistor, LDR, LEDs, heater relay, potentiometer
- **Sheet 2** (`design-2.png`) — Control unit: Arduino UNO, 4×4 keypad, I2C LCD, limit switch, fan relay

The two Arduinos are connected via **UART (TX/RX + shared GND)**:

```
Arduino UNO (TX) ──→ Arduino Mega (RX)
Arduino UNO (RX) ←── Arduino Mega (TX)
Arduino UNO (GND) ─── Arduino Mega (GND)
```

---

## 🚀 Setup & Upload

### Requirements
- [Arduino IDE](https://www.arduino.cc/en/software)
- Libraries: `LiquidCrystal_I2C`, `Keypad` (installable via Arduino Library Manager)

### Steps

1. **Clone the repository**
   ```bash
   git clone https://github.com/YOUR_USERNAME/arduino-injection-molding-machine.git
   ```

2. **Upload `master.ino`** to the **Arduino UNO** (control unit)

3. **Upload `mega.ino`** to the **Arduino Mega** (machine unit)

4. **Wire the two boards** according to the circuit diagrams in `circuits/`

5. **Power on** — the LCD will display "Welcome!" and prompt for the passcode

### Default Passcode
```
1234
```

> ⚠️ Change `true_pass[]` in `master.ino` before deploying.

---

## 📐 Machine Operation

1. Enter passcode on the keypad → select **Mode 1 (Activate)**
2. Enter the number of parts to produce (single digit)
3. Fill the plastic funnel — green LED confirms sufficient level
4. The machine preheats, then begins the injection cycle automatically
5. After each part is injected, the buzzer sounds — remove the part, replace the mold, and press the continue button
6. The machine repeats until all requested parts are produced

---

## 👥 Contributors

- **Ahmad Anka** — [github.com/YOUR_USERNAME](https://github.com/YOUR_USERNAME) — Arduino programming, circuit design, system integration
- **Ahmad Ayyash** — [github.com/AYYASH_USERNAME](https://github.com/AYYASH_USERNAME) — Physical machine design, metal fabrication, gearbox and injector mechanism

*Supervised by Dr. Bilal Ghazal — Lebanese University, Department of Computer Science, June 2024*

---

## 🔮 Future Enhancements

- Full maintenance mode for testing individual components
- Temperature sensor for precise heating control
- Integrated mold pressure sensing via limit switch
- Fully automated part removal and plastic refilling
- Remote control interface (web app or mobile)
- Support for multiple mold shapes and sizes
