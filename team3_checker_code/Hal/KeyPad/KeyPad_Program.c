/**
 * @file KeyPad_Program.c
 * @author Hesham Ahmed
 * @brief Keypad 4x4 driver implementation
 * @version 0.1
 * @date 2026-08-25
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "KeyPad_Interface.h"
#include <util/delay.h>

static const uint8_t KPD_RowPins[KPD_ROWS_NUM] = {
    KPD_R0Pin, KPD_R1Pin, KPD_R2Pin, KPD_R3Pin
};

static const uint8_t KPD_RowGroups[KPD_ROWS_NUM] = {
    KPD_R0Group, KPD_R1Group, KPD_R2Group, KPD_R3Group
};

static const uint8_t KPD_ColPins[KPD_COLS_NUM] = {
    KPD_C0Pin, KPD_C1Pin, KPD_C2Pin, KPD_C3Pin
};

static const uint8_t KPD_ColGroups[KPD_COLS_NUM] = {
    KPD_C0Group, KPD_C1Group, KPD_C2Group, KPD_C3Group
};

static const uint8_t KPD_Buttons[KPD_ROWS_NUM][KPD_COLS_NUM] = KPD_ButtonValue;

void KPD_Init(void)
{
    uint8_t i;

    /* Initialize Rows as Inputs with Internal Pull-Ups */
    for (i = 0; i < KPD_ROWS_NUM; i++)
    {
        DIO_DirectionSelectforPin(KPD_RowGroups[i], KPD_RowPins[i], DIO_Inputfor1Pin);
        DIO_WritePin(KPD_RowGroups[i], KPD_RowPins[i], DIO_Highfor1Pin); /* Enable internal pull-up */
    }

    /* Initialize Columns as Outputs and set to HIGH (idle state) */
    for (i = 0; i < KPD_COLS_NUM; i++)
    {
        DIO_DirectionSelectforPin(KPD_ColGroups[i], KPD_ColPins[i], DIO_Outputfor1Pin);
        DIO_WritePin(KPD_ColGroups[i], KPD_ColPins[i], DIO_Highfor1Pin);
    }
}

uint8_t KPD_GetPressedKey(void)
{
    uint8_t colIndex;
    uint8_t rowIndex;
    uint8_t pinState = DIO_Highfor1Pin;
    uint8_t pressedKey = KPD_NotPressed;

    for (colIndex = 0; colIndex < KPD_COLS_NUM; colIndex++)
    {
        /* Activate current column by pulling it LOW */
        DIO_WritePin(KPD_ColGroups[colIndex], KPD_ColPins[colIndex], DIO_Lowfor1Pin);

        /* Check all rows for this column */
        for (rowIndex = 0; rowIndex < KPD_ROWS_NUM; rowIndex++)
        {
            DIO_ReadPin(KPD_RowGroups[rowIndex], KPD_RowPins[rowIndex], &pinState);

            /* If pin is LOW, key is pressed */
            if (pinState == DIO_Lowfor1Pin)
            {
                /* Software Debounce delay */
                _delay_ms(20);

                /* Wait until key is released (with timeout to prevent simulation freeze) */
                uint16_t timeout = 0;
                while ((pinState == DIO_Lowfor1Pin) && (timeout < 200))
                {
                    DIO_ReadPin(KPD_RowGroups[rowIndex], KPD_RowPins[rowIndex], &pinState);
                    _delay_ms(1);
                    timeout++;
                }

                _delay_ms(20);

                pressedKey = KPD_Buttons[rowIndex][colIndex];

                /* Restore column to HIGH before returning */
                DIO_WritePin(KPD_ColGroups[colIndex], KPD_ColPins[colIndex], DIO_Highfor1Pin);
                return pressedKey;
            }
        }

        /* Deactivate current column by setting it back to HIGH */
        DIO_WritePin(KPD_ColGroups[colIndex], KPD_ColPins[colIndex], DIO_Highfor1Pin);
    }

    return KPD_NotPressed;
}