/*
 * dio_init.h
 *
 *  Created on: Nov 17, 2023
 *      Author: Bunny
 */

#ifndef MCAL_DIO_DIO_INIT_H_
#define MCAL_DIO_DIO_INIT_H_

#include <stdint.h>

#define DIO_PORTA   (uint8_t)0
#define DIO_PORTB   (uint8_t)1
#define DIO_PORTC   (uint8_t)2
#define DIO_PORTD   (uint8_t)3




#define HIGH_PORT    (uint8_t)0xFF
#define LOW_PORT     (uint8_t)0x00

#define LOW_PIN      (uint8_t)0
#define HIGH_PIN     (uint8_t)1
#define TOGGLE_PIN   (uint8_t)2

#define INPUT_PORT       (uint8_t)0x00
#define OUTPUT_PORT      (uint8_t)0xFF


#define INPUT_PIN       (uint8_t)0
#define OUTPUT_PIN      (uint8_t)1


typedef enum {
	DIO_PA0,DIO_PA1,DIO_PA2,DIO_PA3,DIO_PA4,DIO_PA5,DIO_PA6,DIO_PA7,
	DIO_PB0,DIO_PB1,DIO_PB2,DIO_PB3,DIO_PB4,DIO_PB5,DIO_PB6,DIO_PB7,
	DIO_PC0,DIO_PC1,DIO_PC2,DIO_PC3,DIO_PC4,DIO_PC5,DIO_PC6,DIO_PC7,
	DIO_PD0,DIO_PD1,DIO_PD2,DIO_PD3,DIO_PD4,DIO_PD5,DIO_PD6,DIO_PD7
}PIN_NUM;



void  DIO_vidSetPortDir(uint8_t Copyu8PortNum,uint8_t Copyu8Dir);
void  DIO_vidSetPortVal(uint8_t Copyu8PortNum,uint8_t Copyu8Val);
uint8_t DIO_u8GetPortVal(uint8_t Copyu8PortNum);


void DIO_vidSetPinDir(uint8_t Copyu8PinNum,uint8_t Copyu8Dir);
void DIO_vidSetPinVal(uint8_t Copyu8PinNum,uint8_t Copyu8Val);
uint8_t DIO_u8GetPinVal(uint8_t Copyu8PinNum);



void DIO_vidSetPinSDir(uint8_t * u8PinsNum,uint8_t Copyu8Size,uint8_t Copyu8Dir);
void DIO_vidSetPinSVal(uint8_t * u8PinsNum,uint8_t Copyu8Size,uint8_t Copyu8Val);
#endif /* MCAL_DIO_DIO_INIT_H_ */
