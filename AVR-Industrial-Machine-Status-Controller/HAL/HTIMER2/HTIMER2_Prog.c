/*
 * TIMER_Prog.c
 *
 *  Created on: Feb 8, 2023
 *      Author: Bunny
 */
#include <stdint.h>
#include <stddef.h>
#include "../../SERV/bit_math.h"
#include "../../MCAL/TIMER2/TIMER2_Config.h"
#include "../../MCAL/TIMER2/TIMER2_Praivate.h"
#include "HTIMER2_Init.h"

void (*HTIMER2_OVF_INT)(void);
void (*HTIMER2_CTC_INT)(void);

ISR(__vector_5){
	if (HTIMER2_OVF_INT != NULL) {
		HTIMER2_OVF_INT();
	}
}

ISR(__vector_4){
	if (HTIMER2_CTC_INT != NULL) {
		HTIMER2_CTC_INT();
	}
}


static void HTIMER2_vidConfigureClock(uint8_t asynchronous, uint8_t preserve_configuration){
	uint8_t interrupt_mask = TIMSK & ((1U << TOIE2) | (1U << OCIE2));
	TIMSK &= (uint8_t)~((1U << TOIE2) | (1U << OCIE2));
	while ((ASSR & TIMER2_UPDATE_BUSY) != 0U) {
	}
	uint8_t control = TCCR2;
	uint8_t counter = TCNT2;
	uint8_t compare = OCR2;

	if (preserve_configuration == 0U) {
		control &= TIMER2_CLOCK_STOP;
		counter = 0;
		compare = 0;
	}
	if (asynchronous != 0U) {
		SET_BIT(ASSR,AS2);
	} else {
		CLR_BIT(ASSR,AS2);
	}

	control &= (uint8_t)~((1U << WGM20) | (1U << WGM21) |
	                     (1U << COM20) | (1U << COM21));
#if TIMER2_MODE_WAVE == PWM_MODE || TIMER2_MODE_WAVE == FAST_PWM_MODE
	control |= (1U << WGM20);
#endif
#if TIMER2_MODE_WAVE == CTC_MODE || TIMER2_MODE_WAVE == FAST_PWM_MODE
	control |= (1U << WGM21);
#endif
#if TIMER2_MODE_WAVE != NORMAL_MODE
	control |= TIMER2_COMP_OUTPUT_MODE;
#endif
	TCNT2 = counter;
	OCR2 = compare;
	TCCR2 = control;
	while ((ASSR & TIMER2_UPDATE_BUSY) != 0U) {
	}

	TIFR = (uint8_t)((1U << TOV2) | (1U << OCF2));
	TIMSK |= interrupt_mask;
}


void HTIMER2_vidInit(void){
	HTIMER2_vidConfigureClock(TIMER2_CLK_SOURCE == TIMER2_EXTR, 0);
}

void HTIMER2_vidSwitchAsy(void){
	HTIMER2_vidConfigureClock(1, 1);
}

void HTIMER2_vidSwitchNormal(void){
	HTIMER2_vidConfigureClock(0, 1);
}

void HTIMER2_vidStart(void){
	while ((ASSR & TIMER2_TCR2UB) != 0U) {
	}
	TCCR2 = (TCCR2 & TIMER2_CLOCK_STOP) | TIMER2_SELECT_ENABLE;
	while ((ASSR & TIMER2_TCR2UB) != 0U) {
	}
}
void HTIMER2_vidStop(void){
	while ((ASSR & TIMER2_TCR2UB) != 0U) {
	}
	TCCR2 &= TIMER2_CLOCK_STOP;
	while ((ASSR & TIMER2_TCR2UB) != 0U) {
	}
}


void HTIMER2_vidWriteOVRTCNT2(uint8_t Copy_Start_Value){
	while ((ASSR & TIMER2_TCN2UB) != 0U) {
	}
	TCNT2 = Copy_Start_Value;
	while ((ASSR & TIMER2_TCN2UB) != 0U) {
	}
}

void HTIMER2_vidWriteCOMPOCR0(uint8_t Copy_Start_Value){
	while ((ASSR & TIMER2_OCR2UB) != 0U) {
	}
	OCR2 = Copy_Start_Value;
	while ((ASSR & TIMER2_OCR2UB) != 0U) {
	}
}




void HTIMER2_vidOVRInterruptEnable(void){
	TIFR = (uint8_t)(1U << TOV2);
	SET_BIT(TIMSK,TOIE2);
}
void HTIMER2_vidOVRInterruptDisable(void){
	CLR_BIT(TIMSK,TOIE2);
}
void HTIMER2_vidCOMPInterruptEnable(void){
	TIFR = (uint8_t)(1U << OCF2);
	SET_BIT(TIMSK,OCIE2);
}
void HTIMER2_vidCOMPInterruptDisable(void){
	CLR_BIT(TIMSK,OCIE2);
}
