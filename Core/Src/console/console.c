/*
 * console.c
 *
 *  Created on: Jun 23, 2026
 *      Author: user
 */
#include "main.h"
#include "console.h"
#include "../AD3542R.h"
#include <stdint.h>

RingBuffer_rx rxBuf;
RingBuffer_tx txBuf;

extern uRegs_t regs;

MenuState  gMenuState = STATE_MAIN_MENU;

void rx_rb_init(RingBuffer_rx *rb) {
    rb->head = rb->tail = 0;
}
void tx_rb_init(RingBuffer_tx *rb) {
    rb->head = rb->tail = 0;
}

uint8_t rx_rb_put(RingBuffer_rx *rb, uint8_t data) {
    uint16_t next = (rb->head + 1) % RX_BUFFER_SIZE;
    if (next == rb->tail) return 0; // bufor pełny
    rb->buf[rb->head] = data;
    rb->head = next;
    return 1;
}

uint8_t rx_rb_get(RingBuffer_rx *rb, uint8_t *data) {
    if (rb->head == rb->tail) return 0; // bufor pusty
    *data = rb->buf[rb->tail];
    rb->tail = (rb->tail + 1) % RX_BUFFER_SIZE;
    return 1;
}

uint8_t rx_rb_available(RingBuffer_rx *rb) {
    return rb->head != rb->tail;
}


uint8_t tx_rb_put(RingBuffer_tx *rb, uint8_t data) {
    uint16_t next = (rb->head + 1) % TX_BUFFER_SIZE;
    if (next == rb->tail) return 0; // bufor pełny
    rb->buf[rb->head] = data;
    rb->head = next;
    return 1;
}

uint8_t tx_rb_get(RingBuffer_tx *rb, uint8_t *data) {
    if (rb->head == rb->tail) return 0; // bufor pusty
    *data = rb->buf[rb->tail];
    rb->tail = (rb->tail + 1) % TX_BUFFER_SIZE;
    return 1;
}

uint8_t tx_rb_available(RingBuffer_tx *rb) {
    return rb->head != rb->tail;
}

void console_send(const char *str) {
    while (*str) {
        tx_rb_put(&txBuf, *str++);
    }
    // włącz przerwanie TXE żeby zaczęło wysyłać
    USART2->CR1 |= USART_CR1_TXEIE;
}

void console_send_char(uint8_t c) {
    tx_rb_put(&txBuf, c);
    USART2->CR1 |= USART_CR1_TXEIE;
}

void console_parse(char  *cmdBuf)
{

}

// Wywołuj w głównej pętli
void console_process(void) {
    uint8_t byte;
    static char cmdBuf[64];
    static uint8_t idx = 0;

    while (rx_rb_get(&rxBuf, &byte)) {
        if (byte == '\r' || byte == '\n') {
            cmdBuf[idx] = '\0';
            if (idx > 0) console_parse(cmdBuf); // parsuj komendę
            idx = 0;
        } else if (idx < sizeof(cmdBuf) - 1) {
            cmdBuf[idx++] = byte;
        }
    }
}

void Menu_Print(void) {
	  console_send(
	        "\r\n"
	        "+--------------------------------------+\r\n"
	        "|       ADC_DAC_Converters             |\r\n"
	        "|           Main Menu                  |\r\n"
	        "|         Choose function:             |\r\n"
	        "+--------------------------------------+\r\n"
	        "|  1.  DAC Initialization              |\r\n"
	        "|  2.  DAC Read Registers              |\r\n"
	        "|  3.  Set DAC0 output value           |\r\n"
	        "|  4.  Set DAC1 output value           |\r\n"
	        "|  5.  Read DAC OUT registers          |\r\n"
	        "|  6.  Read ADC value                  |\r\n"
	        "|  7.  Stream - Sawtooth wave          |\r\n"
	        "|  8.  Stream - Sine wave              |\r\n"
	        "|  9.  Stream - Square wave            |\r\n"
	        "|  10. ADC Calibration                 |\r\n"
	        "|  11. Settings (frequency)            |\r\n"
	        "|  12. Help / Info                     |\r\n"
	        "+--------------------------------------+\r\n"
	    );
    console_send("Select [1-12]: ");
}
static void print_exit_hint(void) {
    console_send("  (type 'q' + ENTER to return to main menu)\r\n");
}

