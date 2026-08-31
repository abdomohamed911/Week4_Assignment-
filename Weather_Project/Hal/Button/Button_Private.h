#ifndef _BUTTON_PRIVATE_H
#define _BUTTON_PRIVATE_H

typedef enum
{
    Button_InternalPullUp,
    Button_ExternalPullUp,
    Button_ExternalPullDown,
}Button_ConnectionType_t;

typedef enum 
{
    PullDown_NotPressed=0,
    PullDown_Pressed=1,
    PullUp_Pressed =0,
    PullUp_NotPressed=1,
}Button_PressedState_t;

#endif