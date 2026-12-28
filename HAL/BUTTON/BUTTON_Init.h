/*
 * BUTTON_Init.h
 *
 *  Created on: 21 Dec 2026
 *      Author: zeyad
 */

#ifndef BUTTON_INIT_H_
#define BUTTON_INIT_H_

#include "../../SERV/std_type.h"

void Button_Init(void);

uint8_t Button_IsPressed(uint8_t Copyu8PinNum,
                         uint32_t Copy32Timer);

#endif
