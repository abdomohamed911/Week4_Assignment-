#include "T0_Interface.h"
#include <stddef.h>

static void (*T0_OVFCallBack)(void)  = NULL;
static void (*T0_CompCallBack)(void) = NULL;

void T0_Init(const T0_Config_t *Config)
{
    if(Config!=NULL)
    {
        uint8_t TCCR0_Temp=0;
        
        TCCR0_Temp = (uint8_t)((TCCR0_Temp & (uint8_t)~TCCR0_ModeMask) | (uint8_t)Config->Mode);
        
        TCCR0_Temp = (uint8_t)((TCCR0_Temp & (uint8_t)~TCCR0_ComMask) | (uint8_t)Config->OC0Mode);
        
        OCR0_Reg = Config->CompareValue;
        
        if(Config->OVFInterrupt==T0_InterruptEnable)
        {
            SetBit(TIMSK_Reg,Bit_T0_TOIE0);
        }
        else
        {
            ClearBit(TIMSK_Reg,Bit_T0_TOIE0);
        }
        
        if(Config->CompInterrupt==T0_InterruptEnable)
        {
            SetBit(TIMSK_Reg,Bit_T0_OCIE0);
        }
        else
        {
            ClearBit(TIMSK_Reg,Bit_T0_OCIE0);
        }
        
        TCCR0_Temp = (uint8_t)((TCCR0_Temp & (uint8_t)~TCCR0_ClockMask) | (uint8_t)Config->Prescaler);
        TCCR0_Reg=TCCR0_Temp;
    }
    else
    {
        
    }
}

void T0_SetCompareValue(uint8_t Value)
{
    OCR0_Reg = Value;
}

uint8_t T0_GetCounterValue(void)
{
    return TCNT0_Reg;
}

void T0_SetCounterValue(uint8_t Value)
{
    TCNT0_Reg = Value;
}

void T0_SetOVFCallBack(void (*PF)(void))
{
    T0_OVFCallBack = PF;
}

void T0_SetCompareCallBack(void (*PF)(void))
{
    T0_CompCallBack = PF;
}

void __vector_10() 
{
    if(T0_CompCallBack!=NULL)
    {
        T0_CompCallBack();
    }
    else
    {
        
    }
}

void __vector_11() 
{
    if(T0_OVFCallBack!=NULL)
    {
        T0_OVFCallBack();
    }
    else
    {
        
    }
}