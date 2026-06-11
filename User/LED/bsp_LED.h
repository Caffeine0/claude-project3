#ifndef __BSP_LED_H
#define __BSP_LED_H

#define RED_LED_GPIO_PORT 		GPIOA
#define RED_LED_GPIO_CLK 			RCC_APB2Periph_GPIOA
#define RED_LED_GPIO_PIN 			GPIO_Pin_11
#define RED_LED_ON 						GPIO_SetBits(GPIOA, GPIO_Pin_11)
#define RED_LED_OFF 					GPIO_ResetBits(GPIOA, GPIO_Pin_11)

#define YELLOW_LED_GPIO_PORT 	GPIOA
#define YELLOW_LED_GPIO_CLK 	RCC_APB2Periph_GPIOA
#define YELLOW_LED_GPIO_PIN 	GPIO_Pin_12
#define YELLOW_LED_ON 				GPIO_SetBits(GPIOA, GPIO_Pin_12)
#define YELLOW_LED_OFF 				GPIO_ResetBits(GPIOA, GPIO_Pin_12)

#define GREEN_LED_GPIO_PORT 	GPIOB
#define GREEN_LED_GPIO_CLK 		RCC_APB2Periph_GPIOB
#define GREEN_LED_GPIO_PIN 		GPIO_Pin_5
#define GREEN_LED_ON 					GPIO_SetBits(GPIOB, GPIO_Pin_5)
#define GREEN_LED_OFF 				GPIO_ResetBits(GPIOB, GPIO_Pin_5)

void LED_GPIO_Config(void);
void RED_LED_GPIO_Config(void);
void YELLOW_LED_GPIO_Config(void);
void GREEN_LED_GPIO_Config(void);

#endif
