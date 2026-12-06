/*
 * Joystick.h
 *
 *  Created on: Mar 25, 2024
 *      Author: Aiden Wiehn
 */

#ifndef HAL_JOYSTICK_H_
#define HAL_JOYSTICK_H_

#include <ti/devices/msp432p4xx/driverlib/driverlib.h>


struct _Joystick
{
    uint_fast16_t x;
    uint_fast16_t y;
    bool moveReady;
};
typedef struct _Joystick Joystick;

/** Constructs a new Joystick object, given a valid port and pin. */
Joystick Joystick_construct();

int return_Joystick_X(Joystick* joystick_p);

int return_Joystick_Y(Joystick* joystick_p);

bool Joystick_isPressedToLeft(Joystick* joystick_p);

bool Joystick_isPressedToRight(Joystick* joystick_p);

bool Joystick_isPressedToUp(Joystick* joystick_p);

bool Joystick_isTappedToUp(Joystick *joystick_p);

bool Joystick_isPressedToDown(Joystick* joystick_p);

bool Joystick_isTappedToDown(Joystick *joystick_p);

bool Joystick_isNeutral(Joystick *joystick_p);

/** Refreshes this Joystick so the Joystick FSM now has new outputs to interpret */
void Joystick_refresh(Joystick* Joystick);

#endif /* HAL_JOYSTICK_H_ */
