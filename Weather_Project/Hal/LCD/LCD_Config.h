#ifndef LCD_CONFIG
#define LCD_CONFIG
#define LCD_TypeMode Lcd_8bitMode

#include "../../Mcal/DIO/DIO_Interface.h"

#define RSPin         DIO_Pin0
#define RSGroup       DIO_GroupB

#define RWPin         DIO_Pin1
#define RWGroup       DIO_GroupB

#define EPin         DIO_Pin2
#define EGroup       DIO_GroupB

#if LCD_TypeMode==Lcd_8bitMode
    #define DataGroup   DIO_GroupD  
#elif LCD_TyMode==Lcd_4bitMode
    #define D0Group   DIO_GroupC  
    #define D0Pin     DIO_Pin4
#endif

#define Lcd_FunctionSet  Lcd_8Bit1Line5x8F 

#define Lcd_DisplayOnOFF Lcd_DisplayOnCursorOnBlinkOn

#define Lcd_EntryMode    Lcd_EntryMode_IncNoShift
#endif