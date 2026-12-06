/*
 * Joystick.c
 *
 * Created on: Mar 25, 2024
 *     Author: Aiden Wiehn
 */

#include <HAL/HAL.h>

void initADC()
{
    ADC14_enableModule();

    ADC14_initModule(ADC_CLOCKSOURCE_SYSOSC, ADC_PREDIVIDER_1, ADC_DIVIDER_1, 0);

    // TODO #2: Read the lab manual for more information
    ADC14_configureMultiSequenceMode(ADC_MEM0, ADC_MEM1, true);

    // This configures the ADC in manual conversion mode
    // Software will start each conversion.
    ADC14_enableSampleTimer(ADC_AUTOMATIC_ITERATION);
}

void startADC()
{
    // Starts the ADC with the first conversion
    // in repeat-mode, subsequent conversions run automatically
    ADC14_enableConversion();
    ADC14_toggleConversionTrigger();
}

// Interfacing the Joystick with ADC (making the proper connections in software)
void initJoyStick()
{

    // This configures ADC_MEM0 to store the result from
    // input channel A15 (Joystick X), in non-differential input mode
    // (non-differential means: only a single input pin)
    // The reference for Vref- and Vref+ are VSS and VCC respectively
    ADC14_configureConversionMemory(ADC_MEM0,
    ADC_VREFPOS_AVCC_VREFNEG_VSS, ADC_INPUT_A15, ADC_NONDIFFERENTIAL_INPUTS);

    // This selects the GPIO as analog input
    // A15 is multiplexed on GPIO port P6 pin PIN0
    GPIO_setAsPeripheralModuleFunctionInputPin(GPIO_PORT_P6,
    GPIO_PIN0, GPIO_TERTIARY_MODULE_FUNCTION);

    // TODO #3: Add code here to configure the Y-axis on the joystick
    ADC14_configureConversionMemory(ADC_MEM1,
                                  ADC_VREFPOS_AVCC_VREFNEG_VSS,
                                  ADC_INPUT_A9,
                                  ADC_NONDIFFERENTIAL_INPUTS);

    GPIO_setAsPeripheralModuleFunctionInputPin(GPIO_PORT_P4,
    GPIO_PIN4, GPIO_TERTIARY_MODULE_FUNCTION);
}

Joystick Joystick_construct()
{
    // The Joystick object which will be returned at the end of construction
    Joystick Joystick;

    initADC();
    initJoyStick();
    startADC();
    Joystick.moveReady = true;

    // Return the constructed Joystick object to the user
    return Joystick;
}

// Refreshes the Joystick input
void Joystick_refresh(Joystick *joystick_p)
{
    // TODO #4: Add code here to read the results from ADC_MEM0 and ADC_MEM1
    // and store them in the x and y variables
    joystick_p->x = ADC14_getResult(ADC_MEM0);
    joystick_p->y = ADC14_getResult(ADC_MEM1);
}

// Returns the x position of the joystick
int return_Joystick_X(Joystick *joystick_p)
{
    return joystick_p->x;
}

// Returns the y position of the joystick
int return_Joystick_Y(Joystick *joystick_p)
{
    return joystick_p->y;
}

bool Joystick_isPressedToLeft(Joystick *joystick_p)
{
    return (joystick_p->x < 3000);
}

bool Joystick_isPressedToRight(Joystick *joystick_p)
{
    return (joystick_p->x > 12000);
}

bool Joystick_isPressedToUp(Joystick* joystick_p) {
    return (joystick_p->y > 12000);
}

// Checks if Joystick was reset to its neutral position
// before the movement to forbid continuous movement
bool Joystick_isTappedToUp(Joystick *joystick_p)
{
    if (Joystick_isNeutral(joystick_p)){
        joystick_p->moveReady = true;
    }

    if (joystick_p->moveReady && joystick_p->y > 12000) {
        joystick_p->moveReady = false;
        return true;
    }

    return false;
}

bool Joystick_isPressedToDown(Joystick* joystick_p) {
    return (joystick_p->y < 3000);
}

// Checks if Joystick was reset to its neutral position
// before the movement to forbid continuous movement
bool Joystick_isTappedToDown(Joystick *joystick_p)
{
    if (Joystick_isNeutral(joystick_p)){
        joystick_p->moveReady = true;
    }

    if (joystick_p->moveReady && joystick_p->y < 3000) {
        joystick_p->moveReady = false;
        return true;
    }

    return false;
}

bool Joystick_isNeutral(Joystick *joystick_p)
{
    return (joystick_p->y > 3000) && (joystick_p->y < 12000) && (joystick_p->x > 3000) && (joystick_p->x < 12000);
}
