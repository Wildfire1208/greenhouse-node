/**
 ******************************************************************************
 * @file     main.c
 * @brief    ADC1 单通道 + DMA 采集
 ******************************************************************************
 */

#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "adc_dma.h"

int main(void)
{
    HAL_Init();
    sys_stm32_clock_init(RCC_PLL_MUL9);
    delay_init(72);
    usart_init(115200);
    led_init();

    printf("\r\nADC DMA 实验已启动\r\n");

    ADC_DMA_Init();
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buf, 4);

    while (1)
    {
        printf("ADC: %u %u %u %u\r\n", adc_buf[0],adc_buf[1],adc_buf[2],adc_buf[3]);
        LED0_TOGGLE();
        delay_ms(100);
    }
}

