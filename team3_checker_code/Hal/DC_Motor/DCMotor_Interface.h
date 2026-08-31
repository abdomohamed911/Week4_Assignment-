/**
 * @file DCMotor_Interface.h
 * @author Hesham Ahmed
 * @brief DC Motor Driver Interface
 * @version 0.1
 * @date 2026-08-28
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef DC_MOTOR_INTERFACE_H
#define DC_MOTOR_INTERFACE_H

#include <stdint.h>
#include "../../Common/BitMath.h"
#include "../../Common/Definition.h"
#include "../../Mcal/DIO/DIO_Interface.h"
#include "DCMotor_Private.h"
#include "DCMotor_Config.h"

/* Type Definitions */

/**
 * @brief DC Motor Rotation Direction and State
 */
typedef enum
{
    DCMOTOR_STOP  = DCMOTOR_STATE_STOP,
    DCMOTOR_CW    = DCMOTOR_STATE_CW,
    DCMOTOR_CCW   = DCMOTOR_STATE_CCW,
    DCMOTOR_BRAKE = DCMOTOR_STATE_BRAKE
} DCMotor_Direction_t;

/**
 * @brief DC Motor Hardware Configuration Structure
 */
typedef struct
{
    uint8_t MotorPortA;  /**< Port/Group for Terminal A (IN1) */
    uint8_t MotorPinA;   /**< Pin for Terminal A (IN1) */
    uint8_t MotorPortB;  /**< Port/Group for Terminal B (IN2) */
    uint8_t MotorPinB;   /**< Pin for Terminal B (IN2) */
} DCMotor_t;

/* Direct Pin-Based API */

/** @brief Initializes motor pins as output and sets state to STOP. */
void DCMotor_Init(uint8_t MotorGroupA, uint8_t MotorPinA, uint8_t MotorGroupB, uint8_t MotorPinB);

/** @brief Rotates the motor Clockwise (CW). */
void DCMotor_RotateCW(uint8_t MotorGroupA, uint8_t MotorPinA, uint8_t MotorGroupB, uint8_t MotorPinB);

/** @brief Rotates the motor Counter-Clockwise (CCW). */
void DCMotor_RotateCCW(uint8_t MotorGroupA, uint8_t MotorPinA, uint8_t MotorGroupB, uint8_t MotorPinB);

/** @brief Stops the motor (both terminals LOW - coasting). */
void DCMotor_Stop(uint8_t MotorGroupA, uint8_t MotorPinA, uint8_t MotorGroupB, uint8_t MotorPinB);

/** @brief Applies electric braking (both terminals HIGH). */
void DCMotor_Brake(uint8_t MotorGroupA, uint8_t MotorPinA, uint8_t MotorGroupB, uint8_t MotorPinB);

/**
 * @brief Sets the motor to a specific direction/state.
 * @param Direction Desired state: DCMOTOR_STOP, DCMOTOR_CW, DCMOTOR_CCW, or DCMOTOR_BRAKE
 */
void DCMotor_SetDirection(uint8_t MotorGroupA, uint8_t MotorPinA, uint8_t MotorGroupB, uint8_t MotorPinB, DCMotor_Direction_t Direction);

/* Structure-Based API */

/** @brief Initializes a motor using its DCMotor_t configuration structure. */
void DCMotor_Init_Struct(const DCMotor_t *Copy_pMotor);

/** @brief Sets direction/state of a motor using its configuration structure. */
void DCMotor_SetDirection_Struct(const DCMotor_t *Copy_pMotor, DCMotor_Direction_t Direction);

/** @brief Rotates the motor CW using its configuration structure. */
void DCMotor_RotateCW_Struct(const DCMotor_t *Copy_pMotor);

/** @brief Rotates the motor CCW using its configuration structure. */
void DCMotor_RotateCCW_Struct(const DCMotor_t *Copy_pMotor);

/** @brief Stops the motor using its configuration structure. */
void DCMotor_Stop_Struct(const DCMotor_t *Copy_pMotor);

/* Default Config API */

/** @brief Initializes the motor using the default pins in DCMotor_Config.h. */
void DCMotor_InitDefault(void);

/** @brief Rotates the motor CW using default pins. */
void DCMotor_RotateCWDefault(void);

/** @brief Rotates the motor CCW using default pins. */
void DCMotor_RotateCCWDefault(void);

/** @brief Stops the motor using default pins. */
void DCMotor_StopDefault(void);

/** @brief Sets the motor direction/state using default pins. */
void DCMotor_SetDirectionDefault(DCMotor_Direction_t Direction);

#endif /* DC_MOTOR_INTERFACE_H */
