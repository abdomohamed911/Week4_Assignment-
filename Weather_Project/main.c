#include <avr/interrupt.h>
#include "App/App_Interface.h"

int main(void)
{
    App_Init();
    sei();
    App_Start();
    return 0;
}