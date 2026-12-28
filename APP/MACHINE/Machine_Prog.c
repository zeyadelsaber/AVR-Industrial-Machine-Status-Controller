/*
 * Machine_Prog.c
 *
 *  Created on: 28 Dec 2026
 *      Author: zeyad
 */

#include "../../MCAL/DIO/dio_init.h"
#include "../../SERV/std_type.h"
#include "../../HAL/BUTTON/BUTTON_Init.h"
#include "Machine_Init.h"
#include "Machine_Conf.h"




	typedef enum
	{
		Machine_State_Idle=0,
		Machine_State_Running=1,
		Machine_State_Warning,
		Machine_State_Fault,

	}Machine_State_t;

static void Machine_Set_State(Machine_State_t New_State, uint32_t LocalTime);


	static Machine_State_t NewState= Machine_State_Idle;
	static uint32_t RunStartTimeMs= 0U;
	static uint8_t FaultActive = 0U;
	static uint8_t FaultEvent = 0U;
	static uint8_t StopEvent = 0U;
	static uint8_t ResetEvent = 0U;
	static uint8_t StartEvent = 0U;
	static uint32_t LastWarningToggleTimeMs=0;
	static Machine_State_t CurrentState=Machine_State_Idle;


void Machine_SampleInput(uint32_t LocalTime)
{
	if (DIO_u8GetPinVal(MACHINE_FAULT_BUTTON_PIN) != 1U)//Fault button
	{
		FaultActive=1U;
		FaultEvent = 1U;
	}
	else
	{
		FaultActive=0;
	}
	if (Button_IsPressed(MACHINE_STOP_BUTTON_PIN,LocalTime) == 1U)//Stop
	{
		StopEvent = 1U;

	}
	if (Button_IsPressed(MACHINE_RESET_BUTTON_PIN,LocalTime) == 1U)//Reset

	{
		ResetEvent = 1U;
	}
	if (Button_IsPressed(MACHINE_START_BUTTON_PIN,LocalTime) == 1U)//start button
	{
		StartEvent = 1U;
	}
}


void Machine_Update(uint32_t LocalTime)
{
	if ((FaultActive == 1U) || (FaultEvent ==1U))
	{
		NewState = Machine_State_Fault;
	}
	else if ((ResetEvent == 1U) &&
				 (NewState == Machine_State_Fault) &&
				 (FaultActive==0))
	{
		NewState = Machine_State_Idle;
	}
	else if ((StopEvent == 1U) &&
				 ((NewState == Machine_State_Running) ||
				  (NewState == Machine_State_Warning) ||
				  (NewState == Machine_State_Idle)))

	{
		NewState = Machine_State_Idle;
	}
	else if ((StartEvent == 1U) &&
				 (NewState == Machine_State_Idle))
	{
		NewState = Machine_State_Running;
		RunStartTimeMs = LocalTime;
	}
	if ((LocalTime - RunStartTimeMs>= CONTINUOUS_RUNTIME_THRESHOLD_MS)&& NewState == Machine_State_Running)
	{
		NewState = Machine_State_Warning ;
	}
	StopEvent = 0U;
	ResetEvent = 0U;
	StartEvent = 0U;
	FaultEvent=0;
	Machine_Set_State(NewState, LocalTime);

}
static void Machine_Set_State(Machine_State_t New_State, uint32_t LocalTime)
{

	if (CurrentState!=New_State)
	{
		CurrentState=New_State;
		if (CurrentState == Machine_State_Warning)
		{
			LastWarningToggleTimeMs = LocalTime;
		}
	}
	switch (CurrentState)
	{
	case Machine_State_Idle :
	DIO_vidSetPinVal(MACHINE_RUN_LED_PIN, LOW_PIN);
	DIO_vidSetPinVal(MACHINE_WARNING_LED_PIN, LOW_PIN);
	DIO_vidSetPinVal(MACHINE_FAULT_LED_PIN, LOW_PIN);
	break;
	case Machine_State_Running :
		DIO_vidSetPinVal(MACHINE_FAULT_LED_PIN, LOW_PIN);
		DIO_vidSetPinVal(MACHINE_RUN_LED_PIN, HIGH_PIN);
		DIO_vidSetPinVal(MACHINE_WARNING_LED_PIN, LOW_PIN);
	break;

	case Machine_State_Warning :
		DIO_vidSetPinVal(MACHINE_RUN_LED_PIN, HIGH_PIN);
		DIO_vidSetPinVal(MACHINE_FAULT_LED_PIN, LOW_PIN);

		if(LocalTime -LastWarningToggleTimeMs >= WARNING_TOGGLE_INTERVAL_MS )
		{

			DIO_vidSetPinVal(MACHINE_WARNING_LED_PIN, TOGGLE_PIN);

			LastWarningToggleTimeMs = LocalTime;

		}

	break;

	case Machine_State_Fault :
		DIO_vidSetPinVal(MACHINE_RUN_LED_PIN, LOW_PIN);
		DIO_vidSetPinVal(MACHINE_WARNING_LED_PIN, LOW_PIN);
		DIO_vidSetPinVal(MACHINE_FAULT_LED_PIN, HIGH_PIN);
	break;
	default :
		DIO_vidSetPinVal(MACHINE_RUN_LED_PIN, LOW_PIN);
		DIO_vidSetPinVal(MACHINE_WARNING_LED_PIN, LOW_PIN);
		DIO_vidSetPinVal(MACHINE_FAULT_LED_PIN, HIGH_PIN);
		NewState=Machine_State_Fault;
		CurrentState = Machine_State_Fault;
	break;
	}
}
