/**
 * @file App_Program.c
 * @author check_pass
 * @brief Application Logic and State Machine Implementation
 * @version 1.0
 * @date 2026-08-31
 *
 * @copyright Copyright (c) 2026
 *
 */

#include "App_Interface.h"
#include "../Hal/KeyPad/KeyPad_Interface.h"
#include "../Hal/LCD/LCD_Interface.h"
#include "../Mcal/GIE/GIE_Interface.h"  /* GIE_Enable() - required for EXTI interrupts */
#include <util/delay.h>
#include <string.h>

typedef enum
{
    MODE_LOCKED,
    MODE_AUTH_SCREEN,
    MODE_CONTROL_MENU
} Sys_Mode_t;

static const char StoredKey[CODE_PIN_LEN + 1] = CODE_MASTER_PIN;
static char TypedKey[CODE_PIN_LEN + 1];
static uint8_t CharCursor = 0;
static uint8_t FailedCount = 0;
static Sys_Mode_t ActiveMode = MODE_AUTH_SCREEN;

static void Show_AuthScreen(void)
{
    LCD_Clear();
    LCD_MoveTo(Lcd_Line1, 0);
    LCD_WriteString("Enter Password:");
    LCD_MoveTo(Lcd_Line2, 0);
    LCD_WriteString("PIN: ");
}

static void Show_ControlMenu(void)
{
    LCD_Clear();
    LCD_MoveTo(Lcd_Line1, 0);
    LCD_WriteString("1:CW 2:CCW 3:Stp");
    LCD_MoveTo(Lcd_Line2, 0);
    LCD_WriteString("4:LEDs (Sel: )");
    LCD_MoveTo(Lcd_Line2, 13);
}

static void Verify_Key(void)
{
    TypedKey[CharCursor] = '\0';

    if (strcmp(TypedKey, StoredKey) == 0)
    {
        /* Password is Correct */
        LCD_Clear();
        LCD_MoveTo(Lcd_Line1, 0);
        LCD_WriteString("Password Correct");
        LCD_MoveTo(Lcd_Line2, 0);
        LCD_WriteString("Access Granted!");

        FailedCount = 0;
        SSD_DisplayNumber(SEV_SEG_PORT, SEV_SEG_MODE, 0);
        Buzzer_Off(BUZZ_PORT, BUZZ_PIN);

        _delay_ms(1500);

        ActiveMode = MODE_CONTROL_MENU;
        Show_ControlMenu();
    }
    else
    {
        /* Password is Wrong */
        FailedCount++;
        SSD_DisplayNumber(SEV_SEG_PORT, SEV_SEG_MODE, FailedCount);

        if (FailedCount < CODE_MAX_FAILS)
        {
            LCD_Clear();
            LCD_MoveTo(Lcd_Line1, 0);
            LCD_WriteString("Wrong Password!");
            LCD_MoveTo(Lcd_Line2, 0);
            LCD_WriteString("Tries Left: ");
            LCD_WriteNumber(CODE_MAX_FAILS - FailedCount);

            /* Short beep indicator */
            Buzzer_On(BUZZ_PORT, BUZZ_PIN);
            _delay_ms(200);
            Buzzer_Off(BUZZ_PORT, BUZZ_PIN);

            _delay_ms(1300);

            CharCursor = 0;
            Show_AuthScreen();
        }
        else
        {
            /* System Blocked */
            DCMotor_Stop(MOT_PORTA, MOT_PIN1, MOT_PORTB, MOT_PIN2);
            ActiveMode = MODE_LOCKED;
            LCD_Clear();
            LCD_MoveTo(Lcd_Line1, 0);
            LCD_WriteString("SYSTEM BLOCKED!");
            LCD_MoveTo(Lcd_Line2, 0);
            LCD_WriteString("Access Denied!");

            SSD_DisplayNumber(SEV_SEG_PORT, SEV_SEG_MODE, 3);
            Buzzer_On(BUZZ_PORT, BUZZ_PIN);
        }
    }

    CharCursor = 0;
}

