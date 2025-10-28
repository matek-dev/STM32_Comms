#pragma once
#include "main.h"
#include "CommStatus.hpp"
#include <cstdint>
#include <cstddef>

class SpiComm
{
public:
    SpiComm(SPI_HandleTypeDef *hspi, GPIO_TypeDef *csPort, uint16_t csPin)
        : hspi_(hspi), csPort_(csPort), csPin_(csPin) {}

    CommStatus transfer(const uint8_t *tx, uint8_t *rx, size_t len, uint32_t to = 100);
    CommStatus write(const uint8_t *tx, size_t len, uint32_t to = 100);
    CommStatus read(uint8_t *rx, size_t len, uint32_t to = 100);

    // common register patterns (RW bit convention is device-specific)
    CommStatus writeReg(uint8_t reg, uint8_t val, uint32_t to = 100);
    CommStatus readReg(uint8_t reg, uint8_t &val, uint32_t to = 100);

private:
    void csLow_() { HAL_GPIO_WritePin(csPort_, csPin_, GPIO_PIN_RESET); }
    void csHigh_() { HAL_GPIO_WritePin(csPort_, csPin_, GPIO_PIN_SET); }

    SPI_HandleTypeDef *hspi_;
    GPIO_TypeDef *csPort_;
    uint16_t csPin_;
};
