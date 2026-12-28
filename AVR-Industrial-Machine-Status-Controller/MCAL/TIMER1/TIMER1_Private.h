/*
 * TIMER1_Praivate.h
 *
 *  Created on: Feb 10, 2023
 *      Author: Bunny
 */

#ifndef MCAL_TIMER1_TIMER1_PRIVATE_H_
#define MCAL_TIMER1_TIMER1_PRIVATE_H_

#include <stdint.h>

#define ISR(vector)  															\
	void vector(void)	__attribute__((signal,used,externally_visible));		\
	void vector(void)



#define TCCR1A_ADDRESS  (0x4F)
#define TCCR1B_ADDRESS  (0x4E)
#define TCNT1H_ADDRESS  (0x4D)
#define TCNT1L_ADDRESS  (0x4C)
#define OCR1AH_ADDRESS  (0x4B)
#define OCR1AL_ADDRESS  (0x4A)
#define OCR1BH_ADDRESS  (0x49)
#define OCR1BL_ADDRESS  (0x48)
#define ICR1H_ADDRESS   (0x47)
#define ICR1L_ADDRESS   (0x46)
#define TIMSK_ADDRESS   (0x59)
#define TIFR_ADDRESS    (0x58)


#define TCCR1A   *((volatile uint8_t *) TCCR1A_ADDRESS )
#define TCCR1B   *((volatile uint8_t *) TCCR1B_ADDRESS )

#define TCNT1    *((volatile uint16_t *) TCNT1L_ADDRESS )
//#define TCNT1L   *((volatile uint8_t  *) TCNT1L_ADDRESS )
//#define TCNT1H   *((volatile uint8_t  *) TCNT1H_ADDRESS )

#define OCR1A    *((volatile uint16_t *) OCR1AL_ADDRESS )
//#define OCR1AL   *((volatile uint8_t  *) OCR1AL_ADDRESS )
//#define OCR1AH   *((volatile uint8_t  *) OCR1AH_ADDRESS )

#define OCR1B    *((volatile uint16_t *) OCR1BL_ADDRESS )
//#define OCR1BL   *((volatile uint8_t  *) OCR1BL_ADDRESS )
//#define OCR1BH   *((volatile uint8_t  *) OCR1BH_ADDRESS )

#define ICR1     *((volatile uint16_t *) ICR1L_ADDRESS  )
//#define ICR1L    *((volatile uint8_t  *) ICR1L_ADDRESS  )
//#define ICR1H    *((volatile uint8_t  *) ICR1H_ADDRESS  )


#define TIMSK    *((volatile uint8_t *) TIMSK_ADDRESS  )
#define TIFR     *((volatile uint8_t *) TIFR_ADDRESS   )



#define SREG    *((volatile uint8_t *) 0x5F)//

/***----GIE_BIT---**/
#define GIE   7//

/*****---TIMSK Interrupt Register Control Enable/Disable---*****/
#define TOIE1   2
#define OCIE1B  3
#define OCIE1A  4
#define TICIE1  5

/*****---TIMER1 Control BIT Register select the clock source---*****/
#define CS10   0
#define CS11   1
#define CS12   2


/*****---TIMER1_BIT_Register_Select_Mode---*****/

#define TCCR1A_WGM10  0
#define TCCR1A_WGM11  1
#define TCCR1B_WGM12  3
#define TCCR1B_WGM13  4

/********INP CAP********/
#define ICES1  (uint8_t)6
#define ICNC1  (uint8_t)7













/*****---TIMER1_BIT_Register_OUTPUT_Mode---****/

#define TCCR1A_COM1B0     4
#define TCCR1A_COM1B1     5
#define TCCR1A_COM1A0     6
#define TCCR1A_COM1A1     7





#define TOV1 2
#define OCF1A 4
#define OCF1B 3
#define ICF1 5

#endif /* MCAL_TIMER1_TIMER1_PRIVATE_H_ */
