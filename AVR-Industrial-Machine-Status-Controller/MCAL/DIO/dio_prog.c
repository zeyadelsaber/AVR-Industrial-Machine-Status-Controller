/*
 * dio_prog.c
 *
 *  Created on: Nov 17, 2023
 *      Author: Bunny
 */
#include <stdint.h>
#include <stddef.h>
#include "../../SERV/bit_math.h"
#include "dio_reg.h"
#include "dio_init.h"


volatile uint8_t *ARR_Dir[4]={DDRA_REG,DDRB_REG,DDRC_REG,DDRD_REG};
volatile uint8_t *ARR_Port[4]={PORTA_REG,PORTB_REG,PORTC_REG,PORTD_REG};
volatile uint8_t *ARR_Pin[4]={PINA_REG,PINB_REG,PINC_REG,PIND_REG};

void  DIO_vidSetPortDir(uint8_t Copyu8PortNum,uint8_t Copyu8Dir){
	if (Copyu8PortNum >= 4) {
		return;
	}
	*ARR_Dir[Copyu8PortNum]=Copyu8Dir;
}
void  DIO_vidSetPortVal(uint8_t Copyu8PortNum,uint8_t Copyu8Val){
	if (Copyu8PortNum >= 4) {
		return;
	}
	*ARR_Port[Copyu8PortNum]=Copyu8Val;
}
uint8_t DIO_u8GetPortVal(uint8_t Copyu8PortNum){
	if (Copyu8PortNum >= 4) {
		return 0;
	}
	return *ARR_Pin[Copyu8PortNum];
}

/****** PORTA 0 ~ 7 | PORTB 8 ~ 15 | PORTC 16 ~ 23 | PORTD 24 ~ 31*******/

void DIO_vidSetPinDir(uint8_t Copyu8PinNum,uint8_t Copyu8Dir){
	if (Copyu8PinNum >= 32) {
		return;
	}
	switch (Copyu8Dir){
	case INPUT_PIN  :CLR_BIT(*ARR_Dir[Copyu8PinNum / 8], Copyu8PinNum % 8);break;
	case OUTPUT_PIN :SET_BIT(*ARR_Dir[Copyu8PinNum / 8], Copyu8PinNum % 8);break;
	default:
		break;
	}
}

void DIO_vidSetPinVal(uint8_t Copyu8PinNum,uint8_t Copyu8Val){
	if (Copyu8PinNum >= 32) {
		return;
	}
	switch (Copyu8Val){
	case LOW_PIN   :CLR_BIT   (*ARR_Port[Copyu8PinNum / 8], Copyu8PinNum % 8);break;
	case HIGH_PIN  :SET_BIT   (*ARR_Port[Copyu8PinNum / 8], Copyu8PinNum % 8);break;
	case TOGGLE_PIN:TOGGLE_BIT(*ARR_Port[Copyu8PinNum / 8], Copyu8PinNum % 8);break;
	default:
		break;
	}
}

uint8_t DIO_u8GetPinVal(uint8_t Copyu8PinNum){
	if (Copyu8PinNum >= 32) {
		return 0;
	}
	return GET_BIT(*ARR_Pin[Copyu8PinNum / 8], Copyu8PinNum % 8);
}

void DIO_vidSetPinSDir(uint8_t * u8PinsNum,uint8_t Copyu8Size,uint8_t Copyu8Dir){
	uint8_t i;
	if (u8PinsNum == NULL) {
		return;
	}
	for (i = 0; i < Copyu8Size; i++) {
		DIO_vidSetPinDir(u8PinsNum[i], Copyu8Dir);
	}
}
void DIO_vidSetPinSVal(uint8_t * u8PinsNum,uint8_t Copyu8Size,uint8_t Copyu8Val){
	uint8_t i;
	if (u8PinsNum == NULL) {
		return;
	}
	for (i = 0; i < Copyu8Size; i++) {
		DIO_vidSetPinVal(u8PinsNum[i], Copyu8Val);
	}
}
