/*
 * TimerA.c
 *
 *  Created on: Nov 14, 2026
 *      Author: micha
 */


#include <HAL/TimerA.h>
void initPWM()
{
    // BUZZER
    GPIO_setAsOutputPin(GPIO_PORT_P2, GPIO_PIN7);
    GPIO_setOutputLowOnPin(GPIO_PORT_P2, GPIO_PIN7);
    GPIO_setAsPeripheralModuleFunctionOutputPin(GPIO_PORT_P2, GPIO_PIN7, GPIO_PRIMARY_MODULE_FUNCTION);

}

void initBuzzerTimer(float f_PWM) {
    // f_SMCLK = 3 MHz
    // P = 1
    // f_tick = f_SMCLK / P = f_SMCLK
    // N = f_tick * 1/f_PWM

    Timer_A_PWMConfig pwmConfig_buzzer;

    pwmConfig_buzzer.clockSource = TIMER_A_CLOCKSOURCE_SMCLK;

    pwmConfig_buzzer.clockSourceDivider = TIMER_A_CLOCKSOURCE_DIVIDER_1; // P

    pwmConfig_buzzer.timerPeriod = f_SMCLK * (1/f_PWM);

    pwmConfig_buzzer.compareOutputMode = TIMER_A_OUTPUTMODE_RESET_SET;

    pwmConfig_buzzer.dutyCycle = pwmConfig_buzzer.timerPeriod * FIFTY_PERCENT;

    pwmConfig_buzzer.compareRegister = TIMER_A_CAPTURECOMPARE_REGISTER_4;

    Timer_A_generatePWM(TIMER_A0_BASE, &pwmConfig_buzzer);
}

void stopBuzzer() {
    Timer_A_stopTimer(TIMER_A0_BASE);
}
