#include "stm32f10x.h"
#include "bsp_LED.h"

void delay(u16 t)
{
	u16 tt;
	while(t--)
	{
		tt=1000;
		while(tt--);
	}
}

int main(void)
{
//	LED_GPIO_Config;
		RED_LED_GPIO_Config();
	YELLOW_LED_GPIO_Config();
	GREEN_LED_GPIO_Config();
	while (1)
	{
		
	RED_LED_ON;
	delay(1000);
	RED_LED_OFF;
  YELLOW_LED_ON;
	delay(1000);
	YELLOW_LED_OFF;
	GREEN_LED_ON;
	delay(1000);
	GREEN_LED_OFF;
	}
	
	
}
