#include "DIO_Interface.h"

void DIO_DirectionSelectforPin(const uint8_t GroupName , const uint8_t PinNo,const uint8_t DirectionState)
{
    if(GroupName>=DIO_GroupA&&GroupName<=DIO_GroupD)
    {
        if(PinNo>=DIO_Pin0&&PinNo<=DIO_Pin7)
        {
            if(DirectionState==DIO_Outputfor1Pin)
            {
                
                switch(GroupName)
                {
                    case DIO_GroupA: SetBit(DDRA_Reg,PinNo);break;
                    case DIO_GroupB: SetBit(DDRB_Reg,PinNo);break;
                    case DIO_GroupC: SetBit(DDRC_Reg,PinNo);break;
                    case DIO_GroupD: SetBit(DDRD_Reg,PinNo);break;
                    default:break;
                }
            }
            else if (DirectionState==DIO_Inputfor1Pin)
            {
                
                switch(GroupName)
                {
                    case DIO_GroupA: ClearBit(DDRA_Reg,PinNo);break;
                    case DIO_GroupB: ClearBit(DDRB_Reg,PinNo);break;
                    case DIO_GroupC: ClearBit(DDRC_Reg,PinNo);break;
                    case DIO_GroupD: ClearBit(DDRD_Reg,PinNo);break;
                    default:break;
                }
            }
            else
            {
                
            }
        }
        else
        {
            
        }
    }
    else
    {
        
    }
}
void DIO_DirectionSelectforGroup(const uint8_t GroupName,  const uint8_t DirectionState)
{
 switch(GroupName)
 {
    case DIO_GroupA:DDRA_Reg=DirectionState;break;
    case DIO_GroupB:DDRB_Reg=DirectionState;break;
    case DIO_GroupC:DDRC_Reg=DirectionState;break;
    case DIO_GroupD:DDRD_Reg=DirectionState;break;
    default:break;
 }   
}

void DIO_WritePin(const uint8_t GroupName , const uint8_t PinNo,const uint8_t OutputValue)
{
    if(GroupName>=DIO_GroupA&&GroupName<=DIO_GroupD)
    {
        if(PinNo>=DIO_Pin0&&PinNo<=DIO_Pin7)
        {   
            if(OutputValue==DIO_Highfor1Pin)
            {
                
                switch(GroupName)
                {
                    case DIO_GroupA:SetBit(PORTA_Reg,PinNo);break;
                    case DIO_GroupB:SetBit(PORTB_Reg,PinNo);break;
                    case DIO_GroupC:SetBit(PORTC_Reg,PinNo);break;
                    case DIO_GroupD:SetBit(PORTD_Reg,PinNo);break;
                    default:break;
                }
            }
            else if(OutputValue==DIO_Lowfor1Pin)
            {
                
                switch(GroupName)
                {
                    case DIO_GroupA:ClearBit(PORTA_Reg,PinNo);break;
                    case DIO_GroupB:ClearBit(PORTB_Reg,PinNo);break;
                    case DIO_GroupC:ClearBit(PORTC_Reg,PinNo);break;
                    case DIO_GroupD:ClearBit(PORTD_Reg,PinNo);break;
                    default:break;
                }  
            }
            else
            {

            }
        }
        else
        {

        }
    }
    else
    {

    }
}
void DIO_WriteGroup(const uint8_t GroupName,  const uint8_t OutputValue)
{
    switch(GroupName)
    {
        case DIO_GroupA:PORTA_Reg=OutputValue;break;
        case DIO_GroupB:PORTB_Reg=OutputValue;break;
        case DIO_GroupC:PORTC_Reg=OutputValue;break;
        case DIO_GroupD:PORTD_Reg=OutputValue;break;
        
    }
}

void DIO_ReadPin(const uint8_t GroupName , const uint8_t PinNo, uint8_t *InputState)
{
    if(InputState!=NULL)
    {
        if(PinNo<=DIO_Pin7)
        {
            switch(GroupName)
            {
                case DIO_GroupA:*InputState=ReadBit(PINA_Reg,PinNo);break;
                case DIO_GroupB:*InputState=ReadBit(PINB_Reg,PinNo);break;
                case DIO_GroupC:*InputState=ReadBit(PINC_Reg,PinNo);break;
                case DIO_GroupD:*InputState=ReadBit(PIND_Reg,PinNo);break;
                default:*InputState=0xFF;
            }
        }
        else
        {
            *InputState=0xFF;
        }
    }
    else
    {
        *InputState=0xFF;
    }

}

void DIO_ReadGroup(const uint8_t GroupName , uint8_t *InputState)
{
    
}

void DIO_TogglePin(const uint8_t GroupName , const uint8_t PinNo)
{
       if ((GroupName <= DIO_GroupD) &&
        (PinNo <= DIO_Pin7))
    {
        switch (GroupName)
        {
        case DIO_GroupA:
            ToggleBit(PORTA_Reg, PinNo);
            break;

        case DIO_GroupB:
            ToggleBit(PORTB_Reg, PinNo);
            break;

        case DIO_GroupC:
            ToggleBit(PORTC_Reg, PinNo);
            break;

        case DIO_GroupD:
            ToggleBit(PORTD_Reg, PinNo);
            break;

        default:
            
            break;
        }
    }
    else
    {
        
    }
}
void DIO_ToggleGroup(const uint8_t GroupName )
{
    
}