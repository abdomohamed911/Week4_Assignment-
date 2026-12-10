# Week4_Assignment-

Layered bare-metal C firmware for the **AVR ATmega32 at 16 MHz**, written for the NTI embedded course (week 4). Two separate projects sit in the repo:

| Folder | What it does |
|---|---|
| `Weather_Project/` | A timer-driven scheduler demo: LED toggle, buzzer toggle, a 7-segment counter, two button handlers and LED brightness on a PWM timer. The `Hal/LM35` and `Hal/LDR` drivers are in the tree but the application never reads them, so despite the name it does not measure temperature or light. |
| `team3_checker_code/` | A password-based security and control system. 4-digit PIN from a 4x4 keypad (default `1234`), "Access Granted" opens a menu for DC motor direction, a 4-LED animation and logout, 3 wrong tries lock the system with the buzzer on, and a 7-segment display shows the failed-attempt count. |

## Target

- MCU: **ATmega32**, 16 MHz. Both `Common/Definition.h` files set `__AVR_ATmega32__` and `F_CPU 16000000UL`.
- The register map is written by hand in `Mcal/Atmega32Register.h` (fixed addresses such as `SREG_Reg` at `0x5F`), so the code does not include `<avr/io.h>`. Only `<avr/interrupt.h>` (for `sei` and the ISR macros) and `<util/delay.h>` come from the AVR toolchain.
- No specific development board is recorded in the repo. The pin assignments in each `App/App_Config.h` are the only wiring information: for example `team3_checker_code` puts the buzzer on PB4, the motor on PB5/PB6 and four LEDs on PB0-PB3.

## Layers

Both projects use the same four layers:

```
main.c
  App/       Application logic. App_Program.c holds the state machine (team3) or the
             tick-flag scheduler (Weather), App_Config.h holds pin and timing config.
  Hal/       Hardware drivers on top of Mcal: LCD, KeyPad, Button, Buzzer, LED,
             Segment, DC_Motor, LM35, LDR. Each has _Interface.h, _Config.h,
             _Private.h and _Program.c.
  Mcal/      Microcontroller drivers: DIO, ADC, EXTI, GIE, Timer0, Timer1, Timer2,
             plus Atmega32Register.h.
  Common/    BitMath.h (bit macros) and Definition.h (MCU, F_CPU, NULL).
```

Each driver is split into interface, config, private and program files, and only the interface headers are included from other layers.

## Toolchain

avr-gcc (the AVR GCC toolchain, as shipped with Microchip Studio / Atmel Studio or `gcc-avr` on Linux). A single translation unit can be compiled with:

```bash
avr-gcc -mmcu=atmega32 -DF_CPU=16000000UL -Os -Iteam3_checker_code \
        team3_checker_code/main.c \
        team3_checker_code/App/App_Program.c \
        team3_checker_code/Mcal/DIO/DIO_Program.c \
        ... \
        -o team3_checker.hex
```

`main.c` includes `App/App_Interface.h` and the layer headers are included relative to each other, so the project root has to be on the include path (`-I`) and every `*_Program.c` has to be listed.

## Build status: there are no project files in this repo

There is no `.atsln`, `.cproj`, `.ioc`, `Makefile`, linker script or fuse setting committed, and none of them can be regenerated from what is here: the only build settings recorded anywhere are the MCU and `F_CPU` in `Common/Definition.h`. An earlier commit also carried the compiled `Weather_Project.hex`, `team3_checker.hex` and the SimulIDE circuit used to simulate them (`Weather_Project.simu`); those were deleted in commit `d11aa3d`, so there is no runnable artifact left either.

To build this you have to create the project yourself, in Microchip Studio (ATmega32, 16 MHz, all `*_Program.c` files added, project root as an include path) or as a Makefile around the `avr-gcc` command above. Nothing in the repo proves the current sources compile: there is no build script and no CI. All `#include "..."` paths do resolve inside the tree.

## Videos

`Weather_Project/20260831-1148-26.2480030.mp4` and `team3_checker_code/20260830-2342-04.4086776.mp4` are screen recordings of the simulations, about 20 MB and 29 MB. They are the only record of either project running.

## License

No license file is included.
