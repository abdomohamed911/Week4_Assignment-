#ifndef T0_PRIVATE
#define T0_PRIVATE

#include <stdint.h>

typedef enum
{
    Bit_T0_CS00,
    Bit_T0_CS01,
    Bit_T0_CS02,
    Bit_T0_WGM01,
    Bit_T0_COM00,
    Bit_T0_COM01,
    Bit_T0_WGM00,
    Bit_T0_FOC0,
}T0_TCCR0Bit_t;

typedef enum
{
    Bit_T0_TOIE0,
    Bit_T0_OCIE0,
}T0_TIMSKBit_t;

typedef enum
{
    T0_NoClock       = 0x00,
    T0_Prescaler1    = 0x01,
    T0_Prescaler8    = 0x02,
    T0_Prescaler64   = 0x03,
    T0_Prescaler256  = 0x04,
    T0_Prescaler1024 = 0x05,
    T0_ExtClkFalling = 0x06,
    T0_ExtClkRising  = 0x07,
}T0_ClockSelect_t;

typedef enum
{
    T0_Normal          = 0x00, 
    T0_PhaseCorrectPWM = 0x40, 
    T0_CTC             = 0x08, 
    T0_FastPWM         = 0x48, 
}T0_Mode_t;

typedef enum
{
    T0_OC0_Disconnected = 0x00,
    T0_OC0_Toggle       = 0x10,
    T0_OC0_NonInverting = 0x20,
    T0_OC0_Inverting    = 0x30,
}T0_OutputCompareMode_t;

typedef enum
{
    T0_InterruptDisable,
    T0_InterruptEnable,
}T0_InterruptState_t;

typedef struct
{
    uint8_t                 Prescaler;
    uint8_t                 Mode;
    uint8_t                 OC0Mode;
    uint8_t                 OVFInterrupt;
    uint8_t                 CompInterrupt;
    uint8_t                 CompareValue; 
}T0_Config_t;

#define TCCR0_ClockMask 0x07U
#define TCCR0_ModeMask  0x48U 
#define TCCR0_ComMask   0x30U

#endif