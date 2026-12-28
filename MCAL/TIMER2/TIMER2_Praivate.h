/*
 * TIMER_Praivate.h
 *
 *  Created on: Feb 8, 2023
 *      Author: Bunny
 */

#ifndef MCAL_TIMER2_TIMER2_PRAIVATE_H_
#define MCAL_TIMER2_TIMER2_PRAIVATE_H_

#include <stdint.h>

#define ISR(vector)  															\
	void vector(void)	__attribute__((signal,used,externally_visible));		\
	void vector(void)

#define TCCR2_ADDRESS  (0x45)
#define TCNT2_ADDRESS  (0x44)
#define OCR2_ADDRESS   (0x43)
#define ASSR_ADDRESS   (0x42)
#define TIMSK_ADDRESS  (0x59)
#define TIFR_ADDRESS   (0x58)

#define TCCR2   *((volatile uint8_t *) TCCR2_ADDRESS )
#define TCNT2   *((volatile uint8_t *) TCNT2_ADDRESS )
#define OCR2    *((volatile uint8_t *) OCR2_ADDRESS  )
#define ASSR    *((volatile uint8_t *) ASSR_ADDRESS  )
#define TIMSK   *((volatile uint8_t *) TIMSK_ADDRESS )
#define TIFR    *((volatile uint8_t *) TIFR_ADDRESS  )
#define SREG    *((volatile uint8_t *) 0x5F)//

/***----GIE_BIT---**/
#define GIE   7//

/*----ASSR---*/
#define AS2   (uint8_t)3




typedef enum {
	CS20 = 0 ,
	CS21     ,
	CS22     ,
	WGM21    ,
	COM20    ,
	COM21    ,
	WGM20    ,
	FOC2
}TCCR2_BIT_Reg;

#define TOIE2    (uint8_t)6
#define OCIE2    (uint8_t)7


#define TOV2 6
#define OCF2 7

#define TIMER2_TCR2UB (1U << 0)
#define TIMER2_OCR2UB (1U << 1)
#define TIMER2_TCN2UB (1U << 2)
#define TIMER2_UPDATE_BUSY (TIMER2_TCR2UB | TIMER2_OCR2UB | TIMER2_TCN2UB)

#endif /* MCAL_TIMER2_TIMER2_PRAIVATE_H_ */
