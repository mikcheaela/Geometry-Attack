/*
 * TimerA.h
 *
 *  Created on: Apr 16, 2026
 *      Author: Aiden Wiehn
 */

#ifndef HAL_TIMERA_H_
#define HAL_TIMERA_H_

#include <ti/devices/msp432p4xx/driverlib/driverlib.h>
#include <HAL/LcdDriver/Crystalfontz128x128_ST7735.h>
#include <ti/grlib/grlib.h>
#include <stdio.h>
#include <stdint.h>

#define FIFTY_PERCENT 0.5
#define f_SMCLK 3000000

// Configured the GPIO pins for Timer A
void initPWM();

// Function responsible for initializing TimerA for the buzzer
void initBuzzerTimer(float f_PWM);

void stopBuzzer();

#endif /* HAL_TIMERA_H_ */
