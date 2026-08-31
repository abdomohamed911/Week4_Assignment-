/**
 * @file App_Config.h
 * @author check_pass
 * @brief Application Configuration file
 * @version 1.0
 * @date 2026-08-31
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include "../Hal/Buzzer/Buzzer_Interface.h"
#include "../Hal/DC_Motor/DCMotor_Interface.h"
#include "../Hal/LED/Led_Interface.h"
#include "../Hal/Segment/Segment_Interface.h"

/* Default System Password */
#define CODE_MASTER_PIN     "1234"
#define CODE_PIN_LEN         4U
#define CODE_MAX_FAILS       3U

/* Buzzer Configuration (Port B) */
#define BUZZ_PORT             DIO_GroupB
#define BUZZ_PIN              DIO_Pin4

/* DC Motor Configuration (Port B) */
#define MOT_PORTA             DIO_GroupB
#define MOT_PIN1              DIO_Pin5

#define MOT_PORTB             DIO_GroupB
#define MOT_PIN2              DIO_Pin6

/* 4 LEDs Configuration (Port B) */
#define LEDA_PORT             DIO_GroupB
#define LEDA_PIN1             DIO_Pin0

#define LEDA_PIN2             DIO_Pin1

#define LEDA_PIN3             DIO_Pin2

#define LEDA_PIN4             DIO_Pin3

#define LED_WIRE_MODE         LED_SOURCE_CONNECTION

/* 7-Segment Configuration */
#define SEV_SEG_PORT          DIO_GroupC
#define SEV_SEG_MODE          SSD_Cathode   /* Common Cathode for SimulIDE / Proteus */

#endif /* APP_CONFIG_H */
