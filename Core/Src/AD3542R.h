/*
 * AD3542R.h
 *
 *  Created on: Jun 9, 2026
 *      Author: user
 */

#ifndef SRC_AD3542R_H_
#define SRC_AD3542R_H_

#define STRUCT_SIZE 0x20
#define DAC_BUF_SIZE    256  // ile próbek w buforze

uint8_t dac_tx_buf[(DAC_BUF_SIZE * 2) + 1];

volatile uint8_t dac_dma_done = 0;

typedef union __attribute__((packed))
{
	struct {
		 // 0x00 – 0x06
		    uint8_t INTERFACE_CONFIG_A;        // 0x00
		    uint8_t INTERFACE_CONFIG_B;        // 0x01
		    uint8_t DEVICE_CONFIG;             // 0x02
		    uint8_t CHIP_TYPE;                 // 0x03
		    uint8_t PRODUCT_ID_L;              // 0x04
		    uint8_t PRODUCT_ID_H;              // 0x05
		    uint8_t CHIP_GRADE;                // 0x06

		    // 0x07 – 0x09 (brak rejestrów)
		    uint8_t RESERVED_07;               // 0x07
		    uint8_t RESERVED_08;               // 0x08
		    uint8_t RESERVED_09;               // 0x09

		    // 0x0A – 0x0F
		    uint8_t SCRATCH_PAD;               // 0x0A
		    uint8_t SPI_REVISION;              // 0x0B
		    uint8_t VENDOR_L;                  // 0x0C
		    uint8_t VENDOR_H;                  // 0x0D
		    uint8_t STREAM_MODE;               // 0x0E
		    uint8_t TRANSFER_REGISTER;         // 0x0F

		    // 0x10 – 0x11
		    uint8_t INTERFACE_CONFIG_C;        // 0x10
		    uint8_t INTERFACE_STATUS_A;        // 0x11

		    // 0x12 – 0x13 (brak)
		    uint8_t RESERVED_12;               // 0x12
		    uint8_t RESERVED_13;               // 0x13

		    // 0x14 – 0x19
		    uint8_t INTERFACE_CONFIG_D;        // 0x14
		    uint8_t REFERENCE_CONFIG;          // 0x15
		    uint8_t ERR_ALARM_MASK;            // 0x16
		    uint8_t ERR_STATUS;                // 0x17
		    uint8_t POWERDOWN_CONFIG;          // 0x18
		    uint8_t CH0_CH1_OUTPUT_RANGE;      // 0x19

//		    // 0x1A – 0x27 (brak)
//		    uint8_t RESERVED_1A;               // 0x1A
//		    uint8_t RESERVED_1B;               // 0x1B
//		    uint8_t RESERVED_1C;               // 0x1C
//		    uint8_t RESERVED_1D;               // 0x1D
//		    uint8_t RESERVED_1E;               // 0x1E
//		    uint8_t RESERVED_1F;               // 0x1F
//		    uint8_t RESERVED_20;               // 0x20
//		    uint8_t RESERVED_21;               // 0x21
//		    uint8_t RESERVED_22;               // 0x22
//		    uint8_t RESERVED_23;               // 0x23
//		    uint8_t RESERVED_24;               // 0x24
//		    uint8_t RESERVED_25;               // 0x25
//		    uint8_t RESERVED_26;               // 0x26
//		    uint8_t RESERVED_27;               // 0x27
//
//		    // 0x28 – 0x2F (FAST MODE)
//		    uint8_t HW_LDAC_16B;               // 0x28
//
//		    uint8_t CH0_DAC_16B_L;             // 0x29
//		    uint8_t CH0_DAC_16B_H;             // 0x2A
//
//		    uint8_t CH1_DAC_16B_L;             // 0x2B
//		    uint8_t CH1_DAC_16B_H;             // 0x2C
//
//		    uint8_t DAC_PAGE_16B_L;            // 0x2D
//		    uint8_t DAC_PAGE_16B_H;            // 0x2E
//
//		    uint8_t CH_SELECT_16B;             // 0x2F
//
//		    // 0x30 – 0x37 (FAST MODE INPUT)
//		    uint8_t INPUT_PAGE_16B_L;          // 0x30
//		    uint8_t INPUT_PAGE_16B_H;          // 0x31
//
//		    uint8_t SW_LDAC_16B;               // 0x32
//
//		    uint8_t CH0_INPUT_16B_L;           // 0x33
//		    uint8_t CH0_INPUT_16B_H;           // 0x34
//
//		    uint8_t CH1_INPUT_16B_L;           // 0x35
//		    uint8_t CH1_INPUT_16B_H;           // 0x36
//
//		    uint8_t HW_LDAC_24B1;              // 0x37
//
//		    // 0x38 – 0x3F (PRECISION MODE)
//		    uint8_t CH0_DAC_24B1_L;            // 0x38
//		    uint8_t CH0_DAC_24B1_M;            // 0x39
//		    uint8_t CH0_DAC_24B1_H;            // 0x3A
//
//		    uint8_t CH1_DAC_24B1_L;            // 0x3B
//		    uint8_t CH1_DAC_24B1_M;            // 0x3C
//		    uint8_t CH1_DAC_24B1_H;            // 0x3D
//
//		    uint8_t DAC_PAGE_24B1_L;           // 0x3E
//		    uint8_t DAC_PAGE_24B1_M;           // 0x3F
//		    uint8_t DAC_PAGE_24B1_H;           // 0x40
//
//		    uint8_t CH_SELECT_24B1;            // 0x41
//
//		    uint8_t INPUT_PAGE_24B1_L;         // 0x42
//		    uint8_t INPUT_PAGE_24B1_M;         // 0x43
//		    uint8_t INPUT_PAGE_24B1_H;         // 0x44
//
//		    uint8_t SW_LDAC_24B1;              // 0x45
//
//		    uint8_t CH0_INPUT_24B1_L;          // 0x46
//		    uint8_t CH0_INPUT_24B1_M;          // 0x47
//		    uint8_t CH0_INPUT_24B1_H;          // 0x48
//
//		    uint8_t CH1_INPUT_24B1_L;          // 0x49
//		    uint8_t CH1_INPUT_24B1_M;          // 0x4A
//		    uint8_t CH1_INPUT_24B1_H;          // 0x4B};
		    } sAD3542R_t;
		    uint8_t registers[STRUCT_SIZE];
}uRegs_t;

void AD3542R_Write(uint8_t addr, uint8_t data);
uint8_t AD3542R_Read(uint8_t addr) ;
void AD3542R_Init(void);


void AD3542R_SetDAC0(uint16_t value);
void AD3542R_SetDAC1(uint16_t value);


void AD3542_set_DAC_16bit(uint8_t channel, uint16_t value);

#endif /* SRC_AD3542R_H_ */
