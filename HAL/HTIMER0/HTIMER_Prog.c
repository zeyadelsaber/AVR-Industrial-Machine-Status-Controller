/*
 * TIMER_Prog.c
 *
 *  Created on: Feb 8, 2023
 *      Author: Bunny
 */
#include <stdint.h>
#include <stddef.h>
#include "../../SERV/bit_math.h"
#include "../../MCAL/TIMER/TIMER_Praivate.h"
#include "../../MCAL/TIMER/TIMER_Config.h"
#include "HTIMER_Init.h"


void (*HTIMER0_OVF_INT)(void);
void (*HTIMER0_CTC_INT)(void);

ISR(__vector_11){
	if (HTIMER0_OVF_INT != NULL) {
		HTIMER0_OVF_INT();
	}
}

ISR(__vector_10){
	if (HTIMER0_CTC_INT != NULL) {
		HTIMER0_CTC_INT();
	}
}


void HTIMER0_vidInit(void){

#if TIMER_MODE_WAVE == NORMAL_MODE
	CLR_BIT(TCCR0,WGM00);
	CLR_BIT(TCCR0,WGM01);
#elif TIMER_MODE_WAVE == PWM_MODE
	SET_BIT(TCCR0,WGM00);
	CLR_BIT(TCCR0,WGM01);
	TCCR0 |= TIMER_COMP_OUTPUT_MODE;
#elif TIMER_MODE_WAVE == CTC_MODE
	CLR_BIT(TCCR0,WGM00);
	SET_BIT(TCCR0,WGM01);
	TCCR0 |= TIMER_COMP_OUTPUT_MODE;
#elif TIMER_MODE_WAVE == FAST_PWM_MODE
	SET_BIT(TCCR0,WGM00);
	SET_BIT(TCCR0,WGM01);
	TCCR0 |= TIMER_COMP_OUTPUT_MODE;
#endif



}


void HTIMER0_vidStart(void){
	TCCR0 |= TIMER_SELECT_ENABLE;
}
void HTIMER0_vidStop(void){
	TCCR0 &= TIMER0_CLOCK_STOP;
}

void HTIMER0_vidWriteOVRTCNT0(uint8_t Copy_Start_Value){
	TCNT0 = Copy_Start_Value;
}

void HTIMER0_vidWriteCOMPOCR0(uint8_t Copy_Start_Value){
	OCR0 = Copy_Start_Value;
}

void HTIMER0_vidOVRInterruptEnable(void){
	TIFR = (uint8_t)(1U << TOV0);
	SET_BIT(TIMSK,TOIE0);
}
void HTIMER0_vidOVRInterruptDisable(void){
	CLR_BIT(TIMSK,TOIE0);
}
void HTIMER0_vidCOMPInterruptEnable(void){
	TIFR = (uint8_t)(1U << OCF0);
	SET_BIT(TIMSK,OCIE0);
}
void HTIMER0_vidCOMPInterruptDisable(void){
	CLR_BIT(TIMSK,OCIE0);
}
