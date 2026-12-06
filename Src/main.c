#include "stm32f4xx.h"

void SysTick_Handler(void);

volatile uint32_t ms_ticks = 0;
void SysTick_Handler(void){
	ms_ticks++;
}

int main(void) {
	SysTick->LOAD = 16000 - 1;
	SysTick->CTRL = 7;

	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

	// Светодиоды
    GPIOA->MODER &= ~(3U << 16);
    GPIOB->MODER &= ~((3U << 24) | (3U << 26) | (3U << 28) | (3U << 30));
    GPIOA->MODER |= (1U << 16);
    GPIOB->MODER |= (1U << 24) | (1U << 26) | (1U << 28) | (1U << 30);

    // Кнопка
    GPIOB->MODER &= ~(3U << 2);
    GPIOB->PUPDR &= ~(3U << 2);
    GPIOB->PUPDR |= (1U << 2);

    uint32_t delay_ms = 300;
    uint32_t last_btn_time = 0;
    uint8_t prev_btn = 1;


    uint32_t last_led_time = 0;
    int8_t step = 0;

	while(1){
	    uint8_t curr_btn = (GPIOB->IDR & (1U << 1)) ? 1 : 0;

	    if (prev_btn == 1 && curr_btn == 0){
	    	if(ms_ticks - last_btn_time >= 200){

	    		if (delay_ms == 300) delay_ms = 100;
	    		else if (delay_ms == 100) delay_ms = 30;
	    		else delay_ms = 300;

	    		last_btn_time = ms_ticks;
	    	}
	    }
	    if(ms_ticks - last_led_time >= delay_ms){
	    	last_led_time = ms_ticks;

	    	GPIOA->ODR &= ~(1U << 8);
	    	GPIOB->ODR &= ~((1U << 12) | (1U << 13) | (1U << 14) | (1U << 15));

	    	switch(step){
	    		case 0:
	    			GPIOB->ODR ^= (1U << 12);
	    			step = (step + 1) % 5;
	    			break;
	    		case 1:
	    			GPIOB->ODR ^= (1U << 13);
	    			step = (step + 1) % 5;
	    			break;
	    		case 2:
	    			GPIOB->ODR ^= (1U << 14);
	    			step = (step + 1) % 5;
	    			break;
	    		case 3:
	    			GPIOB->ODR ^= (1U << 15);
	    			step = (step + 1) % 5;
	    			break;
	    		case 4:
	    			GPIOA->ODR ^= (1U << 8);
	    			step = (step + 1) % 5;
	    			break;
	    	}

	    }
		prev_btn = curr_btn;
	}
}

