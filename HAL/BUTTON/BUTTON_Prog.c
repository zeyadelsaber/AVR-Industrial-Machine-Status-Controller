/*
 * BUTTON_Prog.c
 *
 *  Created on: 21 Dec 2026
 *      Author: zeyad
 */

#include "../../SERV/std_type.h"
#include "../../MCAL/DIO/dio_init.h"

#include "BUTTON_Init.h"
#include "BUTTON_Conf.h"
typedef struct
{
    uint8_t LastReading;
    uint8_t StableState;
    uint32_t LastChangeTime;

} Button_t;
static const uint8_t Pin_Map[BUTTON_MAX_PINS]= BUTTON_CONFIGURED_PINS ;

static Button_t Buttons[BUTTON_MAX_PINS];


void Button_Init(void)
{
    uint8_t i;


    for (i = 0U; i < BUTTON_MAX_PINS; i++)
    {
        Buttons[i].LastReading = 1U;
        Buttons[i].StableState = 1U;
        Buttons[i].LastChangeTime = 0U;
    }
}


uint8_t Button_IsPressed(uint8_t Copyu8PinNum,
                         uint32_t Copy32Timer)
{
    uint8_t CurrentReading;
    uint8_t PressDetected = 0U;
    Button_t *Button;

   /* if (Copyu8PinNum >= BUTTON_MAX_PINS)
    {
        return 0U;
    }*/
    uint8_t I;


	for (I = 0U; I < BUTTON_MAX_PINS; I++)
	{
		if (Copyu8PinNum == Pin_Map[I] )
		{
		break;
		}

	}
	if (I==BUTTON_MAX_PINS)
	{
		return 0U;
	}
    Button = &Buttons[I];

    CurrentReading = DIO_u8GetPinVal(Copyu8PinNum);

    if (CurrentReading != Button->LastReading)
    {
        Button->LastChangeTime = Copy32Timer;
    }

    if ((Copy32Timer - Button->LastChangeTime) >= BUTTON_DEBOUNCE_TIME)
    {
        if (CurrentReading != Button->StableState)
        {
            Button->StableState = CurrentReading;

            if (Button->StableState == 0U)
            {
                PressDetected = 1U;
            }
        }
    }

    Button->LastReading = CurrentReading;

    return PressDetected;
}
