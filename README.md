# 8051 Multi-Gear Smart Fan Controller

An **AT89C52 / STC89C52 (8051)** microcontroller contest firmware implementing a 3-speed software-PWM fan controller with LCD1602 telemetry display, LED gear indication, runtime tracking, and configurable auto-shutoff timer.

---

## Features

- **3-Gear Software PWM Speed Control (`Timer1`)**: 100 µs timer ISR generates 100-level PWM on `P1.0` with three speed gears (`50%`, `75%`, `100%`) plus stop (`0%`).
- **Elapsed Runtime & Auto-Shutoff Timer (`Timer0`)**: Tracks runtime and automatically stops the fan once the configured `Stop hour` limit is reached (`0` disables auto-stop).
- **LCD1602 User Interface**: Displays elapsed runtime (`HH:MM:SS`) on Row 1 and auto-stop setting (`Stop hour: XX`) on Row 2.
- **Gear Indicator LEDs**: 3-LED bar on `P2.0–P2.2` indicates the active gear level (`1`–`3`).
- **Key Controls**:
  - **Key 1**: Start / Stop fan (resets runtime counter on start).
  - **Key 2**: Cycle fan speed gear (`1 → 2 → 3 → 1`).
  - **Key 3**: Adjust auto-stop timer threshold (`0–15`).

---

## Hardware Pinout

| Peripheral | Pin(s) | Description |
| :--- | :--- | :--- |
| **DC Fan Motor (PWM)** | `P1.0` | Software PWM output via Timer1 ISR |
| **Gear Indicator LEDs** | `P2.0`, `P2.1`, `P2.2` | Active-low 3-level gear indicators |
| **LCD1602 Control** | `P2.6` (RS), `P2.5` (RW), `P2.7` (EN), `P0` (D0–D7) | 16×2 character LCD interface |
| **Independent Keys** | `P3.0`–`P3.3` | Debounced key inputs (`Drivers/Key.c`) |

---

## Repository Structure

```text
c51-smart-fan-controller/
├── main.c                  # Application state machine, key handling & Timer0 auto-stop ISR
├── Drivers/                # Used 8051 peripheral drivers (Delay, Key, LCD1602, Motor, Timer0, Timer1)
├── Project.uvproj          # Keil C51 uVision project
├── Project.code-workspace  # VS Code EIDE workspace
├── .eide/                  # EIDE build configuration
├── LICENSE
└── README.md
```

---

## Build Instructions

- **Keil C51**: Open `Project.uvproj` in Keil uVision (C51 toolchain) and build.
- **VS Code + EIDE**: Open `Project.code-workspace`, configure your local Keil C51 toolchain path in EIDE settings, and build.

## Notes

- During contest demo testing, `Timer0_Routine()` increments `Hour` every 1 second for rapid verification of the auto-shutoff logic; uncomment the standard `Sec -> Min -> Hour` cascade in `main.c` for real-time operation.

## License & Attribution

- **Third-Party Drivers (`Drivers/`)**: All peripheral drivers in `Drivers/` (`Delay.c/.h`, `Key.c/.h`, `LCD1602.c/.h`, `Motor.c/.h`, `Timer0.c/.h`, `Timer1.c/.h`) are sourced from or modified from **Jiangxie Technology (江协科技)** 8051 educational tutorial code ([https://jiangxiekeji.com/download.html](https://jiangxiekeji.com/download.html)). These drivers are openly shared by Jiangxie Technology for learning and project use, with copyright retained by Jiangxie Technology (not re-licensed under MIT).
- **Author's Code**: The **MIT License** in [LICENSE](LICENSE) applies **only** to the author's original application control logic and UI integration in `main.c` (plus original modifications).