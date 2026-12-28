/*
 * TIMER_Praivate.h
 *
 *  Created on: Feb 8, 2023
 *      Author: Bunny
 */

#ifndef MCAL_TIMER_TIMER_PRAIVATE_H_
#define MCAL_TIMER_TIMER_PRAIVATE_H_

#include <stdint.h>

#define ISR(vector)  															\
	void vector(void)	__attribute__((signal,used,externally_visible));		\
	void vector(void)

#define TCCR0_ADDRESS  (0x53)
#define TCNT0_ADDRESS  (0x52)
#define OCR0_ADDRESS   (0x5C)
#define TIMSK_ADDRESS  (0x59)
#define TIFR_ADDRESS   (0x58)


#define TCCR0   *((volatile uint8_t *) TCCR0_ADDRESS )
#define TCNT0   *((volatile uint8_t *) TCNT0_ADDRESS )
#define OCR0    *((volatile uint8_t *) OCR0_ADDRESS  )
#define TIMSK   *((volatile uint8_t *) TIMSK_ADDRESS )
#define TIFR    *((volatile uint8_t *) TIFR_ADDRESS  )
#define SREG    *((volatile uint8_t *) 0x5F)//


typedef enum {
	CS00 = 0 ,
	CS01     ,
	CS02     ,
	WGM01    ,
	COM00    ,
	COM01    ,
	WGM00    ,
	FOC0
}TCCR0_BIT_Reg;

#define TOIE0    (uint8_t)0
#define OCIE0    (uint8_t)1

#define TOV0     (uint8_t)0
#define OCF0     (uint8_t)1





#define GIE   7//








#endif /* MCAL_TIMER_TIMER_PRAIVATE_H_ */
