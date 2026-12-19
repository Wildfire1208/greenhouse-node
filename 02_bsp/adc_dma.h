#ifndef __ADC_DMA_H
#define __ADC_DMA_H

#include "stm32f1xx_hal.h"

extern ADC_HandleTypeDef hadc1;
extern DMA_HandleTypeDef hdma_adc1;
extern uint16_t adc_buf[4];

void ADC_DMA_Init(void);

#endif


