#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"

void Error_Handler(void);

#define A0_ADC_Pin GPIO_PIN_0
#define A0_ADC_GPIO_Port GPIOA
#define S1_Pin GPIO_PIN_1
#define S1_GPIO_Port GPIOA
#define USART_TX_Pin GPIO_PIN_2
#define USART_TX_GPIO_Port GPIOA
#define USART_RX_Pin GPIO_PIN_3
#define USART_RX_GPIO_Port GPIOA
#define D1_Pin GPIO_PIN_5
#define D1_GPIO_Port GPIOA
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define SWO_Pin GPIO_PIN_3
#define SWO_GPIO_Port GPIOB

// Richtige Pins für das 7-Segment Shiftregister
#define SEG_LAT_GPIO_Port GPIOB
#define SEG_LAT_Pin GPIO_PIN_5
#define SEG_SDI_GPIO_Port GPIOA
#define SEG_SDI_Pin GPIO_PIN_9
#define SEG_SFT_GPIO_Port GPIOA
#define SEG_SFT_Pin GPIO_PIN_8

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
