/* ===== ALEX CODE START ============================================================================================ */

#include "snake_io.h"
#include "stm32h5xx_hal.h"

ADC_HandleTypeDef hadc1; // Global

void init_buttons() {
    
    BTN_PORT_BLUE->MODER &= ~BTN_MODER_BLUE;        // Clear pin mode bits
    BTN_PORT_BLUE->PUPDR &= ~BTN_PUPDR_BLUE;        // Same for PUPDR
    BTN_PORT_BLUE->PUPDR |= BTN_PUPDR_PD_BLUE;      // Set pull-down (10)

    BTN_PORT_GREEN->MODER &= ~BTN_MODER_GREEN;      // Clear pin mode bits
    BTN_PORT_GREEN->PUPDR &= ~BTN_PUPDR_GREEN;      // Same for PUPDR
    BTN_PORT_GREEN->PUPDR |= BTN_PUPDR_PD_GREEN;    // Set pull-down (10)

}

void init_leds(){
    LED_PORT_RED->MODER &= ~LED_MODER_RED;
    LED_PORT_RED->MODER |= LED_MODER_RED_OUT;
    LED_PORT_RED->ODR |= LED_BIT_RED;

    LED_PORT_YELLOW->MODER &= ~LED_MODER_YELLOW;
    LED_PORT_YELLOW->MODER |= LED_MODER_YELLOW_OUT;
    LED_PORT_YELLOW->ODR |= LED_BIT_YELLOW;
}

void set_led(char color, int on) {
    if (color == 'r' && on == 0) {
        LED_PORT_RED->ODR &= ~LED_BIT_RED;
    } else if (color == 'r' && on == 1) {
        LED_PORT_RED->ODR |= LED_BIT_RED;
    } else if (color == 'y' && on == 0) {
        LED_PORT_YELLOW->ODR &= ~LED_BIT_YELLOW;
    } else if (color == 'y' && on == 1) {
        LED_PORT_YELLOW->ODR |= LED_BIT_YELLOW;
    }
}

int read_button(char color) {
    switch (color) {
        case 'b':
            return (BTN_PORT_BLUE->IDR & BTN_BIT_BLUE) > 0;
        case 'g':
            return (BTN_PORT_GREEN->IDR & BTN_BIT_GREEN) > 0;
        default:
            return 0;
    }
}

uint8_t pressed_buttons() {
    uint8_t the_number = 0;

    if ((BTN_PORT_GREEN->IDR & BTN_BIT_GREEN) > 0) {
        the_number |= 1;
    } else if ((BTN_PORT_BLUE->IDR & BTN_BIT_BLUE) > 0) {
        the_number |= 2;
    }

    return the_number;
}

void init_adc() {
    // Enable the ADC clock
    __HAL_RCC_ADC_CLK_ENABLE();

    // Configure global settings
    hadc1.Instance = ADC1;

    hadc1.Init = (ADC_InitTypeDef) {
		.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV1,
		.ScanConvMode = ADC_SCAN_DISABLE,
		.EOCSelection = ADC_EOC_SINGLE_CONV,
		.NbrOfConversion = 1,
	};

    // Write global settings and power up ADC
    HAL_ADC_Init(&hadc1);

    // Configure channel settings
    ADC_ChannelConfTypeDef ChannelConf1 = {
        .Channel = ADC_CHANNEL_0,
        .Rank = ADC_REGULAR_RANK_1,
        .SamplingTime = ADC_SAMPLETIME_2CYCLES_5,
        .SingleDiff = ADC_SINGLE_ENDED,
        .OffsetNumber = ADC_OFFSET_NONE,
    };

    HAL_ADC_ConfigChannel(&hadc1, &ChannelConf1);

    // Calibrate the ADC
    HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);
}

uint32_t read_adc() {
    HAL_ADC_Start(&hadc1);

    HAL_ADC_PollForConversion(&hadc1, 100); // blocking

    return HAL_ADC_GetValue(&hadc1);
}

uint32_t adc_to_frame_time(uint32_t adc_value) {
    uint32_t value = adc_value * 100 / 4095;
    if (value >= 2) {
        return value;
    } else { return 2; }
}

/* ===== ALEX CODE END ============================================================================================== */