// ----------------------------------------------------------------
// Podmenu: wpisywanie wartości DAC
// ----------------------------------------------------------------
static void Handle_DAC0_Value(char *cmd) {
    if (cmd[0] == 'q' || cmd[0] == 'Q') {
        console_send("\r\n>> Returning to main menu...\r\n");
        gMenuState = STATE_MAIN_MENU;
        Menu_Print();
        return;
    }

    int val = atoi(cmd);
    if (val < 0 || val > 65535) {
        console_send(">> Error: value must be 0-65535\r\n");
        console_send("Enter value [0-65535]: ");
        return;
    }

    char buf[48];
    AD3542R_SetDAC0((uint16_t)val);
    snprintf(buf, sizeof(buf), ">> DAC0 set to: %d\r\n", val);
    console_send(buf);
    console_send("Enter value [0-65535] or 'q' to exit: ");
}


static void Handle_DAC1_Value(char *cmd) {
    if (cmd[0] == 'q' || cmd[0] == 'Q') {
        console_send("\r\n>> Returning to main menu...\r\n");
        gMenuState = STATE_MAIN_MENU;
        Menu_Print();
        return;
    }

    int val = atoi(cmd);
    if (val < 0 || val > 65535) {
        console_send(">> Error: value must be 0-65535\r\n");
        console_send("Enter value [0-65535]: ");
        return;
    }

    char buf[48];
    AD3542R_SetDAC1((uint16_t)val);
    snprintf(buf, sizeof(buf), ">> DAC0 set to: %d\r\n", val);
    console_send(buf);
    console_send("Enter value [0-65535] or 'q' to exit: ");
}

// ----------------------------------------------------------------
// Podmenu: ciągły odczyt ADC (wyświetlanie przez SysTick/główną pętlę)
// ----------------------------------------------------------------
static void Handle_ADC_Read(char *cmd) {
    if (cmd[0] == 'q' || cmd[0] == 'Q') {
        console_send("\r\n>> ADC read stopped.\r\n");
        gMenuState = STATE_MAIN_MENU;
        Menu_Print();
    }
    // inne komendy ignorujemy — odczyt działa w tle
}

// ----------------------------------------------------------------
// Podmenu: stream
// ----------------------------------------------------------------
static void Handle_Stream(char *cmd) {
    if (cmd[0] == 'q' || cmd[0] == 'Q') {
        console_send("\r\n>> Stream stopped.\r\n");
        // Stream_Stop();
        gMenuState = STATE_MAIN_MENU;
        Menu_Print();
    }
}

// ----------------------------------------------------------------
// Podmenu: ustawienie częstotliwości
// ----------------------------------------------------------------
static void Handle_Frequency(char *cmd) {
    if (cmd[0] == 'q' || cmd[0] == 'Q') {
        console_send("\r\n>> Returning to main menu...\r\n");
        gMenuState = STATE_MAIN_MENU;
        Menu_Print();
        return;
    }

    int freq = atoi(cmd);
    if (freq <= 0) {
        console_send(">> Error: frequency must be > 0 Hz\r\n");
        console_send("Enter frequency [Hz]: ");
        return;
    }

    char buf[48];
    // Stream_SetFrequency((uint32_t)freq);
    snprintf(buf, sizeof(buf), ">> Frequency set to: %d Hz\r\n", freq);
    console_send(buf);
    console_send("Enter frequency [Hz] or 'q' to exit: ");
}

