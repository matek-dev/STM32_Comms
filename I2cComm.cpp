#include "I2cComm.hpp"

static CommStatus toStatus(HAL_StatusTypeDef s)
{
    switch (s)
    {
    case HAL_OK:
        return CommStatus::OK;
    case HAL_BUSY:
        return CommStatus::Busy;
    case HAL_TIMEOUT:
        return CommStatus::Timeout;
    default:
        return CommStatus::Error;
    }
}

CommStatus I2cComm::writeReg8(uint16_t dev7, uint8_t reg, uint8_t value, uint32_t to)
{
    return toStatus(HAL_I2C_Mem_Write(hi2c_, dev7 << 1, reg, I2C_MEMADD_SIZE_8BIT, &value, 1, to));
}

CommStatus I2cComm::readReg8(uint16_t dev7, uint8_t reg, uint8_t &value, uint32_t to)
{
    return toStatus(HAL_I2C_Mem_Read(hi2c_, dev7 << 1, reg, I2C_MEMADD_SIZE_8BIT, &value, 1, to));
}

CommStatus I2cComm::writeReg16(uint16_t dev7, uint16_t reg, uint8_t value, uint32_t to)
{
    return toStatus(HAL_I2C_Mem_Write(hi2c_, dev7 << 1, reg, I2C_MEMADD_SIZE_16BIT, &value, 1, to));
}

CommStatus I2cComm::readReg16(uint16_t dev7, uint16_t reg, uint8_t &value, uint32_t to)
{
    return toStatus(HAL_I2C_Mem_Read(hi2c_, dev7 << 1, reg, I2C_MEMADD_SIZE_16BIT, &value, 1, to));
}

CommStatus I2cComm::writeMem(uint16_t dev7, uint16_t memAddr, uint16_t memSize,
                             const uint8_t *data, uint16_t len, uint32_t to)
{
    if (!data || !len)
        return CommStatus::InvalidArg;
    auto sz = (memSize == 2) ? I2C_MEMADD_SIZE_16BIT : I2C_MEMADD_SIZE_8BIT;
    return toStatus(HAL_I2C_Mem_Write(hi2c_, dev7 << 1, memAddr, sz, const_cast<uint8_t *>(data), len, to));
}

CommStatus I2cComm::readMem(uint16_t dev7, uint16_t memAddr, uint16_t memSize,
                            uint8_t *data, uint16_t len, uint32_t to)
{
    if (!data || !len)
        return CommStatus::InvalidArg;
    auto sz = (memSize == 2) ? I2C_MEMADD_SIZE_16BIT : I2C_MEMADD_SIZE_8BIT;
    return toStatus(HAL_I2C_Mem_Read(hi2c_, dev7 << 1, memAddr, sz, data, len, to));
}

uint16_t I2cComm::scanFirst(uint32_t toPerAddr)
{
    for (uint16_t addr = 1; addr < 0x7F; ++addr)
    {
        if (HAL_I2C_IsDeviceReady(hi2c_, addr << 1, 1, toPerAddr) == HAL_OK)
            return addr;
    }
    return 0xFFFF;
}
