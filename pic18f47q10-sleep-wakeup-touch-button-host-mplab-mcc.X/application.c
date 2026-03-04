#include "mcc_generated_files/system/system.h"
#include "application.h"

bool setInterruptFlag = false;
unsigned char userInput;

void Application(void)
{
    EUSART2_Write(ONE_HOUR);                                                // Sends the time for periodic reset
    if(EUSART2_IsTxReady())                                                 // Confirm if the transmission is completed
    {
        SLEEP();
    }
    if(setInterruptFlag == true)                                             // Check if interrupt is received
    {
        printf("\n\t Wake-up Signal Received");
        __delay_ms(HOLD_TIME);
        LED_SetLow();                                                        // Visual notification of interrupt received
        __delay_ms(HOLD_TIME);
        LED_SetHigh();
        setInterruptFlag = false;
        SLEEP();
    }
}

void External_Interrupt(void)
{
    // Visual indicator
    setInterruptFlag = true;                                                 // To call up the clear register value function                                                                             
}
