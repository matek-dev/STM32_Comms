#pragma once
#include "main.h"
#include "CommStatus.hpp"
#include <cstdint>

class I2cComm
{
public:
    explicit I2cComm(I2C_HandleTypeDef *hi2c) : hi2c_(hi2c) {}

    CommStatus writeReg8(uint16_t dev7, uint8_t reg, uint8_t value, uint32_t to = 50);
    CommStatus readReg8(uint16_t dev7, uint8_t reg, uint8_t &value, uint32_t to = 50);

    CommStatus writeReg16(uint16_t dev7, uint16_t reg, uint8_t value, uint32_t to = 50);
    CommStatus readReg16(uint16_t dev7, uint16_t reg, uint8_t &value, uint32_t to = 50);

    CommStatus writeMem(uint16_t dev7, uint16_t memAddr, uint16_t memSize,
                        const uint8_t *data, uint16_t len, uint32_t to = 100);
    CommStatus readMem(uint16_t dev7, uint16_t memAddr, uint16_t memSize,
                       uint8_t *data, uint16_t len, uint32_t to = 100);

    // simple scan (returns first found or 0xFFFF if none)
    uint16_t scanFirst(uint32_t toPerAddr = 5);

private:
    I2C_HandleTypeDef *hi2c_;
};
