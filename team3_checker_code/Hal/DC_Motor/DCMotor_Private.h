/**
 * @file DCMotor_Private.h
 * @author Hesham Ahmed
 * @brief DC Motor Driver Private Definitions and Internal Constants
 * @version 0.1
 * @date 2026-08-28
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef DC_MOTOR_PRIVATE_H
#define DC_MOTOR_PRIVATE_H

/* H-Bridge logic levels per state (IN1, IN2) */
#define DCMOTOR_CW_PIN_A_LOGIC        (DIO_Highfor1Pin)   /* CW: HIGH/LOW */
#define DCMOTOR_CW_PIN_B_LOGIC        (DIO_Lowfor1Pin)

#define DCMOTOR_CCW_PIN_A_LOGIC       (DIO_Lowfor1Pin)    /* CCW: LOW/HIGH */
#define DCMOTOR_CCW_PIN_B_LOGIC       (DIO_Highfor1Pin)

#define DCMOTOR_STOP_PIN_A_LOGIC      (DIO_Lowfor1Pin)    /* STOP: LOW/LOW */
#define DCMOTOR_STOP_PIN_B_LOGIC      (DIO_Lowfor1Pin)

#define DCMOTOR_BRAKE_PIN_A_LOGIC     (DIO_Highfor1Pin)   /* BRAKE: HIGH/HIGH */
#define DCMOTOR_BRAKE_PIN_B_LOGIC     (DIO_Highfor1Pin)

/* Internal state identifiers */
#define DCMOTOR_STATE_STOP            (0U)
#define DCMOTOR_STATE_CW              (1U)
#define DCMOTOR_STATE_CCW             (2U)
#define DCMOTOR_STATE_BRAKE           (3U)

#endif /* DC_MOTOR_PRIVATE_H */
