/**
 * @file App_Interface.h
 * @author check_pass
 * @brief Application Interface
 * @version 1.0
 * @date 2026-08-31
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef APP_INTERFACE_H
#define APP_INTERFACE_H

#include <stdint.h>
#include "App_Config.h"

/**
 * @brief Initializes all system hardware peripherals (LCD, Keypad, 7-Seg, LEDs, Buzzer, DC Motor)
 */
void Start_System(void);

/**
 * @brief Runs an animation on the 4 LEDs
 */
void Run_LedShow(void);

/**
 * @brief Main application state machine loop
 */
void Run_Loop(void);

#endif /* APP_INTERFACE_H */
