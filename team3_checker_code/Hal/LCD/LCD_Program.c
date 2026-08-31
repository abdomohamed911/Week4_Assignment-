/**
 * @file LCD_Program.c
 * @author Hesham Ahmed
 * @brief LCD Driver Implementation supporting 4-bit and 8-bit modes
 * @version 0.1
 * @date 2026-08-25
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "LCD_Interface.h"

#if LCD_TypeMode == Lcd_4bitMode
static void LCD_Send4Bits(uint8_t Data)
{
    DIO_WritePin(LCD_D4_Group, LCD_D4_Pin, ReadBit(Data, 0));
    DIO_WritePin(LCD_D5_Group, LCD_D5_Pin, ReadBit(Data, 1));
    DIO_WritePin(LCD_D6_Group, LCD_D6_Pin, ReadBit(Data, 2));
    DIO_WritePin(LCD_D7_Group, LCD_D7_Pin, ReadBit(Data, 3));
}

static void LCD_EnablePulse(void)
{
    DIO_WritePin(EGroup, EPin, DIO_Highfor1Pin);
    _delay_ms(1);
    DIO_WritePin(EGroup, EPin, DIO_Lowfor1Pin);
    _delay_ms(1);
}
#endif

void LCD_Init(void)
{
    /* Set Control Pins as Output */
    DIO_DirectionSelectforPin(RSGroup, RSPin, DIO_Outputfor1Pin);
    DIO_DirectionSelectforPin(RWGroup, RWPin, DIO_Outputfor1Pin);
    DIO_DirectionSelectforPin(EGroup, EPin, DIO_Outputfor1Pin);

#if LCD_TypeMode == Lcd_8bitMode
    /* Set 8-bit Data Group as Output */
    DIO_DirectionSelectforGroup(DataGroup, DIO_Outputfor1Group);

    _delay_ms(35);
    LCD_SendCommand(Lcd_FunctionSet);
    _delay_ms(1);
    LCD_SendCommand(Lcd_DisplayOnOFF);
    _delay_ms(1);
    LCD_SendCommand(Lcd_ClearScreen);
    _delay_ms(2);
    LCD_SendCommand(Lcd_EntryMode);
    _delay_ms(1);

#elif LCD_TypeMode == Lcd_4bitMode
    /* Set 4-bit Data Pins as Output */
    DIO_DirectionSelectforPin(LCD_D4_Group, LCD_D4_Pin, DIO_Outputfor1Pin);
    DIO_DirectionSelectforPin(LCD_D5_Group, LCD_D5_Pin, DIO_Outputfor1Pin);
    DIO_DirectionSelectforPin(LCD_D6_Group, LCD_D6_Pin, DIO_Outputfor1Pin);
    DIO_DirectionSelectforPin(LCD_D7_Group, LCD_D7_Pin, DIO_Outputfor1Pin);

    _delay_ms(40);

    /* Send sequence to ensure 4-bit mode initialization */
    DIO_WritePin(RSGroup, RSPin, DIO_Lowfor1Pin);
    DIO_WritePin(RWGroup, RWPin, DIO_Lowfor1Pin);

    LCD_Send4Bits(0x03);
    LCD_EnablePulse();
    _delay_ms(5);

    LCD_Send4Bits(0x03);
    LCD_EnablePulse();
    _delay_ms(1);

    LCD_Send4Bits(0x03);
    LCD_EnablePulse();
    _delay_ms(1);

    LCD_Send4Bits(0x02); /* Set to 4-bit interface */
    LCD_EnablePulse();
    _delay_ms(2);

    /* Standard Configuration */
    LCD_SendCommand(Lcd_FunctionSet);
    _delay_ms(1);
    LCD_SendCommand(Lcd_DisplayOnOFF);
    _delay_ms(1);
    LCD_SendCommand(Lcd_ClearScreen);
    _delay_ms(2);
    LCD_SendCommand(Lcd_EntryMode);
    _delay_ms(1);
