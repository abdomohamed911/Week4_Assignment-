#ifndef EXTI_PRIVATE
#define EXTI_PRIVATE

/*MCUCR - ISC bits for INT0 and INT1*/
#define Bit_ISC00    0
#define Bit_ISC01    1
#define Bit_ISC10    2
#define Bit_ISC11    3

/*MCUCSR - ISC2 for INT2*/
#define Bit_ISC2     6

/*GICR - Interrupt enable bits*/
#define Bit_INT1     7
#define Bit_INT0     6
#define Bit_INT2     5

/*GIFR - Interrupt flag bits*/
#define Bit_INTF1    7
#define Bit_INTF0    6
#define Bit_INTF2    5

/*SensControl Options*/
#define EXTI_LowLevel   0
#define EXTI_AnyLogic   1
#define EXTI_Falling    2
#define EXTI_Rising     3

/*Interrupt Numbers*/
#define EXTI0     0
#define EXTI1     1
#define EXTI2     2

#endif /* EXTI_PRIVATE */
