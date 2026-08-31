#ifndef LCD_PRIVATE
#define LCD_PRIVATE

#define Lcd_ClearScreen 0x01

#define Lcd_DisplayOff                0x08
#define Lcd_DisplayOnCursorOff        0x0C
#define Lcd_DisplayOnCursorOnBlinkOff 0x0E
#define Lcd_DisplayOnCursorOnBlinkOn  0x0F

#define Lcd_4Bit2Line5x8F  0x28 
#define Lcd_4Bit2Line5x11F 0x2C
#define Lcd_4Bit1Line5x8F  0x20
#define Lcd_4Bit1Line5x11F 0x24
#define Lcd_8Bit2Line5x8F  0x38   
#define Lcd_8Bit2Line5x11F 0x3C        
#define Lcd_8Bit1Line5x8F  0x30    
#define Lcd_8Bit1Line5x11F 0x34

#define Lcd_EntryMode_DecNoShift  0x04
#define Lcd_EntryMode_DecShift    0x05
#define Lcd_EntryMode_IncNoShift  0x06
#define Lcd_EntryMode_IncShift    0x07

#define Lcd_ShiftCursorLeft       0x10
#define Lcd_ShiftCursorRight      0x14
#define Lcd_ShiftDisplayLeft      0x18
#define Lcd_ShiftDisplayRight     0x1C

#define Lcd_8bitMode     1
#define Lcd_4bitMode     2

#define Lcd_Line1        0 
#define Lcd_Line2        1

#define Lcd_Lin1Address 0x00 
#define Lcd_Lin2Address 0x40 

#define Lcd_SetDDRAMCommand 0x80
#endif