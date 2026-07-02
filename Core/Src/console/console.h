/*
 * console.h
 *
 *  Created on: Jun 23, 2026
 *      Author: user
 */

#ifndef SRC_CONSOLE_CONSOLE_H_
#define SRC_CONSOLE_CONSOLE_H_


#define RX_BUFFER_SIZE 64
#define TX_BUFFER_SIZE 1024


typedef struct {
    uint8_t buf[RX_BUFFER_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;
} RingBuffer_rx;

typedef struct {
    uint8_t buf[TX_BUFFER_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;
} RingBuffer_tx;

// Stany maszyny menu
typedef enum {
    STATE_MAIN_MENU  = 0,
    STATE_DAC0_VALUE,
	STATE_DAC1_VALUE,
    STATE_ADC_READ,
	STATE_DAC_REGISTERS,
    STATE_STREAM,
    STATE_FREQUENCY,
} MenuState;

extern RingBuffer_rx rxBuf;
extern RingBuffer_tx txBuf;

void     rx_rb_init(RingBuffer_rx *rb);
uint8_t  rx_rb_put(RingBuffer_rx *rb, uint8_t data);
uint8_t  rx_rb_get(RingBuffer_rx *rb, uint8_t *data);
uint8_t  rx_rb_available(RingBuffer_rx *rb);


void     tx_rb_init(RingBuffer_tx *rb);
uint8_t  tx_rb_put(RingBuffer_tx *rb, uint8_t data);
uint8_t  tx_rb_get(RingBuffer_tx *rb, uint8_t *data);
uint8_t  tx_rb_available(RingBuffer_tx *rb);

void Menu_Print(void);
void Menu_Process(void);

void console_process(void);



#endif /* SRC_CONSOLE_CONSOLE_H_ */
