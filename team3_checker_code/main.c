/**
 * @file main.c
 * @author check_pass
 * @brief Smart Security & Control System Entry Point
 * @version 1.0
 * @date 2026-08-31
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "App/App_Interface.h"

int main(void)
{
    /* Initialize all system peripherals */
    Start_System();

    /* Main Application Super Loop */
    while (1)
    {
        Run_Loop();
    }

    return 0;
}
