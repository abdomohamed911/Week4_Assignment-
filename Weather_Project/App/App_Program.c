#include "App_Interface.h"
#include "App_Config.h"
#include "../Mcal/DIO/DIO_Interface.h"
#include "../Mcal/Timer0/T0_Interface.h"
#include "../Mcal/Timer1/T1_Interface.h"
#include "../Mcal/Timer2/T2_Interface.h"

static volatile uint16_t T0_TicksCount = 0;
static volatile uint16_t T2_TicksCount = 0;

static volatile uint8_t Flag_LED1Toggle       = 0;
static volatile uint8_t Flag_BuzzerToggle     = 0;
static volatile uint8_t Flag_SevenSegCount    = 0;
static volatile uint8_t Flag_Button1Check     = 0;
static volatile uint8_t Flag_Button2Check     = 0;
static volatile uint8_t Flag_CounterBtnCheck  = 0;

static uint8_t  SevenSeg_Digit  = 0;
static uint16_t LED2_Brightness = BRIGHTNESS_INITIAL;

static const uint8_t SevenSeg_Pattern[10] =
{
    0x3F, 0x06, 0x5B, 0x4F, 0x66,
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

static void App_T0_Tick(void)
{
    T0_TicksCount++;

    if((T0_TicksCount % LED1_TOGGLE_TICKS)    == 0U) { Flag_LED1Toggle    = 1U; }
    if((T0_TicksCount % BUZZER_TOGGLE_TICKS)  == 0U) { Flag_BuzzerToggle  = 1U; }
    if((T0_TicksCount % SEVENSEG_COUNT_TICKS) == 0U) { Flag_SevenSegCount = 1U; }

    if(T0_TicksCount >= T0_CYCLE_TICKS)
    {
        T0_TicksCount = 0U;
    }
}

static void App_T2_Tick(void)
{
    T2_TicksCount++;

    if(T2_TicksCount >= BUTTON_CHECK_TICKS)
    {
        Flag_Button1Check    = 1U;
        Flag_Button2Check    = 1U;
        Flag_CounterBtnCheck = 1U;
        T2_TicksCount = 0U;
    }
}

static void LED1_Toggle_Runnable(void)
{
    DIO_TogglePin(LED1_PORT, LED1_PIN);
}

static void Buzzer_Toggle_Runnable(void)
{
    DIO_TogglePin(BUZZER_PORT, BUZZER_PIN);
}

static void SevenSeg_Count_Runnable(void)
{
    SevenSeg_Digit = (uint8_t)((SevenSeg_Digit + 1U) % 10U);
    DIO_WriteGroup(SEG_PORT, SevenSeg_Pattern[SevenSeg_Digit]);
}

static void Button1_Check_Runnable(void)
{
    uint8_t State = 0U;
    DIO_ReadPin(BTN1_PORT, BTN1_PIN, &State);

    if(State == DIO_Lowfor1Pin)
    {
        if(LED2_Brightness <= (BRIGHTNESS_MAX - BRIGHTNESS_STEP))
        {
            LED2_Brightness += BRIGHTNESS_STEP;
        }
        else
        {
            LED2_Brightness = BRIGHTNESS_MAX;
        }
        T1_SetCompareValue(T1_Channel_A, LED2_Brightness);
    }
}

static void Button2_Check_Runnable(void)
{
    uint8_t State = 0U;
    DIO_ReadPin(BTN2_PORT, BTN2_PIN, &State);

    if(State == DIO_Lowfor1Pin)
    {
        if(LED2_Brightness >= (BRIGHTNESS_MIN + BRIGHTNESS_STEP))
        {
            LED2_Brightness -= BRIGHTNESS_STEP;
        }
        else
        {
            LED2_Brightness = BRIGHTNESS_MIN;
        }
        T1_SetCompareValue(T1_Channel_A, LED2_Brightness);
    }
}

static void CounterBtn_Check_Runnable(void)
{
    uint8_t State = 0U;
    DIO_ReadPin(COUNTER_BTN_PORT, COUNTER_BTN_PIN, &State);

    if(State == DIO_Highfor1Pin)
    {
        SevenSeg_Digit = (uint8_t)((SevenSeg_Digit + 1U) % 10U);
        DIO_WriteGroup(SEG_PORT, SevenSeg_Pattern[SevenSeg_Digit]);
    }
}

void App_Init(void)
{
    DIO_DirectionSelectforPin(LED1_PORT,   LED1_PIN,   DIO_Outputfor1Pin);
    DIO_DirectionSelectforPin(BUZZER_PORT, BUZZER_PIN, DIO_Outputfor1Pin);
    DIO_DirectionSelectforGroup(SEG_PORT,  DIO_Outputfor1Group);

    DIO_DirectionSelectforPin(BTN1_PORT, BTN1_PIN, DIO_Inputfor1Pin);
    DIO_DirectionSelectforPin(BTN2_PORT, BTN2_PIN, DIO_Inputfor1Pin);
    DIO_WritePin(BTN1_PORT, BTN1_PIN, DIO_Highfor1Pin);
    DIO_WritePin(BTN2_PORT, BTN2_PIN, DIO_Highfor1Pin);

    DIO_DirectionSelectforPin(DIO_GroupD, DIO_Pin5, DIO_Outputfor1Pin);

    DIO_DirectionSelectforPin(COUNTER_BTN_PORT, COUNTER_BTN_PIN, DIO_Inputfor1Pin);

    DIO_DirectionSelectforPin(NOT_LED_PORT, NOT_LED_PIN, DIO_Inputfor1Pin);

    {
        T0_Config_t T0_Cfg =
        {
            .Prescaler     = T0_Prescaler64,
            .Mode          = T0_CTC,
            .OC0Mode       = T0_OC0_Disconnected,
            .OVFInterrupt  = T0_InterruptDisable,
            .CompInterrupt = T0_InterruptEnable,
            .CompareValue  = 249U
        };
        T0_Init(&T0_Cfg);
        T0_SetCompareCallBack(App_T0_Tick);
    }

    T2_Init(T2_CTC, T2_Prescaler_1024);
    T2_SetCompareValue(124U);
    T2_SetCallBack(App_T2_Tick, T2_InterruptCompareMatch);
    T2_EnableInterrupt(T2_InterruptCompareMatch);

    T1_Init(T1_FastPWM_8bit, T1_Prescaler_64);
    T1_SetCompareOutputMode(T1_Channel_A, T1_OC_NonInverting);
    T1_SetCompareValue(T1_Channel_A, LED2_Brightness);

    DIO_WriteGroup(SEG_PORT, SevenSeg_Pattern[0]);
}

void App_Start(void)
{
    while(1)
    {
        if(Flag_LED1Toggle    == 1U) { LED1_Toggle_Runnable();    Flag_LED1Toggle    = 0U; }
        if(Flag_BuzzerToggle  == 1U) { Buzzer_Toggle_Runnable();  Flag_BuzzerToggle  = 0U; }
        if(Flag_SevenSegCount == 1U) { SevenSeg_Count_Runnable(); Flag_SevenSegCount = 0U; }
        if(Flag_Button1Check     == 1U) { Button1_Check_Runnable();     Flag_Button1Check     = 0U; }
        if(Flag_Button2Check     == 1U) { Button2_Check_Runnable();     Flag_Button2Check     = 0U; }
        if(Flag_CounterBtnCheck  == 1U) { CounterBtn_Check_Runnable();  Flag_CounterBtnCheck  = 0U; }
    }
}