void Run_LedShow(void)
{
    uint8_t i;
    const uint8_t ledPins[4]   = { LEDA_PIN1, LEDA_PIN2, LEDA_PIN3, LEDA_PIN4 };
    const uint8_t ledGroups[4] = { LEDA_PORT, LEDA_PORT, LEDA_PORT, LEDA_PORT };

    /* 1. Forward Chaser */
    for (i = 0; i < 4; i++)
    {
        Led_On(ledGroups[i], ledPins[i], LED_WIRE_MODE);
        _delay_ms(100);
        Led_Off(ledGroups[i], ledPins[i], LED_WIRE_MODE);
    }

    /* 2. Backward Chaser */
    for (i = 4; i > 0; i--)
    {
        Led_On(ledGroups[i - 1], ledPins[i - 1], LED_WIRE_MODE);
        _delay_ms(100);
        Led_Off(ledGroups[i - 1], ledPins[i - 1], LED_WIRE_MODE);
    }

    /* 3. Alternating Pairs (1&3 vs 2&4) */
    for (i = 0; i < 2; i++)
    {
        Led_On(ledGroups[0], ledPins[0], LED_WIRE_MODE);
        Led_On(ledGroups[2], ledPins[2], LED_WIRE_MODE);
        Led_Off(ledGroups[1], ledPins[1], LED_WIRE_MODE);
        Led_Off(ledGroups[3], ledPins[3], LED_WIRE_MODE);
        _delay_ms(150);

        Led_Off(ledGroups[0], ledPins[0], LED_WIRE_MODE);
        Led_Off(ledGroups[2], ledPins[2], LED_WIRE_MODE);
        Led_On(ledGroups[1], ledPins[1], LED_WIRE_MODE);
        Led_On(ledGroups[3], ledPins[3], LED_WIRE_MODE);
        _delay_ms(150);
    }

    /* 4. All Flash together */
    for (i = 0; i < 3; i++)
    {
        Led_On(ledGroups[0], ledPins[0], LED_WIRE_MODE);
        Led_On(ledGroups[1], ledPins[1], LED_WIRE_MODE);
        Led_On(ledGroups[2], ledPins[2], LED_WIRE_MODE);
        Led_On(ledGroups[3], ledPins[3], LED_WIRE_MODE);
        _delay_ms(100);

        Led_Off(ledGroups[0], ledPins[0], LED_WIRE_MODE);
        Led_Off(ledGroups[1], ledPins[1], LED_WIRE_MODE);
        Led_Off(ledGroups[2], ledPins[2], LED_WIRE_MODE);
        Led_Off(ledGroups[3], ledPins[3], LED_WIRE_MODE);
        _delay_ms(100);
    }
}

void Start_System(void)
{
    /* Initialize MCAL & HAL Modules */
    LCD_Init();
    KPD_Init();
    SSD_Init(SEV_SEG_PORT);

    Led_Init(LEDA_PORT, LEDA_PIN1);
    Led_Init(LEDA_PORT, LEDA_PIN2);
    Led_Init(LEDA_PORT, LEDA_PIN3);
    Led_Init(LEDA_PORT, LEDA_PIN4);

    Buzzer_Init(BUZZ_PORT, BUZZ_PIN);
    DCMotor_Init(MOT_PORTA, MOT_PIN1, MOT_PORTB, MOT_PIN2);

    /* Initial state outputs */
    SSD_DisplayNumber(SEV_SEG_PORT, SEV_SEG_MODE, 0);
    Buzzer_Off(BUZZ_PORT, BUZZ_PIN);
    DCMotor_Stop(MOT_PORTA, MOT_PIN1, MOT_PORTB, MOT_PIN2);

    Led_Off(LEDA_PORT, LEDA_PIN1, LED_WIRE_MODE);
    Led_Off(LEDA_PORT, LEDA_PIN2, LED_WIRE_MODE);
    Led_Off(LEDA_PORT, LEDA_PIN3, LED_WIRE_MODE);
    Led_Off(LEDA_PORT, LEDA_PIN4, LED_WIRE_MODE);

    /* Welcome Banner */
    LCD_Clear();
    LCD_MoveTo(Lcd_Line1, 1);
    LCD_WriteString("Security System");
    LCD_MoveTo(Lcd_Line2, 2);
    LCD_WriteString("Initializing...");
    _delay_ms(1500);

    /* Show initial password prompt */
    Show_AuthScreen();

    /* BUGFIX: enable global interrupts so EXTI0 (entry, PD2/INT0)
       and EXTI1 (exit, PD3/INT1) ISRs can actually fire.
       Without this sei(), ALL external interrupts are permanently
       disabled regardless of EXTI_Init() configuration. */
    GIE_Enable();
}

