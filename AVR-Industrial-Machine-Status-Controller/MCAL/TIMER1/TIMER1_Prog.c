/*
 * TIMER1_Prog.c
 *
 *  Created on: Feb 10, 2023
 *      Author: Bunny
 */
#include <stdint.h>
#include <stddef.h>
#include "../../SERV/bit_math.h"
#include "TIMER1_Config.h"
#include "TIMER1_Init.h"
#include "TIMER1_Private.h"


void (*TIMER1_CAP_INT)(void);
void (*TIMER1_COMPA_INT)(void);
void (*TIMER1_COMPB_INT)(void);
void (*TIMER1_OVF_INT)(void);

ISR(__vector_6){
	if (TIMER1_CAP_INT != NULL) {
		TIMER1_CAP_INT();
	}
}
ISR(__vector_7){
	if (TIMER1_COMPA_INT != NULL) {
		TIMER1_COMPA_INT();
	}
}
ISR(__vector_8){
	if (TIMER1_COMPB_INT != NULL) {
		TIMER1_COMPB_INT();
	}
}
ISR(__vector_9){
	if (TIMER1_OVF_INT != NULL) {
		TIMER1_OVF_INT();
	}
}



void TIMER1_vidOCRAWrite(uint16_t Copy_u16ValueOCR){
	OCR1A = Copy_u16ValueOCR;
}
void TIMER1_vidOCRBWrite(uint16_t Copy_u16ValueOCRB){
	OCR1B = Copy_u16ValueOCRB ;
}
void TIMER1_vidICRWrite(uint16_t Copy_u16ValueICR){
	ICR1 = Copy_u16ValueICR;
}


void TIMER1_vidInit(void){

	const uint8_t waveform_a_mask = (1U << TCCR1A_WGM10) | (1U << TCCR1A_WGM11);
	const uint8_t waveform_b_mask = (1U << TCCR1B_WGM12) | (1U << TCCR1B_WGM13);
	const uint8_t compare_output_mask = 0xF0U;
	TCCR1A = (TCCR1A & (uint8_t)~(waveform_a_mask | compare_output_mask)) |
	         (TIMER1_MODE & waveform_a_mask) | TIMER1_COMP_OUTPUT;
	TCCR1B = (TCCR1B & (uint8_t)~waveform_b_mask) |
	         ((TIMER1_MODE >> 2) << TCCR1B_WGM12);
}




void TIMER1_vidINCAPFalling(void){
	CLR_BIT(TCCR1B,ICES1);
}
void TIMER1_vidINCAPRissing(void){
	SET_BIT(TCCR1B,ICES1);
}

uint16_t TIMER1_u16INCAPRead(void){
	return ICR1;
}

void TIMER1_vidStart(void){
	TCCR1B = (TCCR1B & TIMER1_CLOCK_STOP) | TIMER1_CLOCK_SELECT;
}
void TIMER1_vidStop(void){
	TCCR1B &= TIMER1_CLOCK_STOP;
}
void TIMER1_vidReset(void)
{
	TCNT1 =0;
}
void TIMER1_vidOVRInterruptEnable(void){
	TIFR = (uint8_t)(1U << TOV1);
	SET_BIT(TIMSK,TOIE1);
}
void TIMER1_vidCOMPAInterruptEnable(void){
	TIFR = (uint8_t)(1U << OCF1A);
	SET_BIT(TIMSK,OCIE1A);
}
void TIMER1_vidCOMBInterruptEnable(void){
	TIFR = (uint8_t)(1U << OCF1B);
	SET_BIT(TIMSK,OCIE1B);
}
void TIMER1_vidCAPInterruptEnable(void){
	TIFR = (uint8_t)(1U << ICF1);
	SET_BIT(TIMSK,TICIE1);
}

void TIMER1_vidOVRInterruptDisable(void){
	CLR_BIT(TIMSK,TOIE1);
}
void TIMER1_vidCOMPAInterruptDisable(void){
	CLR_BIT(TIMSK,OCIE1A);
}
void TIMER1_vidCOMBInterruptDisable(void){
	CLR_BIT(TIMSK,OCIE1B);
}
void TIMER1_vidCAPInterruptDisable(void){
	CLR_BIT(TIMSK,TICIE1);
}

void GIE_vidEnable(void)
{
	SET_BIT(SREG, GIE);
}