void Print_Regs(uRegs_t *r) {
    char buf[512];

    snprintf(buf, sizeof(buf),
        "00:%02X 01:%02X 02:%02X 03:%02X 04:%02X 05:%02X 06:%02X\r\n"
        "0A:%02X 0B:%02X 0C:%02X 0D:%02X 0E:%02X 0F:%02X\r\n"
        "10:%02X 11:%02X 14:%02X 15:%02X 16:%02X 17:%02X 18:%02X 19:%02X\r\n",
        r->sAD3542R_t.INTERFACE_CONFIG_A, r->sAD3542R_t.INTERFACE_CONFIG_B,
        r->sAD3542R_t.DEVICE_CONFIG,      r->sAD3542R_t.CHIP_TYPE,
        r->sAD3542R_t.PRODUCT_ID_L,       r->sAD3542R_t.PRODUCT_ID_H,
        r->sAD3542R_t.CHIP_GRADE,
        r->sAD3542R_t.SCRATCH_PAD,        r->sAD3542R_t.SPI_REVISION,
        r->sAD3542R_t.VENDOR_L,           r->sAD3542R_t.VENDOR_H,
        r->sAD3542R_t.STREAM_MODE,        r->sAD3542R_t.TRANSFER_REGISTER,
        r->sAD3542R_t.INTERFACE_CONFIG_C, r->sAD3542R_t.INTERFACE_STATUS_A,
        r->sAD3542R_t.INTERFACE_CONFIG_D, r->sAD3542R_t.REFERENCE_CONFIG,
        r->sAD3542R_t.ERR_ALARM_MASK,     r->sAD3542R_t.ERR_STATUS,
        r->sAD3542R_t.POWERDOWN_CONFIG,   r->sAD3542R_t.CH0_CH1_OUTPUT_RANGE
    );

    console_send(buf);
}
void DAC_Registers_Process(void) {
    static uint32_t lastTick = 0;
    static uint32_t tick_debug ;
    tick_debug = GetTick();

    if ((tick_debug - lastTick) < 1000) return;
    lastTick = GetTick();

    AD3542R_ReadConfig(&regs);
    Print_Regs(&regs);

    console_send("  ('q' + ENTER to exit)\r\n");
}

static void Handle_DAC_Registers(char *cmd) {
    if (cmd[0] == 'q' || cmd[0] == 'Q') {
        console_send("\r\n>> DAC register read stopped.\r\n");
        gMenuState = STATE_MAIN_MENU;
        Menu_Print();
    }
    // inne komendy ignorujemy
}


void DAC_Init(void)
{
	AD3542R_Init();
}

void AD3542R_ReadDACOut(void) {
    // CH0_DAC_16B: LSB=0x29, MSB=0x2A
    uint8_t ch0_hi = AD3542R_Read(0x2A);
    uint8_t ch0_lo = AD3542R_Read(0x29);
    uint16_t ch0 = ((uint16_t)ch0_hi << 8) | ch0_lo;

    // CH1_DAC_16B: LSB=0x2B, MSB=0x2C
    uint8_t ch1_hi = AD3542R_Read(0x2C);
    uint8_t ch1_lo = AD3542R_Read(0x2B);
    uint16_t ch1 = ((uint16_t)ch1_hi << 8) | ch1_lo;

    // przeliczenie na mV dla zakresu 0–5V (bez float)
    uint32_t ch0_mv = ((uint32_t)ch0 * 5000) / 65535;
    uint32_t ch1_mv = ((uint32_t)ch1 * 5000) / 65535;

    char buf[128];
    snprintf(buf, sizeof(buf),
        "DAC0: 0x%04X (H:%02X L:%02X) = %lu mV\r\n"
        "DAC1: 0x%04X (H:%02X L:%02X) = %lu mV\r\n",
        ch0, ch0_hi, ch0_lo, (unsigned long)ch0_mv,
        ch1, ch1_hi, ch1_lo, (unsigned long)ch1_mv);

    console_send(buf);
}