void Run_Loop(void)
{
    uint8_t pressedKey = KPD_GetPressedKey();

    if (pressedKey == KPD_NotPressed)
    {
        return;
    }

    switch (ActiveMode)
    {
        case MODE_AUTH_SCREEN:
            if (pressedKey >= '0' && pressedKey <= '9')
            {
                if (CharCursor < CODE_PIN_LEN)
                {
                    TypedKey[CharCursor] = pressedKey;
                    LCD_MoveTo(Lcd_Line2, 5 + CharCursor);
                    LCD_WriteCharacter('*');
                    CharCursor++;

                    if (CharCursor == CODE_PIN_LEN)
                    {
                        _delay_ms(300);
                        Verify_Key();
                    }
                }
            }
            else if (pressedKey == 'C' || pressedKey == 'c')
            {
                /* Clear input */
                CharCursor = 0;
                Show_AuthScreen();
            }
            else if (pressedKey == '=' || pressedKey == '#')
            {
                if (CharCursor > 0)
                {
                    Verify_Key();
                }
            }
            break;

        case MODE_CONTROL_MENU:
            if (pressedKey == '1')
            {
                /* Rotate DC Motor Clockwise */
                LCD_Clear();
                LCD_MoveTo(Lcd_Line1, 0);
                LCD_WriteString("1: Motor CW");
                LCD_MoveTo(Lcd_Line2, 0);
                LCD_WriteString("Rotating CW...");

                DCMotor_RotateCW(MOT_PORTA, MOT_PIN1, MOT_PORTB, MOT_PIN2);
                _delay_ms(1000);

                Show_ControlMenu();
            }
            else if (pressedKey == '2')
            {
                /* Rotate DC Motor Counter-Clockwise */
                LCD_Clear();
                LCD_MoveTo(Lcd_Line1, 0);
                LCD_WriteString("2: Motor CCW");
                LCD_MoveTo(Lcd_Line2, 0);
                LCD_WriteString("Rotating CCW...");

                DCMotor_RotateCCW(MOT_PORTA, MOT_PIN1, MOT_PORTB, MOT_PIN2);
                _delay_ms(1000);

                Show_ControlMenu();
            }
            else if (pressedKey == '3')
            {
                /* Stop DC Motor */
                LCD_Clear();
                LCD_MoveTo(Lcd_Line1, 0);
                LCD_WriteString("3: Motor STOP");
                LCD_MoveTo(Lcd_Line2, 0);
                LCD_WriteString("Motor Stopped");

                DCMotor_Stop(MOT_PORTA, MOT_PIN1, MOT_PORTB, MOT_PIN2);
                _delay_ms(1000);

                Show_ControlMenu();
            }
            else if (pressedKey == '4')
            {
                /* 4 LEDs Animation */
                LCD_Clear();
                LCD_MoveTo(Lcd_Line1, 0);
                LCD_WriteString("4: LEDs Anim");
                LCD_MoveTo(Lcd_Line2, 0);
                LCD_WriteString("Running Anim...");

                Run_LedShow();
                _delay_ms(500);

                Show_ControlMenu();
            }
            else if (pressedKey == 'C' || pressedKey == 'c')
            {
                /* Logout / Lock back to password entry */
                DCMotor_Stop(MOT_PORTA, MOT_PIN1, MOT_PORTB, MOT_PIN2);
                ActiveMode = MODE_AUTH_SCREEN;
                CharCursor = 0;
                Show_AuthScreen();
            }
            break;

        case MODE_LOCKED:
            /* In Blocked state: buzzer continues ringing, inputs ignored */
            Buzzer_On(BUZZ_PORT, BUZZ_PIN);
            SSD_DisplayNumber(SEV_SEG_PORT, SEV_SEG_MODE, 3);
            break;

        default:
            break;
    }
}
