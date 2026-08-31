#include "ADC_Interface.h"

void ADC_Init(const ADC_Config_t * Config)
{
    if(Config!=NULL)
    {
        
        ADMUX_Reg = (ADMUX_Reg&~ADMUX_VrefMask)|(Config->Vref);
        
        ADMUX_Reg = (ADMUX_Reg&~ADMUX_AdjustMask)|(Config->Adjust);
        
        ADCSRA_Reg = (ADCSRA_Reg&~ADCSRA_PrescallerMask)|(Config->Prescaler);
        
        if(Config->Mode==ADC_AutoConversionMode)
        {
            SetBit(ADCSRA_Reg,Bit_ADATE);
            
            SFIOR_Reg = (SFIOR_Reg&~SFIOR_TriggerSourceMask)|(Config->TriggerSource);
        }
        else 
        {
            ClearBit(ADCSRA_Reg,Bit_ADATE);
        }
        
        ADCSRA_Reg = (ADCSRA_Reg&~ADCSRA_InterruptMask)|(Config->Interrupt);
        
        ADCSRA_Reg = (ADCSRA_Reg&~ADCSRA_StateMask)|(Config->State);
    }
}
#define ADMUX_ChannelMask  0x1F
uint16_t ADC_ReadChannelPolling(uint8_t ADC_Channel)
{
    
    
    uint16_t DigitalVolt = 0 ;
    
    ADMUX_Reg = (ADMUX_Reg&~ADMUX_ChannelMask)|(ADC_Channel&~0b11100000);
    
    SetBit(ADCSRA_Reg,Bit_ADSC);
    
    while(ReadBit(ADCSRA_Reg,Bit_ADIF)== 0)
    {
        
    }
    
    SetBit(ADCSRA_Reg,Bit_ADIF);
    
    if(ReadBit(ADMUX_Reg,Bit_ADLAR)==ADC_LeftAdjust)
    {
        DigitalVolt = (ADCL_Reg>>6)|(ADCH_Reg<<2); 
    }
    else 
    {
        DigitalVolt = ADCData_Reg;
    }
        return DigitalVolt;
}

void ADC_StartConversionInterrupt(uint8_t ADC_Channel)
{
    ADMUX_Reg = (ADMUX_Reg&~ADMUX_ChannelMask)|(ADC_Channel&~0b11100000);
    SetBit(ADCSRA_Reg,Bit_ADSC);
}

void ADC_SetCallBack(void(*PF)(uint16_t ADCResult))
{
    
}

void __vector_16()
{
    uint16_t Digitalvolt=0;
    if(ReadBit(ADMUX_Reg,Bit_ADLAR)==ADC_LeftAdjust)
    {
        Digitalvolt = (ADCL_Reg>>6)|(ADCH_Reg<<2);
    }
    else 
    {
        Digitalvolt= ADCData_Reg;
    }
    

}