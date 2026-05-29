#include <stm32f10x.h>
#include <stm32f10x_rcc.h>
#include <stm32f10x_gpio.h> 
#include <stm32f10x_tim.h>

void GPIO_SETUP(void);
void TIM_SETUP(void);

int main(void){

    GPIO_SETUP();
    TIM_SETUP();

    while(1){}
}

void GPIO_SETUP(void){

    GPIO_InitTypeDef GPIO_InitStructure_A6;
    GPIO_InitStructure_A6.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStructure_A6.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure_A6.GPIO_Speed = GPIO_Speed_50MHz;
    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
    GPIO_Init(GPIOA, &GPIO_InitStructure_A6);

}

void TIM_SETUP(void){

    TIM_TimeBaseInitTypeDef TIM3_InitStructure;
    TIM3_InitStructure.TIM_Period = 39999;
    TIM3_InitStructure.TIM_Prescaler = 36;
    TIM3_InitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM3_InitStructure.TIM_ClockDivision = 0;
    
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    TIM_TimeBaseInit(TIM3, &TIM3_InitStructure);

    TIM_OCInitTypeDef TIM3_OCInitStructure;
    TIM3_OCInitStructure.TIM_OCMode= TIM_OCMode_PWM1;
    TIM3_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM3_OCInitStructure.TIM_Pulse = 4999;
    TIM3_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;

    TIM_OC1Init(TIM3, &TIM3_OCInitStructure);

    TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);

    TIM_ARRPreloadConfig(TIM3, ENABLE);

    TIM_Cmd(TIM3, ENABLE);
}