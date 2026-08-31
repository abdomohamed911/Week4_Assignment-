#include "EXTI_Interface.h"
#include "../../Common/BitMath.h"
#include "../../Common/Definition.h"
#include "../Atmega32Register.h"
#include "EXTI_Config.h"
#include "EXTI_Private.h"

/* Callback function pointers */
static void (*EXTI0_CallBack)(void) = 0;
static void (*EXTI1_CallBack)(void) = 0;

/*API's*/
void EXTI_Init(uint8_t InterruptNumber, uint8_t SensControl)
{
    if (InterruptNumber == EXTI0) /* MCUCR: ISC00, ISC01 */
    {
        if (SensControl == EXTI_LowLevel)
        {
            ClearBit(MCUCR_Reg, Bit_ISC00);
            ClearBit(MCUCR_Reg, Bit_ISC01);
        }
        else if (SensControl == EXTI_AnyLogic)
        {
            SetBit  (MCUCR_Reg, Bit_ISC00);
            ClearBit(MCUCR_Reg, Bit_ISC01);
        }
        else if (SensControl == EXTI_Falling)
        {
            ClearBit(MCUCR_Reg, Bit_ISC00);
            SetBit  (MCUCR_Reg, Bit_ISC01);
        }
        else if (SensControl == EXTI_Rising)
        {
            SetBit(MCUCR_Reg, Bit_ISC00);
            SetBit(MCUCR_Reg, Bit_ISC01);
        }
        /* Enable INT0 in GICR */
        SetBit(GICR_Reg, Bit_INT0);
    }
    else if (InterruptNumber == EXTI1) /* MCUCR: ISC10, ISC11 */
    {
        if (SensControl == EXTI_LowLevel)
        {
            ClearBit(MCUCR_Reg, Bit_ISC10);
            ClearBit(MCUCR_Reg, Bit_ISC11);
        }
        else if (SensControl == EXTI_AnyLogic)
        {
            SetBit  (MCUCR_Reg, Bit_ISC10);
            ClearBit(MCUCR_Reg, Bit_ISC11);
        }
        else if (SensControl == EXTI_Falling)
        {
            ClearBit(MCUCR_Reg, Bit_ISC10);
            SetBit  (MCUCR_Reg, Bit_ISC11);
        }
        else if (SensControl == EXTI_Rising)
        {
            SetBit(MCUCR_Reg, Bit_ISC10);
            SetBit(MCUCR_Reg, Bit_ISC11);
        }
        /* Enable INT1 in GICR */
        SetBit(GICR_Reg, Bit_INT1);
    }
    else if (InterruptNumber == EXTI2)
    {
        if (SensControl == EXTI_Falling)
        {
            ClearBit(MCUCSR_Reg, Bit_ISC2);
        }
        else if (SensControl == EXTI_Rising)
        {
            SetBit(MCUCSR_Reg, Bit_ISC2);
        }
        SetBit(GICR_Reg, Bit_INT2);
    }
    else
    {
        /* Invalid InterruptNumber */
    }
}

void EXTI_Disable(uint8_t InterruptNumber)
{
    if (InterruptNumber == EXTI0)
    {
        ClearBit(GICR_Reg, Bit_INT0);
    }
    else if (InterruptNumber == EXTI1)
    {
        ClearBit(GICR_Reg, Bit_INT1);
    }
    else if (InterruptNumber == EXTI2)
    {
        ClearBit(GICR_Reg, Bit_INT2);
    }
}

void EXTI_SetCallback(uint8_t InterruptNumber, void (*CallBackFunc)(void))
{
    if (InterruptNumber == EXTI0)
    {
        EXTI0_CallBack = CallBackFunc;
    }
    else if (InterruptNumber == EXTI1)
    {
        EXTI1_CallBack = CallBackFunc;
    }
}

/*ISR*/

/*EXTI0 - INT0 vector*/
void __vector_1(void) __attribute__((signal, used));
void __vector_1(void)
{
    if (EXTI0_CallBack != 0)
    {
        EXTI0_CallBack();
    }
}

/*EXTI1 - INT1 vector*/
void __vector_2(void) __attribute__((signal, used));
void __vector_2(void)
{
    if (EXTI1_CallBack != 0)
    {
        EXTI1_CallBack();
    }
}

/* EXTI2 - INT2 vector (uncomment if needed)
void __vector_3(void) __attribute__((signal, used));
void __vector_3(void) {} */
