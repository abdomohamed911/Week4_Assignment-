/**
 * @file DCMotor_Config.h
 * @author Hesham Ahmed
 * @brief DC Motor Driver Pre-Build Configuration
 * @version 0.1
 * @date 2026-08-28
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef DC_MOTOR_CONFIG_H
#define DC_MOTOR_CONFIG_H

#include "../../Mcal/DIO/DIO_Interface.h"

/* Default motor pins (Terminal A = IN1, Terminal B = IN2) */
#define DCMOTOR_DEFAULT_PORT_A        DIO_GroupB
#define DCMOTOR_DEFAULT_PIN_A         DIO_Pin5

#define DCMOTOR_DEFAULT_PORT_B        DIO_GroupB
#define DCMOTOR_DEFAULT_PIN_B         DIO_Pin6

#endif /* DC_MOTOR_CONFIG_H */
