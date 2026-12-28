/*
 * main.c
 *
 *  Created on: 5 Dec 2026
 *      Author: zeyad
 */


#include "../SERV/std_type.h"
#include "../MCAL/DIO/dio_init.h"
#include "../MCAL/TIMER1/TIMER1_Init.h"
#include "MACHINE/Machine_Init.h"
#include "MACHINE/Machine_Conf.h"
#include "../HAL/BUTTON/BUTTON_Init.h"
#include <util/atomic.h>


void increment (void);
uint32_t GetSystemTime(void);


volatile uint32_t SystemTimeMs=0;

int main(void)
{
uint8_t PinsB[] = {MACHINE_RUN_LED_PIN, MACHINE_WARNING_LED_PIN, MACHINE_FAULT_LED_PIN, MACHINE_HEARTBEAT_LED_PIN};
DIO_vidSetPinSVal(PinsB,4,LOW_PIN);
DIO_vidSetPinSDir(PinsB,4,OUTPUT_PIN);


uint8_t PinsD[] = {MACHINE_START_BUTTON_PIN, MACHINE_STOP_BUTTON_PIN, MACHINE_RESET_BUTTON_PIN, MACHINE_FAULT_BUTTON_PIN};

DIO_vidSetPinSDir(PinsD,4,INPUT_PIN);
DIO_vidSetPinSVal(PinsD,4,HIGH_PIN);

uint16_t uint16ValueOCRA = 999;
TIMER1_vidStop();
TIMER1_vidInit();
TIMER1_vidOCRAWrite(uint16ValueOCRA);
TIMER1_vidReset();
TIMER1_COMPA_INT=increment;
TIMER1_vidCOMPAInterruptEnable();

GIE_vidEnable();

TIMER1_vidStart();
	uint32_t CurrentTimeMs= 0U;
	uint32_t LastHeartbeatTimeMs = 0U;
	uint32_t LastInputSampleTimeMs= 0U;
	uint32_t LastStateUpdateTimeMs= 0U;

	Button_Init();

while (1)
    {

	CurrentTimeMs=GetSystemTime();

	if(CurrentTimeMs -  LastInputSampleTimeMs>= INPUT_SAMPLING_INTERVAL_MS )
    {
		Machine_SampleInput( CurrentTimeMs);

		LastInputSampleTimeMs= CurrentTimeMs;
    }


	if(CurrentTimeMs -  LastStateUpdateTimeMs>= FSM_EVALUATION_INTERVAL_MS )
	{

		Machine_Update( CurrentTimeMs);
		LastStateUpdateTimeMs = CurrentTimeMs;
	}
	if(CurrentTimeMs -LastHeartbeatTimeMs >= HEARTBEAT_TOGGLE_INTERVAL_MS )

			{

				DIO_vidSetPinVal(MACHINE_HEARTBEAT_LED_PIN, TOGGLE_PIN);

				LastHeartbeatTimeMs = CurrentTimeMs;

			}

}





}

void increment (void)
{
	SystemTimeMs++;
}

uint32_t GetSystemTime(void)
{
	uint32_t LocalTime=0;
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
	{

		LocalTime=SystemTimeMs;
	}
	return LocalTime;
}