static void Menu_Execute(uint8_t choice) {
    switch (choice) {
        case 1:
            console_send("\r\n>> DAC0 Initialization...\r\n");
            DAC_Init();
            console_send("   DAC0 ready.\r\n");
            // zostajemy w STATE_MAIN_MENU
            Menu_Print();
            break;

        case 2:
        	 console_send("\r\n>> DAC Read Registers (every 500ms)\r\n");
        	 console_send("  ('q' + ENTER to exit)\r\n");
        	 gMenuState = STATE_DAC_REGISTERS;   // ← wejście do podmenu
            break;

        case 3:
            console_send("\r\n>> Set DAC0 output value\r\n");
            print_exit_hint();
            console_send("Enter value [0-65535] or 'q' to exit: ");
            gMenuState = STATE_DAC0_VALUE;   // ← wejście do podmenu
            break;

        case 4:
        	 console_send("\r\n>> Set DAC1 output value\r\n");
        	 print_exit_hint();
        	 console_send("Enter value [0-65535] or 'q' to exit: ");
        	 gMenuState = STATE_DAC1_VALUE;   // ← wejście do podmenu
            break;

        case 5:
            console_send("\r\n>> AD3542 - read DAC_OUT regs\r\n");
            print_exit_hint();
            AD3542R_ReadDACOut();
            Menu_Print();
            // Stream_Sawtooth_Start();
            //gMenuState = STATE_STREAM;
            break;

        case 6:
            console_send("\r\n>> Stream - Sine wave started\r\n");
            print_exit_hint();
            // Stream_Sine_Start();
            gMenuState = STATE_STREAM;
            break;

        case 7:
            console_send("\r\n>> Stream - Square wave started\r\n");
            print_exit_hint();
            // Stream_Square_Start();
            gMenuState = STATE_STREAM;
            break;

        case 8:
            console_send("\r\n>> ADC Calibration...\r\n");
            // ADC_Calibrate();
            console_send("   Calibration done.\r\n");
            Menu_Print();
            break;

        case 9:
            console_send("\r\n>> Frequency Settings\r\n");
            print_exit_hint();
            console_send("Enter frequency [Hz]: ");
            gMenuState = STATE_FREQUENCY;
            break;

        case 10:
            console_send("\r\n╔══════════════════════════════════════╗\r\n");
            console_send(  "║           Help / Info                ║\r\n");
            console_send(  "╠══════════════════════════════════════╣\r\n");
            console_send(  "║  ADC_DAC_Converters v1.0             ║\r\n");
            console_send(  "║  STM32L476 | 80MHz | SysTick 1ms    ║\r\n");
            console_send(  "║  Non-blocking UART | SPI DMA         ║\r\n");
            console_send(  "║  Enter number + ENTER to select      ║\r\n");
            console_send(  "║  'q' + ENTER to exit submenu         ║\r\n");
            console_send(  "╚══════════════════════════════════════╝\r\n");
            Menu_Print();
            break;

        default:
            console_send("\r\n>> Unknown option! Please select 1-10\r\n");
            Menu_Print();
            break;
    }
}


void Menu_Process(void) {
    static char    cmdBuf[16];
    static uint8_t idx = 0;
    uint8_t byte;


    // --- Procesy cykliczne zależne od stanu ---
    if (gMenuState == STATE_DAC_REGISTERS) {
      DAC_Registers_Process();
    }
    if (gMenuState == STATE_ADC_READ) {
        //ADC_Print_Process();
    }

    if (dac_alert_flag)
    {
        dac_alert_flag = 0;

        /* odczytaj rejestr ERR_STATUS żeby dowiedzieć się co się stało */
        uint8_t err_status = AD3542R_Read(0x17);
        console_send("\r\n>> ALERT occured - ");
        if (err_status & 0x01) { console_send("RESET\r\n");}
        if (err_status & 0x10) { console_send("MEM CRC\r\n"); }
        if (err_status & 0x20) { console_send("SPI STREAM\r\n"); }
        if (err_status & 0x40) { console_send("VOLT REF.\r\n"); }
        if (err_status == 0) { console_send("without reason\r\n"); }
        /* wyczyść ERR_STATUS przez zapis 0x00 */
        AD3542R_Write(0x17, 0x00);
    }

    while (rx_rb_get(&rxBuf, &byte)) {     // ← rx_rb_get

        console_send_char(byte);           // echo

        if (byte == '\r' || byte == '\n') {
            cmdBuf[idx] = '\0';
            console_send("\r\n");

            if (idx > 0) {
                switch (gMenuState) {
                    case STATE_MAIN_MENU:
                        Menu_Execute((uint8_t)atoi(cmdBuf));
                        break;
                    case STATE_DAC_REGISTERS:
                    	Handle_DAC_Registers(cmdBuf);   // ← nowy
                        break;
                    case STATE_DAC0_VALUE:
                        Handle_DAC0_Value(cmdBuf);
                        break;
                    case STATE_DAC1_VALUE:
                        Handle_DAC1_Value(cmdBuf);
                        break;
                    case STATE_ADC_READ:
                        Handle_ADC_Read(cmdBuf);
                        break;
                    case STATE_STREAM:
                        Handle_Stream(cmdBuf);
                        break;
                    case STATE_FREQUENCY:
                        Handle_Frequency(cmdBuf);
                        break;
                }
            }
            idx = 0;

        } else if (byte == 0x08 || byte == 0x7F) {
            if (idx > 0) {
                idx--;
                console_send("\b \b");
            }
        } else if (idx < sizeof(cmdBuf) - 1) {
            cmdBuf[idx++] = byte;
        }
    }
}
