# ChronoFlex32 — Dual Mode Stopwatch Using ATmega32

An embedded stopwatch system built with ATmega32 that supports both increment and countdown modes. Time is displayed on six multiplexed seven-segment displays, with user interaction via push buttons and visual indicators using LEDs and a buzzer.

---

## ⏱️ Features

- **Increment Mode**  
  Default mode that counts up from 00:00:00.

- **Countdown Mode**  
  User sets a target time and the system counts down to zero.

- **Reset, Pause, Resume**  
  Control stopwatch flow using dedicated buttons and external interrupts.

- **Mode Toggle**  
  Switch between increment and countdown modes.

- **Buzzer Alert**  
  Sounds when countdown reaches zero.

- **LED Indicators**  
  Red LED for increment mode, yellow LED for countdown mode.

---

## 🔧 Hardware Components

- ATmega32 Microcontroller  
- 6 × Seven-Segment Displays (Common Anode)  
- 7447 BCD to 7-Segment Decoder  
- 10 Push Buttons  
- NPN Transistors for Multiplexing  
- Red & Yellow LEDs  
- Buzzer

---

## 📐 Pin Configuration

| Component            | ATmega32 Pin(s) |
|----------------------|-----------------|
| 7-Segment Decoder    | PORTC (PC0–PC3) |
| Segment Enable Pins  | PORTA (PA0–PA5) |
| Reset Button         | PD2 (INT0)      |
| Pause Button         | PD3 (INT1)      |
| Resume Button        | PB2 (INT2)      |
| Mode Toggle Button   | PB7             |
| Hour Adjust Buttons  | PB0, PB1        |
| Minute Adjust Buttons| PB3, PB4        |
| Second Adjust Buttons| PB5, PB6        |
| Buzzer               | PD0             |
| LEDs                 | PD4 (Red), PD5 (Yellow) |

---

## ⚙️ System Behavior

### Increment Mode
- Starts automatically on power-up.
- Time counts up continuously.
- Red LED ON.

### Countdown Mode
- Activated via mode toggle button.
- User sets hours, minutes, seconds.
- Starts on resume button.
- Yellow LED ON.
- Buzzer sounds when time reaches zero.

---

## 🧱 Software Architecture

Layered design with modular drivers:

- **Application Layer**: Stopwatch logic, display updates, mode control  
- **Drivers Layer**: GPIO, Timer1 (CTC), External Interrupts

---

