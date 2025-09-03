#include "stm32f10x.h"                  // Device header
<<<<<<< HEAD
=======
#include "Delay.h"
>>>>>>> 91798321c2152b5d036d1cbbdb1389842f0817cf

void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
<<<<<<< HEAD
	GPIO_InitTypeDef GPIO_InitSturcter;
	GPIO_InitSturcter.GPIO_Mode=GPIO_Mode_Out_OD;
	GPIO_InitSturcter.GPIO_Pin=GPIO_Pin_8;
	GPIO_InitSturcter.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitSturcter);
}

void LED_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_8);
=======
	GPIO_InitTypeDef GPIO_InitStructer;
	GPIO_InitStructer.GPIO_Mode=GPIO_Mode_Out_OD;
	GPIO_InitStructer.GPIO_Pin=GPIO_Pin_1;
	GPIO_InitStructer.GPIO_Speed=GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOA,&GPIO_InitStructer);
}


void LED_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_1);
>>>>>>> 91798321c2152b5d036d1cbbdb1389842f0817cf
}

void LED_OFF(void)
{
<<<<<<< HEAD
	GPIO_SetBits(GPIOA,GPIO_Pin_8);
}

=======
	GPIO_SetBits(GPIOA,GPIO_Pin_1);
}

void LED_Trigger(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_1);
	Delay_ms(10);
	GPIO_SetBits(GPIOA,GPIO_Pin_1);
}
>>>>>>> 91798321c2152b5d036d1cbbdb1389842f0817cf
