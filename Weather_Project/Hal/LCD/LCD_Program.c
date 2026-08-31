#include "LCD_Interface.h"

void LCD_Init()
{

    
    
    DIO_DirectionSelectforPin(RSGroup,RSPin,DIO_Outputfor1Pin);
    
    DIO_DirectionSelectforPin(RWGroup,RWPin,DIO_Outputfor1Pin);
    
    DIO_DirectionSelectforPin(EGroup,EPin,DIO_Outputfor1Pin);
    #if LCD_TypeMode==Lcd_8bitMode
        
        DIO_DirectionSelectforGroup(DataGroup,DIO_Outputfor1Group);

        
        
        _delay_ms(35);
        
        
        
        LCD_SendCommand(Lcd_FunctionSet);
        
        _delay_ms(1);
        
        LCD_SendCommand(Lcd_DisplayOnOFF);
        
        _delay_ms(1);
        
        LCD_SendCommand(Lcd_ClearScreen);
        
        _delay_ms(2);
        
        LCD_SendCommand(Lcd_EntryMode);
        
        _delay_ms(1);
    #elif LCD_TypeMode==Lcd_4bitMode
        /4BitModeInit
    #endif 
    
}
void LCD_SendCommand(uint8_t Command)
{
    #if LCD_TypeMode==Lcd_8bitMode
        
        DIO_WritePin(RSGroup,RSPin,DIO_Lowfor1Pin);
        
        DIO_WritePin(RWGroup,RWPin,DIO_Lowfor1Pin);
        
        DIO_WriteGroup(DataGroup,Command);
        
        DIO_WritePin(EGroup,EPin,DIO_Highfor1Pin);
        
        
        DIO_WritePin(EGroup,EPin,DIO_Lowfor1Pin);
    #elif LCD_TypeMode==Lcd_4bitMode
        
    #endif 
}

void LCD_WriteCharacter(uint8_t Character)
{
    #if LCD_TypeMode==Lcd_8bitMode
        
        DIO_WritePin(RSGroup,RSPin,DIO_Highfor1Pin);
        
        DIO_WritePin(RWGroup,RWPin,DIO_Lowfor1Pin);
        
        DIO_WriteGroup(DataGroup,Character);
        
        DIO_WritePin(EGroup,EPin,DIO_Highfor1Pin);
        
        
        DIO_WritePin(EGroup,EPin,DIO_Lowfor1Pin);
    #elif LCD_TypeMode==Lcd_4bitMode
        
    #endif 
}

void LCD_WriteString(uint8_t *String)
{
    if(String!=NULL)
    {
        uint8_t Index = 0 ;
        while(String[Index]!=NULLChar)
        {
            LCD_WriteCharacter(String[Index]);
            Index++; 
        }
    }
}

void LCD_MoveTo(uint8_t LineNo,uint8_t DigitNo)
{
    
    uint8_t DDRAM_Address = 0 ;
    switch(LineNo)
    {
        case Lcd_Line1: DDRAM_Address=Lcd_Lin1Address+DigitNo;break;
        case Lcd_Line2: DDRAM_Address=Lcd_Lin2Address+DigitNo;break; 
        default:break;
    }
    LCD_SendCommand(Lcd_SetDDRAMCommand|DDRAM_Address);
    _delay_ms(1);
}

void LCD_WriteNumber(int32_t Number)
{
    uint8_t NumberDigits[10]={0};
    uint8_t Index = 0 ;
    uint8_t Counter = 0 ;
    if(Number==0)
    {
        LCD_WriteCharacter('0');
        return ;
    }
    if(Number<0)
    {
       LCD_WriteCharacter('-');
       Number = Number * -1 ; 
    }
    while(Number!=0)
    {
        
        NumberDigits[Index] = (Number %10)+'0';
        Number=Number/10;
        Index++;
    }
    for(Counter=Index;Counter>=0;Counter--)
    {
        LCD_WriteCharacter(NumberDigits[Counter-1]);
    }
}

void LCD_StoreSpecialCharacter(uint8_t *SpecialCharacter,uint8_t Location)
{
    if(Location<8)
    {
        uint8_t CGRAM_Address = Location*8;
        LCD_SendCommand(0x40|CGRAM_Address); 
        uint8_t Index = 0 ;
        for(Index=0;Index<8;Index++)
        {
            LCD_WriteCharacter(SpecialCharacter[Index]);
        }
        LCD_MoveTo(Lcd_Line1,0);
    }
}