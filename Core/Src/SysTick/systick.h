/*
 * systick.h
 *
 *  Created on: Jun 24, 2026
 *      Author: user
 */

#ifndef SRC_SYSTICK_SYSTICK_H_
#define SRC_SYSTICK_SYSTICK_H_

#include <stdint.h>

void     SysTick_Init(void);
uint32_t GetTick(void);
void     Delay_ms(uint32_t ms);


#endif /* SRC_SYSTICK_SYSTICK_H_ */
