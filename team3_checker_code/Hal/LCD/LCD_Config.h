/**
 * @file LCD_Config.h
 * @author Hesham Ahmed
 * @brief LCD Configuration file
 * @version 0.1
 * @date 2026-08-25
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef LCD_CONFIG
#define LCD_CONFIG

#include "../../Mcal/DIO/DIO_Interface.h"

/* Mode options: Lcd_8bitMode or Lcd_4bitMode */
#define LCD_TypeMode          Lcd_4bitMode

/* LCD Control Pins */
#define RSGroup               DIO_GroupD
#define RSPin                 DIO_Pin0

#define RWGroup               DIO_GroupD
#define RWPin                 DIO_Pin1

#define EGroup                DIO_GroupD
#define EPin                  DIO_Pin2

/* 8-bit Data Group */
#if LCD_TypeMode == Lcd_8bitMode
    #define DataGroup         DIO_GroupC
#elif LCD_TypeMode == Lcd_4bitMode
    /* 4-bit Data Pins (D4 to D7) */
    #define LCD_D4_Group      DIO_GroupD
    #define LCD_D4_Pin        DIO_Pin4

    #define LCD_D5_Group      DIO_GroupD
    #define LCD_D5_Pin        DIO_Pin5

    #define LCD_D6_Group      DIO_GroupD
    #define LCD_D6_Pin        DIO_Pin6

    #define LCD_D7_Group      DIO_GroupD
    #define LCD_D7_Pin        DIO_Pin7
#endif

/**
 * Function Set options:
 * Lcd_4Bit2Line5x8F  (0x28)
 * Lcd_4Bit1Line5x8F  (0x20)
 * Lcd_8Bit2Line5x8F  (0x38)
 * Lcd_8Bit1Line5x8F  (0x30)
 */
#if LCD_TypeMode == Lcd_4bitMode
    #define Lcd_FunctionSet   Lcd_4Bit2Line5x8F
#else
    #define Lcd_FunctionSet   Lcd_8Bit2Line5x8F
#endif

/**
 * Display On/Off options:
 * Lcd_DisplayOff                (0x08)
 * Lcd_DisplayOnCursorOff        (0x0C)
 * Lcd_DisplayOnCursorOnBlinkOff (0x0E)
 * Lcd_DisplayOnCursorOnBlinkOn  (0x0F)
 */
#define Lcd_DisplayOnOFF      Lcd_DisplayOnCursorOff

/**
 * Entry Mode options:
 * Lcd_EntryMode_IncNoShift    (0x06)
 * Lcd_EntryMode_DecNoShift    (0x04)
 */
#define Lcd_EntryMode         Lcd_EntryMode_IncNoShift

#endif /* LCD_CONFIG */
