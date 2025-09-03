#include "stm32f10x.h"                  // Device header

/*TIM1用于计时 每各1ms进行一次计数or进中断*/
void TIM_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);
	
	TIM_ITConfig(TIM1,TIM_IT_Update,ENABLE);
	TIM_TimeBaseInitTypeDef  TIM_TimeInitStructer;
	TIM_TimeInitStructer.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TimeInitStructer.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeInitStructer.TIM_Period=1000-1;
	TIM_TimeInitStructer.TIM_Prescaler=72-1;
	TIM_TimeInitStructer.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM1,&TIM_TimeInitStructer);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
	
	NVIC_InitTypeDef NVIC_InitStructer;
	NVIC_InitStructer.NVIC_IRQChannel=TIM1_UP_IRQn;
	NVIC_InitStructer.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStructer.NVIC_IRQChannelPreemptionPriority=1;
	NVIC_InitStructer.NVIC_IRQChannelSubPriority=2;
	NVIC_Init(&NVIC_InitStructer);
	
	TIM_Cmd(TIM1,ENABLE);
}
