#include "EXTI_Interface.h"

void EXTI_Init(uint8_t InterruptNumber,uint8_t SensControl)
{
    if(InterruptNumber==EXTI0) 
    {
        if(SensControl== EXTI_LowLevel)
        {
            ClearBit(MCUCR_Reg,Bit_ISC00);
            ClearBit(MCUCR_Reg,Bit_ISC01);
        }
        else if (SensControl==EXTI_AnyLogic)
        {
            SetBit  (MCUCR_Reg,Bit_ISC00);
            ClearBit(MCUCR_Reg,Bit_ISC01);
        }
        else if (SensControl==EXTI_Falling)
        {
            ClearBit(MCUCR_Reg,Bit_ISC00);
            SetBit(MCUCR_Reg,Bit_ISC01);
        }
        else if (SensControl==EXTI_Rising)
        {
            SetBit(MCUCR_Reg,Bit_ISC00);
            SetBit(MCUCR_Reg,Bit_ISC01);
        }
        else
        {

        }
        
        
        SetBit(GICR_Reg,Bit_INT0);
    }
    else if(InterruptNumber==EXTI1)
    {

    }
    else if (InterruptNumber==EXTI2)
    {

    }
    else
    {
        
    }
}
void EXTI_Disable(uint8_t InterruptNumber)
{
    if(InterruptNumber==EXTI0)
    {
        ClearBit(GICR_Reg,Bit_INT0);
    }
    else if(InterruptNumber==EXTI1)
    {
        ClearBit(GICR_Reg,Bit_INT1);
    }
    else if(InterruptNumber==EXTI2)
    {
        ClearBit(GICR_Reg,Bit_INT2);
    }
    else
    {

    }
}

void __vector_2()  {}