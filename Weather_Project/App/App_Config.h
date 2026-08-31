#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#define LED1_PORT        DIO_GroupA
#define LED1_PIN         DIO_Pin0

#define BUZZER_PORT      DIO_GroupA
#define BUZZER_PIN       DIO_Pin1

#define BTN1_PORT        DIO_GroupA
#define BTN1_PIN         DIO_Pin2

#define BTN2_PORT        DIO_GroupA
#define BTN2_PIN         DIO_Pin3

#define SEG_PORT         DIO_GroupB

#define COUNTER_BTN_PORT  DIO_GroupD
#define COUNTER_BTN_PIN   DIO_Pin0

#define NOT_LED_PORT      DIO_GroupD
#define NOT_LED_PIN       DIO_Pin2

#define LED1_TOGGLE_TICKS      500U
#define BUZZER_TOGGLE_TICKS    150U
#define SEVENSEG_COUNT_TICKS  1000U

#define T0_CYCLE_TICKS         3000U

#define BUTTON_CHECK_TICKS      25U

#define BRIGHTNESS_STEP          26U
#define BRIGHTNESS_MAX          255U
#define BRIGHTNESS_MIN            0U
#define BRIGHTNESS_INITIAL      128U

#endif
