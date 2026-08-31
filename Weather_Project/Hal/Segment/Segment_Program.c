#include "Segment_Interface.h"

static uint8_t SSD_NumberPatterns[10] =
{
    0x3FU, 
    0x06U, 
    0x5BU, 
    0x4FU, 
    0x66U, 
    0x6DU, 
    0x7DU, 
    0x07U, 
    0x7FU, 
    0x6FU  
};

void SSD_Init(uint8_t SSDGroup)
{
    
    DIO_DirectionSelectforGroup(SSDGroup, DIO_Outputfor1Group);
}

void SSD_DisplayNumber(uint8_t SSDGroup, uint8_t SSDType, uint8_t Number)
{
    uint8_t LocalPattern;

    if (Number <= Segment_MaxNumber)
    {
        LocalPattern = SSD_NumberPatterns[Number];

        if (SSDType == SSD_Anode)
        {
            
            LocalPattern = (uint8_t)(~LocalPattern);
        }
        else
        {
            
        }

        
        DIO_WriteGroup(SSDGroup, LocalPattern);
    }
    else
    {
        
    }
}

void SSD_Off(uint8_t SSDGroup, uint8_t SSDType)
{
    if (SSDType == SSD_Anode)
    {
        DIO_WriteGroup(SSDGroup, DIO_Highfor1Group); 
    }
    else
    {
        DIO_WriteGroup(SSDGroup, DIO_Lowfor1Group); 
    }
}