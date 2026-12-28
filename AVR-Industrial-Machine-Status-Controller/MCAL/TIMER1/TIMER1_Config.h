/*
 * TIMER1_Config.h
 *
 *  Created on: Feb 10, 2023
 *      Author: Bunny
 */

#ifndef MCAL_TIMER1_TIMER1_CONFIG_H_
#define MCAL_TIMER1_TIMER1_CONFIG_H_

#include <stdint.h>

/***** Clock Select ENABLE TIMER*****/
/*****---TIMER1 SELSET FACTOR---*****/
#define TIMER1_FACTOR_NO             ((0 << CS12) | (0 << CS11) | (0 << CS10))    // 0U
#define TIMER1_FACTOR_1              ((0 << CS12) | (0 << CS11) | (1 << CS10))    // 1U
#define TIMER1_FACTOR_8              ((0 << CS12) | (1 << CS11) | (0 << CS10))    // 2U
#define TIMER1_FACTOR_64             ((0 << CS12) | (1 << CS11) | (1 << CS10))    // 3U
#define TIMER1_FACTOR_256            ((1 << CS12) | (0 << CS11) | (0 << CS10))    // 4U
#define TIMER1_FACTOR_1024           ((1 << CS12) | (0 << CS11) | (1 << CS10))    // 5U
#define TIMER1_FACTOR_EXT_FALLING    ((1 << CS12) | (1 << CS11) | (0 << CS10))    // 6U
#define TIMER1_FACTOR_EXT_RISING     ((1 << CS12) | (1 << CS11) | (1 << CS10))    // 7U


#define TIMER1_CLOCK_SELECT      TIMER1_FACTOR_8


/*********** TIMER1 Mask CLear********/
#define TIMER1_CLOCK_STOP     (uint8_t)0xF8

/*********** Timer1 Noise**************/
#define TIMER1_NO_NOISE     0
#define TIMER1_NOISE        1
#define TIMER1_NOISE_SEL   TIMER1_NO_NOISE

/***************Timer1 Compare output********************/
#define NORMAL_PORT_COMP      (uint8_t)0x00
#define TOGGLE_COMP           (uint8_t)0x50
#define CLEAR_ON_COMP         (uint8_t)0xA0
#define SET_ON_COMP           (uint8_t)0xF0

#define TIMER1_COMP_OUTPUT    NORMAL_PORT_COMP

/************ Timer1 Mode *****************/

#define TIMER1_NORMAL          0U
#define TIMER1_FAST_PWM_MODE  14U
#define TIMER1_CTC_MODE        4U
#define TIMER1_PHASE_CORRECT  10U

#define TIMER1_MODE   TIMER1_CTC_MODE

#endif /* MCAL_TIMER1_TIMER1_CONFIG_H_ */
