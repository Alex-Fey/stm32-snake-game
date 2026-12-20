/* ===== ALEX CODE START ============================================================================================ */

#ifndef SNAKE_IO_H
#define SNAKE_IO_H

#include <stdint.h>
#include "stm32h5xx_hal.h"

extern ADC_HandleTypeDef hadc1;

// Button And LED Macros

#define LED_PORT_RED          GPIOC
#define BTN_PORT_BLUE         GPIOC
#define BTN_PORT_GREEN        GPIOC
#define LED_PORT_YELLOW       GPIOC

#define LED_MODER_RED         GPIO_MODER_MODE2
#define BTN_MODER_BLUE        GPIO_MODER_MODE3
#define BTN_MODER_GREEN       GPIO_MODER_MODE4
#define LED_MODER_YELLOW      GPIO_MODER_MODE5

#define LED_MODER_YELLOW_OUT  GPIO_MODER_MODE5_0
#define LED_MODER_RED_OUT     GPIO_MODER_MODE2_0
                              // Already in input mode (00)


#define BTN_PUPDR_BLUE        GPIO_PUPDR_PUPD3
#define BTN_PUPDR_GREEN       GPIO_PUPDR_PUPD4



#define BTN_PUPDR_PD_BLUE     GPIO_PUPDR_PUPD3_1 // Pull-down (10)
#define BTN_PUPDR_PD_GREEN    GPIO_PUPDR_PUPD4_1 // Pull-down (10)


#define LED_BIT_RED           GPIO_ODR_OD2
#define BTN_BIT_BLUE          GPIO_IDR_ID3
#define BTN_BIT_GREEN         GPIO_IDR_ID4
#define LED_BIT_YELLOW        GPIO_ODR_OD5

/**
* Sets up GPIO for the red and yellow LEDs, and turns them on.
*/
void init_leds();

/**
* Sets an LED to be on or off.
* @param color The LED to set ('r', 'y' for red, yellow).
* @param on 1 to turn the LED on, 0 to turn it off.
*/
void set_led(char color, int on);

/**
* Sets up GPIO for the blue and green buttons.
*/
void init_buttons();

/**
* Reads whether a button is pressed.
* @param color The button to read ('r', 'b', 'g', 'y' for red, blue, green, yellow).
* @return 1 if the button is pressed, or 0 if it's not pressed.
*/
int read_button(char color);

/**
* @return The state of the two buttons as an int where each button is assigned a bit and 0=off, 1=on.
* Bit bit 1 = green, bit 2 = blue.
* Example: 00000010b means the blue button is pressed.
*/
uint8_t pressed_buttons();

/**
* Initializes an ADC.
*/
void init_adc();

/**
* Reads that ADC and returns an int where the first 12 LSBs contain the data.
* Min: 0 = 0V
* Max: 4095 = 3.3V
*/
uint32_t read_adc();

/**
* Converts an ADC value from 0 to 4095 to a frame time value from 2 to 100.
*/
uint32_t adc_to_frame_time(uint32_t adc_value);

#endif

/* ===== ALEX CODE END ============================================================================================== */