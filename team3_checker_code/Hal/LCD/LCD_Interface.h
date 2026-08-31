/**
 * @file LCD_Interface.h
 * @author Hesham Ahmed
 * @brief LCD Driver Interface
 * @version 0.1
 * @date 2026-08-25
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef LCD_INTERFACE
#define LCD_INTERFACE

#include <stdint.h>
#include <util/delay.h>
#include "../../Common/BitMath.h"
#include "../../Common/Definition.h"
#include "../../Mcal/DIO/DIO_Interface.h"

#include "LCD_Private.h"
#include "LCD_Config.h"

void LCD_Init(void);
void LCD_SendCommand(uint8_t Command);
void LCD_WriteCharacter(uint8_t Character);
void LCD_WriteString(const char *String);
void LCD_MoveTo(uint8_t LineNo, uint8_t DigitNo);
void LCD_Clear(void);
void LCD_WriteNumber(int32_t Number);
void LCD_StoreSpecialCharacter(const uint8_t *SpecialCharacter, uint8_t Location);

#endif /* LCD_INTERFACE */
