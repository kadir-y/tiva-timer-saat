# tiva-timer-clock – Digital Clock on LCD with Timer Interrupt (TM4C123)

A digital clock in `HH:MM:SS` format on a 16x2 LCD, driven by the Timer0A peripheral and its interrupt on the TM4C123GH6PM.

![Tiva C LaunchPad showing the digital clock on a 16x2 LCD](docs/hardware.jpg)

*Running on the board: `02:00:01`, just after the `01:59:57` hour rollover test.*

## What it does

- Sets the system clock to 40 MHz (PLL, 16 MHz crystal).
- **Timer0A** runs in periodic mode and fires an interrupt every second; the handler advances seconds/minutes/hours and updates line 2 of the LCD.
- To test the rollovers, the clock is set to `00:00:57`, `01:59:57` and `23:59:57` in turn (minute, hour and day rollovers).

## LCD wiring (16x2, 4-bit mode)

| LCD | TM4C123 |
|-----|---------|
| RS  | PB0 |
| E   | PB1 |
| D4  | PB4 |
| D5  | PB5 |
| D6  | PB6 |
| D7  | PB7 |
| RW  | GND |

## Files

| File | Description |
|------|-------------|
| `main.c` | Main program |
| `lcd.c` / `lcd.h` | 4-bit HD44780 LCD driver (`LCD_Init`, `LCD_Print`, `LCD_GoTo`, `LCD_Clear`, scrolling text) |
| `lib.c` / `lib.h` | Delay helpers (`delay_ms`, `delay_us`) |
| `tm4c123gh6pm_startup_ccs.c` | Startup code and interrupt vector table |
| `tm4c123gh6pm.cmd` | Linker command file |
| `targetConfigs/` | Target / debug connection settings |

## Requirements

- **Board:** Texas Instruments Tiva C LaunchPad (EK-TM4C123GXL, TM4C123GH6PM)
- **IDE:** Code Composer Studio 12.8 (TI ARM compiler 20.2.7.LTS)
- **Library:** TivaWare C Series 2.2.0.295 (`C:\ti\TivaWare_C_Series-2.2.0.295`)

## Build and run

1. Clone the repository: `git clone <repo-url>`
2. In CCS, import the folder with **File → Import → Code Composer Studio → CCS Projects**.
3. If TivaWare is installed somewhere else, update the *Include Options* and *File Search Path* entries in the project properties.
4. Build with **Build** (Ctrl+B), then flash the board with **Debug** (F11).
