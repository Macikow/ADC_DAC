/*
 * systick.c
 *
 *  Created on: Jun 24, 2026
 *      Author: user
 */

#include "systick.h"
#include "main.h"

volatile uint32_t tick = 0;

void SysTick_Init(void) {
    SysTick_Config(80000000 / 1000);  // 1ms @ 80MHz
}

//void SysTick_Handler(void) {
//    tick++;
//}

uint32_t GetTick(void) {
    return tick;
}

void Delay_ms(uint32_t ms) {
    uint32_t start = GetTick();
    while ((GetTick() - start) < ms);
}
