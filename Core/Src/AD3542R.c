/*
 * AD3542R.c
 *
 *  Created on: Jun 9, 2026
 *      Author: user
 */
#include "main.h"
#include "stm32l476xx.h"
#include "AD3542R.h"




extern SPI_HandleTypeDef hspi2;

volatile uRegs_t regs;


void AD3542R_Write(uint8_t addr, uint8_t data) {
    uint8_t buf[2] = { addr & 0x7F, data };  // bit7=0 = zapis
    HAL_GPIO_WritePin(DACX_CS_GPIO_Port, DACX_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, buf, 2, 10);
    HAL_GPIO_WritePin(DACX_CS_GPIO_Port, DACX_CS_Pin, GPIO_PIN_SET);
}

uint8_t AD3542R_Read(uint8_t addr) {
    uint8_t tx[2] = { addr | 0x80, 0x00 };  // bit7=1 = odczyt
    uint8_t rx[2] = {0};
    HAL_GPIO_WritePin(DACX_CS_GPIO_Port, DACX_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi2, tx, rx, 2, 10);
    HAL_GPIO_WritePin(DACX_CS_GPIO_Port, DACX_CS_Pin, GPIO_PIN_SET);
    return rx[1];
}

void AD3542R_Init(void) {
    // 1. Software reset
   // AD3542R_Write(0x00, 0x81);   // INTERFACE_CONFIG_A: SW reset
   // Delay_ms(10);

    // 2. Single instruction mode (wyłącz streaming)
    AD3542R_Write(0x01, 0x18);   // INTERFACE_CONFIG_B

    // 3. Wyczyść status
    AD3542R_Write(0x11, 0xFF);   // INTERFACE_STATUS_A: clear flags

    // 4. Referencja wewnętrzna 2.5V
    AD3542R_Write(0x15, 0x02);

    // 5. Zakres wyjściowy CH0 i CH1: 0–5V
    AD3542R_Write(0x19, 0x11);   // CH0_CH1_OUTPUT_RANGE

    // 6. Transfer enable
    AD3542R_Write(0x0F, 0x01);   // TRANSFER_REGISTER

    AD3542R_Write(0x17, 0x01);
}


void AD3542R_ReadConfig(uRegs_t *r) {
    r->sAD3542R_t.INTERFACE_CONFIG_A   = AD3542R_Read(0x00);
    r->sAD3542R_t.INTERFACE_CONFIG_B   = AD3542R_Read(0x01);
    r->sAD3542R_t.DEVICE_CONFIG        = AD3542R_Read(0x02);
    r->sAD3542R_t.CHIP_TYPE            = AD3542R_Read(0x03);
    r->sAD3542R_t.PRODUCT_ID_L         = AD3542R_Read(0x04);
    r->sAD3542R_t.PRODUCT_ID_H         = AD3542R_Read(0x05);
    r->sAD3542R_t.CHIP_GRADE           = AD3542R_Read(0x06);
    r->sAD3542R_t.SCRATCH_PAD          = AD3542R_Read(0x0A);
    r->sAD3542R_t.SPI_REVISION         = AD3542R_Read(0x0B);
    r->sAD3542R_t.VENDOR_L             = AD3542R_Read(0x0C);
    r->sAD3542R_t.VENDOR_H             = AD3542R_Read(0x0D);
    r->sAD3542R_t.STREAM_MODE          = AD3542R_Read(0x0E);
    r->sAD3542R_t.TRANSFER_REGISTER    = AD3542R_Read(0x0F);
    r->sAD3542R_t.INTERFACE_CONFIG_C   = AD3542R_Read(0x10);
    r->sAD3542R_t.INTERFACE_STATUS_A   = AD3542R_Read(0x11);
    r->sAD3542R_t.INTERFACE_CONFIG_D   = AD3542R_Read(0x14);
    r->sAD3542R_t.REFERENCE_CONFIG     = AD3542R_Read(0x15);
    r->sAD3542R_t.ERR_ALARM_MASK       = AD3542R_Read(0x16);
    r->sAD3542R_t.ERR_STATUS           = AD3542R_Read(0x17);
    r->sAD3542R_t.POWERDOWN_CONFIG     = AD3542R_Read(0x18);
    r->sAD3542R_t.CH0_CH1_OUTPUT_RANGE = AD3542R_Read(0x19);
}

void AD3542_set_DAC_16bit(uint8_t channel, uint16_t value)
{
    uint8_t tx[4];

    // wybór adresu rejestru LSB
    if (channel == 0)
        tx[0] = 0x29;   // CH0_DAC_16B_L
    else
        tx[0] = 0x2B;   // CH1_DAC_16B_L

    // pakowanie wartości
    tx[1] =    value & 0xFF;  // LSB
    tx[2] =   value >> 8;   // MSB

    // transmisja SPI
    DACX_CS_GPIO_Port->ODR &= ~DACX_CS_Pin;
    HAL_SPI_Transmit(&hspi2, tx, 4, HAL_MAX_DELAY);
    DACX_CS_GPIO_Port->ODR |= DACX_CS_Pin;
}


void AD3542R_WriteDAC(uint8_t addr_msb, uint16_t value) {
    uint8_t buf[3] = {
        addr_msb & 0x7F,
        (uint8_t)(value >> 8),
        (uint8_t)(value & 0xFF)
    };

    HAL_GPIO_WritePin(DACX_CS_GPIO_Port, DACX_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, buf, 3, 10);
    HAL_GPIO_WritePin(DACX_CS_GPIO_Port, DACX_CS_Pin, GPIO_PIN_SET);

    // impuls LDAC: HIGH -> LOW -> (przytrzymaj) -> HIGH
    //HAL_GPIO_WritePin(DACX_LDAC_GPIO_Port, DACX_LDAC_Pin, GPIO_PIN_SET);
   // HAL_GPIO_WritePin(DACX_LDAC_GPIO_Port, DACX_LDAC_Pin, GPIO_PIN_RESET);
  //  for (volatile int i = 0; i < 10; i++);  // krótkie opóźnienie na szerokość impulsu
   // HAL_GPIO_WritePin(DACX_LDAC_GPIO_Port, DACX_LDAC_Pin, GPIO_PIN_SET);
}


void AD3542R_SetDAC0(uint16_t value) {
    AD3542R_WriteDAC(0x2A, value);   // CH0_DAC_16B, MSB=0x2A
}

void AD3542R_SetDAC1(uint16_t value) {
    AD3542R_WriteDAC(0x2C, value);   // CH1_DAC_16B, MSB=0x2C
}

void AD3542R_EnableStreamMode(void)
{
	AD3542R_WriteDAC(0x0E, 0x02);  // bit0 = 1 → stream mode ON
}

void DAC_DisableStreamMode(void)
{
	AD3542R_WriteDAC(0x0E, 0x00);  // powrót do normalnego trybu
}


