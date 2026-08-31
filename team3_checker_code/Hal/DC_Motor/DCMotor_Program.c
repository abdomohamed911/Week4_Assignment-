/**
 * @file DCMotor_Program.c
 * @author Hesham Ahmed
 * @brief DC Motor Driver Implementation
 * @version 0.1
 * @date 2026-08-28
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "DCMotor_Interface.h"

void DCMotor_Init(uint8_t MotorGroupA, uint8_t MotorPinA, uint8_t MotorGroupB, uint8_t MotorPinB)
{
    DIO_DirectionSelectforPin(MotorGroupA, MotorPinA, DIO_Outputfor1Pin);
    DIO_DirectionSelectforPin(MotorGroupB, MotorPinB, DIO_Outputfor1Pin);
    DIO_WritePin(MotorGroupA, MotorPinA, DCMOTOR_STOP_PIN_A_LOGIC);
    DIO_WritePin(MotorGroupB, MotorPinB, DCMOTOR_STOP_PIN_B_LOGIC);
}

void DCMotor_SetDirection(uint8_t MotorGroupA, uint8_t MotorPinA, uint8_t MotorGroupB, uint8_t MotorPinB, DCMotor_Direction_t Direction)
{
    switch (Direction)
    {
        case DCMOTOR_CW:
            DIO_WritePin(MotorGroupA, MotorPinA, DCMOTOR_CW_PIN_A_LOGIC);
            DIO_WritePin(MotorGroupB, MotorPinB, DCMOTOR_CW_PIN_B_LOGIC);
            break;

        case DCMOTOR_CCW:
            DIO_WritePin(MotorGroupA, MotorPinA, DCMOTOR_CCW_PIN_A_LOGIC);
            DIO_WritePin(MotorGroupB, MotorPinB, DCMOTOR_CCW_PIN_B_LOGIC);
            break;

        case DCMOTOR_BRAKE:
            DIO_WritePin(MotorGroupA, MotorPinA, DCMOTOR_BRAKE_PIN_A_LOGIC);
            DIO_WritePin(MotorGroupB, MotorPinB, DCMOTOR_BRAKE_PIN_B_LOGIC);
            break;

        case DCMOTOR_STOP:
        default:
            DIO_WritePin(MotorGroupA, MotorPinA, DCMOTOR_STOP_PIN_A_LOGIC);
            DIO_WritePin(MotorGroupB, MotorPinB, DCMOTOR_STOP_PIN_B_LOGIC);
            break;
    }
}

void DCMotor_RotateCW(uint8_t MotorGroupA, uint8_t MotorPinA, uint8_t MotorGroupB, uint8_t MotorPinB)
{
    DCMotor_SetDirection(MotorGroupA, MotorPinA, MotorGroupB, MotorPinB, DCMOTOR_CW);
}

void DCMotor_RotateCCW(uint8_t MotorGroupA, uint8_t MotorPinA, uint8_t MotorGroupB, uint8_t MotorPinB)
{
    DCMotor_SetDirection(MotorGroupA, MotorPinA, MotorGroupB, MotorPinB, DCMOTOR_CCW);
}

void DCMotor_Stop(uint8_t MotorGroupA, uint8_t MotorPinA, uint8_t MotorGroupB, uint8_t MotorPinB)
{
    DCMotor_SetDirection(MotorGroupA, MotorPinA, MotorGroupB, MotorPinB, DCMOTOR_STOP);
}

void DCMotor_Brake(uint8_t MotorGroupA, uint8_t MotorPinA, uint8_t MotorGroupB, uint8_t MotorPinB)
{
    DCMotor_SetDirection(MotorGroupA, MotorPinA, MotorGroupB, MotorPinB, DCMOTOR_BRAKE);
}

/* Structure-Based API */

void DCMotor_Init_Struct(const DCMotor_t *Copy_pMotor)
{
    if (Copy_pMotor != NULL)
    {
        DCMotor_Init(Copy_pMotor->MotorPortA, Copy_pMotor->MotorPinA,
                     Copy_pMotor->MotorPortB, Copy_pMotor->MotorPinB);
    }
}

void DCMotor_SetDirection_Struct(const DCMotor_t *Copy_pMotor, DCMotor_Direction_t Direction)
{
    if (Copy_pMotor != NULL)
    {
        DCMotor_SetDirection(Copy_pMotor->MotorPortA, Copy_pMotor->MotorPinA,
                             Copy_pMotor->MotorPortB, Copy_pMotor->MotorPinB,
                             Direction);
    }
}

void DCMotor_RotateCW_Struct(const DCMotor_t *Copy_pMotor)
{
    if (Copy_pMotor != NULL)
    {
        DCMotor_RotateCW(Copy_pMotor->MotorPortA, Copy_pMotor->MotorPinA,
                         Copy_pMotor->MotorPortB, Copy_pMotor->MotorPinB);
    }
}

void DCMotor_RotateCCW_Struct(const DCMotor_t *Copy_pMotor)
{
    if (Copy_pMotor != NULL)
    {
        DCMotor_RotateCCW(Copy_pMotor->MotorPortA, Copy_pMotor->MotorPinA,
                          Copy_pMotor->MotorPortB, Copy_pMotor->MotorPinB);
    }
}

void DCMotor_Stop_Struct(const DCMotor_t *Copy_pMotor)
{
    if (Copy_pMotor != NULL)
    {
        DCMotor_Stop(Copy_pMotor->MotorPortA, Copy_pMotor->MotorPinA,
                     Copy_pMotor->MotorPortB, Copy_pMotor->MotorPinB);
    }
}

/* Default Config API */

void DCMotor_InitDefault(void)
{
    DCMotor_Init(DCMOTOR_DEFAULT_PORT_A, DCMOTOR_DEFAULT_PIN_A,
                 DCMOTOR_DEFAULT_PORT_B, DCMOTOR_DEFAULT_PIN_B);
}

void DCMotor_RotateCWDefault(void)
{
    DCMotor_RotateCW(DCMOTOR_DEFAULT_PORT_A, DCMOTOR_DEFAULT_PIN_A,
                     DCMOTOR_DEFAULT_PORT_B, DCMOTOR_DEFAULT_PIN_B);
}

void DCMotor_RotateCCWDefault(void)
{
    DCMotor_RotateCCW(DCMOTOR_DEFAULT_PORT_A, DCMOTOR_DEFAULT_PIN_A,
                      DCMOTOR_DEFAULT_PORT_B, DCMOTOR_DEFAULT_PIN_B);
}

void DCMotor_StopDefault(void)
{
    DCMotor_Stop(DCMOTOR_DEFAULT_PORT_A, DCMOTOR_DEFAULT_PIN_A,
                 DCMOTOR_DEFAULT_PORT_B, DCMOTOR_DEFAULT_PIN_B);
}

void DCMotor_SetDirectionDefault(DCMotor_Direction_t Direction)
{
    DCMotor_SetDirection(DCMOTOR_DEFAULT_PORT_A, DCMOTOR_DEFAULT_PIN_A,
                         DCMOTOR_DEFAULT_PORT_B, DCMOTOR_DEFAULT_PIN_B,
                         Direction);
}
