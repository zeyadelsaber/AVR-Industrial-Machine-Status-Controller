/*
 * ext_prog.c
 *
 *  Created on: Sep 22, 2023
 *      Author: hp
 */
#include <stdint.h>
#include <stddef.h>
#include "../../SERV/bit_math.h"
#include "../../MCAL/DIO/dio_init.h"
#include "../../MCAL/MEXT_INT/MEXT_reg.h"
#include "HEXT_Conf.h"
#include "HEXT_Init.h"


void (*ISR_FUN_INT0)(void);
void (*ISR_FUN_INT1)(void);
void (*ISR_FUN_INT2)(void);

ISR(INT0_VECTRO){
	if (ISR_FUN_INT0 != NULL) {
		ISR_FUN_INT0();
	}
}
ISR(INT1_VECTRO){
	if (ISR_FUN_INT1 != NULL) {
		ISR_FUN_INT1();
	}
}
ISR(INT2_VECTRO){
	if (ISR_FUN_INT2 != NULL) {
		ISR_FUN_INT2();
	}
}


void HEXT_vidControlInt0(uint8_t u8StCopy);
void HEXT_vidControlInt1(uint8_t u8StCopy);
void HEXT_vidControlInt2(uint8_t u8StCopy);


void HEXT_vidInit(uint8_t u8ExtIntNum, uint8_t u8ISRStCont){
	if ((u8ISRStCont > ANY_LOG) ||
	    ((u8ExtIntNum == HEXT_INT2) && (u8ISRStCont > RISSING))) {
		return;
	}

	switch(u8ExtIntNum){
	case HEXT_INT0:
		CLR_BIT(GICR,GICR_INT0);
		DIO_vidSetPinDir(INT0_PIN,INPUT_PIN);
		HEXT_vidControlInt0(u8ISRStCont);
		GIFR = (uint8_t)(1U << GIFR_INTF0);
		SET_BIT(GICR,GICR_INT0);
		break;
	case HEXT_INT1:
		CLR_BIT(GICR,GICR_INT1);
		DIO_vidSetPinDir(INT1_PIN,INPUT_PIN);
		HEXT_vidControlInt1(u8ISRStCont);
		GIFR = (uint8_t)(1U << GIFR_INTF1);
		SET_BIT(GICR,GICR_INT1);
		break;
	case HEXT_INT2:
		CLR_BIT(GICR,GICR_INT2);
		DIO_vidSetPinDir(INT2_PIN,INPUT_PIN);
		HEXT_vidControlInt2(u8ISRStCont);
		GIFR = (uint8_t)(1U << GIFR_INTF2);
		SET_BIT(GICR,GICR_INT2);
		break;
	default:
		break;
	}
}

void HEXT_vidControlInt0(uint8_t u8StCopy){
	switch(u8StCopy){
	case FALLING:
		CLR_BIT(MCUCR,MCUCR_ISC00);
		SET_BIT(MCUCR,MCUCR_ISC01);
		break;
	case RISSING:
		DIO_vidSetPinVal(INT0_PIN,HIGH_PIN);
		SET_BIT(MCUCR,MCUCR_ISC00);
		SET_BIT(MCUCR,MCUCR_ISC01);
		break;
	case LOW:
		CLR_BIT(MCUCR,MCUCR_ISC00);
		CLR_BIT(MCUCR,MCUCR_ISC01);
		break;
	case ANY_LOG:
		SET_BIT(MCUCR,MCUCR_ISC00);
		CLR_BIT(MCUCR,MCUCR_ISC01);
		break;
	default:
		break;
	}
}
void HEXT_vidControlInt1(uint8_t u8StCopy){
	switch(u8StCopy){
	case FALLING:
		CLR_BIT(MCUCR,MCUCR_ISC10);
		SET_BIT(MCUCR,MCUCR_ISC11);
		break;
	case RISSING:
		DIO_vidSetPinVal(INT1_PIN,HIGH_PIN);
		SET_BIT(MCUCR,MCUCR_ISC10);
		SET_BIT(MCUCR,MCUCR_ISC11);
		break;
	case LOW:
		CLR_BIT(MCUCR,MCUCR_ISC10);
		CLR_BIT(MCUCR,MCUCR_ISC11);
		break;
	case ANY_LOG:
		SET_BIT(MCUCR,MCUCR_ISC10);
		CLR_BIT(MCUCR,MCUCR_ISC11);
		break;
	default:
		break;
	}
}
void HEXT_vidControlInt2(uint8_t u8StCopy){
	switch(u8StCopy){
	case FALLING:
		CLR_BIT(MCUCSR,MCUCSR_ISC2);
		break;
	case RISSING:
		DIO_vidSetPinVal(INT2_PIN,HIGH_PIN);
		SET_BIT(MCUCSR,MCUCSR_ISC2);
		break;
	default:
		break;
	}
}
