/*
 * bit_math.h
 *
 *  Created on: Nov 17, 2023
 *      Author: Bunny
 */

#ifndef SERV_BIT_MATH_H_
#define SERV_BIT_MATH_H_

#include <stdint.h>

#define CLR_BIT(reg, bit)    ((reg) &= (uint8_t)~(1U << (bit)))
#define SET_BIT(reg, bit)    ((reg) |= (uint8_t)(1U << (bit)))
#define TOGGLE_BIT(reg, bit) ((reg) ^= (uint8_t)(1U << (bit)))
#define GET_BIT(reg, bit)    ((uint8_t)(((reg) >> (bit)) & 1U))

#endif /* SERV_BIT_MATH_H_ */
