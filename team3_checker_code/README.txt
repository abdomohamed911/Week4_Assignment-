============================================
 team3_checker - Security / Pass-Checker
 ATmega32 project (Source Code + Test Sim)
============================================

WHAT THIS IS
------------
A password-based security & control system for the ATmega32.
It is a renamed/reworked version of a reference pass-checker
so the identifiers, variable names and file layouts differ while
the behaviour stays the same.

FEATURES
--------
- 4-digit password entry via 4x4 matrix keypad (default PIN: 1234)
- "Access Granted" -> main control menu
   1 : DC motor ClockWise
   2 : DC motor CounterClockWise
   3 : DC motor Stop
   4 : 4x LED animation
   C : Logout / lock back to password entry
- Wrong password -> buzzer beep + "Tries Left" (3 tries max)
- 3 wrong attempts -> SYSTEM BLOCKED (buzzer stays on)
- 7-segment display shows the number of wrong attempts

FILE LAYOUT
-----------
  main.c              Program entry point
  App/                Application logic (state machine)
  Common/             Bit math + definitions
  Hal/                LCD, KeyPad, LED, Buzzer, DC_Motor, Segment, Button
  Mcal/               DIO, EXTI, GIE drivers + ATmega32 registers
  test/               SimulIDE circuit + compiled hex (testing only)

BUILDING (optional, if you change the source)
---------------------------------------------
avr-gcc  (ATmega32 @ 16 MHz):
  avr-gcc -mmcu=atmega32 -DF_CPU=16000000UL -Os <sources> -o team3_checker.hex
  (a prebuilt team3_checker.hex is already included in test/)

RUNNING THE SIMULATION TEST
---------------------------
1. Open SimulIDE
2. Open  test/team3_checker.simu
3. Press the Power / Run button
4. On the on-screen keypad press: 1 2 3 4  then = (or #)
5. Observe "Access Granted" + control menu
   - 1 = motor CW, 2 = motor CCW, 3 = stop, 4 = LED animation
   - C = lock
   - Wrong PIN beeps and shows tries left; 3 fails blocks the system.

PIN MAPPING (matches App_Config.h)
----------------------------------
  Keypad rows : PA0 PA1 PA2 PA3
  Keypad cols : PA4 PA5 PA6 PA7
  LCD (4-bit) : RS=PD0 RW=PD1 EN=PD2  D4=PD4 D5=PD5 D6=PD6 D7=PD7
  Buzzer (NPN): PB4
  DC Motor    : PB5 (IN1)  PB6 (IN2)  via L298N
  LEDs        : PB0 PB1 PB2 PB3
  7-Segment   : PORT C (a..g = PC0..PC6), common cathode

============================================
