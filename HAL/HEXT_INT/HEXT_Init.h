/*
 * ext_init.h
 *
 *  Created on: Sep 22, 2023
 *      Author: hp
 */

#ifndef HAL_HEXT_INT_HEXT_INIT_H_
#define HAL_HEXT_INT_HEXT_INIT_H_

#include <stdint.h>

#define HEXT_INT0    (uint8_t)0
#define HEXT_INT1    (uint8_t)1
#define HEXT_INT2    (uint8_t)2


#define FALLING   (uint8_t)0
#define RISSING   (uint8_t)1
#define LOW       (uint8_t)2
#define ANY_LOG   (uint8_t)3



extern void (*ISR_FUN_INT0)(void);
extern void (*ISR_FUN_INT1)(void);
extern void (*ISR_FUN_INT2)(void);

/* Assign the callback before init. The application enables global interrupts. */
void HEXT_vidInit(uint8_t u8ExtIntNum , uint8_t u8ISRStCont);


#endif /* MCAL_EXT_EXT_INIT_H_ */
