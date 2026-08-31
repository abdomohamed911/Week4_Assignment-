#ifndef T0_INTERFACE
#define T0_INTERFACE

#include <stdint.h>
#include "../../Common/BitMath.h"
#include "../../Common/Definition.h"
#include "../Atmega32Register.h"
#include "T0_Private.h"
#include "T0_Config.h"

void T0_Init(const T0_Config_t *Config);

void T0_SetCompareValue(uint8_t Value);

uint8_t T0_GetCounterValue(void);

void T0_SetCounterValue(uint8_t Value);

void T0_SetOVFCallBack(void (*PF)(void));

void T0_SetCompareCallBack(void (*PF)(void));

void __vector_10() __attribute__((signal)); 
void __vector_11() __attribute__((signal)); 

#endif