#endif
}

void LCD_SendCommand(uint8_t Command)
{
    DIO_WritePin(RSGroup, RSPin, DIO_Lowfor1Pin);
    DIO_WritePin(RWGroup, RWPin, DIO_Lowfor1Pin);

#if LCD_TypeMode == Lcd_8bitMode
    DIO_WriteGroup(DataGroup, Command);
    DIO_WritePin(EGroup, EPin, DIO_Highfor1Pin);
    _delay_ms(1);
    DIO_WritePin(EGroup, EPin, DIO_Lowfor1Pin);
    _delay_ms(1);
#elif LCD_TypeMode == Lcd_4bitMode
    /* Send High Nibble */
    LCD_Send4Bits((Command >> 4) & 0x0F);
    LCD_EnablePulse();

    /* Send Low Nibble */
    LCD_Send4Bits(Command & 0x0F);
    LCD_EnablePulse();
#endif
}

void LCD_WriteCharacter(uint8_t Character)
{
    DIO_WritePin(RSGroup, RSPin, DIO_Highfor1Pin);
    DIO_WritePin(RWGroup, RWPin, DIO_Lowfor1Pin);

#if LCD_TypeMode == Lcd_8bitMode
    DIO_WriteGroup(DataGroup, Character);
    DIO_WritePin(EGroup, EPin, DIO_Highfor1Pin);
    _delay_ms(1);
    DIO_WritePin(EGroup, EPin, DIO_Lowfor1Pin);
    _delay_ms(1);
#elif LCD_TypeMode == Lcd_4bitMode
    /* Send High Nibble */
    LCD_Send4Bits((Character >> 4) & 0x0F);
    LCD_EnablePulse();

    /* Send Low Nibble */
    LCD_Send4Bits(Character & 0x0F);
    LCD_EnablePulse();
#endif
}

void LCD_WriteString(const char *String)
{
    if (String != NULL)
    {
        uint8_t Index = 0;
        while (String[Index] != '\0')
        {
            LCD_WriteCharacter((uint8_t)String[Index]);
            Index++;
        }
    }
}

void LCD_MoveTo(uint8_t LineNo, uint8_t DigitNo)
{
    uint8_t DDRAM_Address = 0;
    switch (LineNo)
    {
        case Lcd_Line1:
            DDRAM_Address = Lcd_Lin1Address + DigitNo;
            break;
        case Lcd_Line2:
            DDRAM_Address = Lcd_Lin2Address + DigitNo;
            break;
        default:
            return;
    }
    LCD_SendCommand(Lcd_SetDDRAMCommand | DDRAM_Address);
    _delay_ms(1);
}

void LCD_Clear(void)
{
    LCD_SendCommand(Lcd_ClearScreen);
    _delay_ms(2);
}

void LCD_WriteNumber(int32_t Number)
{
    uint8_t NumberDigits[11];
    uint8_t Index = 0;

    if (Number == 0)
    {
        LCD_WriteCharacter('0');
        return;
    }

    if (Number < 0)
    {
        LCD_WriteCharacter('-');
        Number = -Number;
    }

    while (Number > 0)
    {
        NumberDigits[Index++] = (uint8_t)((Number % 10) + '0');
        Number /= 10;
    }

    while (Index > 0)
    {
        LCD_WriteCharacter(NumberDigits[--Index]);
    }
}

void LCD_StoreSpecialCharacter(const uint8_t *SpecialCharacter, uint8_t Location)
{
    if (Location < 8 && SpecialCharacter != NULL)
    {
        uint8_t CGRAM_Address = Location * 8;
        uint8_t Index;

        LCD_SendCommand(0x40 | CGRAM_Address); /* Go To CGRAM */

        for (Index = 0; Index < 8; Index++)
        {
            LCD_WriteCharacter(SpecialCharacter[Index]);
        }

        LCD_MoveTo(Lcd_Line1, 0); /* Back to DDRAM */
    }
}
