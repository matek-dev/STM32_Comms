#include "SpiComm.hpp"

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

CommStatus SpiComm::transfer(const uint8_t *tx, uint8_t *rx, size_t len, uint32_t to)
{
    if (!hspi_ || !len)
        return CommStatus::InvalidArg;
    csLow_();
    auto st = HAL_SPI_TransmitReceive(hspi_, const_cast<uint8_t *>(tx), rx, len, to);
    csHigh_();
    return toStatus(st);
}

CommStatus SpiComm::write(const uint8_t *tx, size_t len, uint32_t to)
{
    if (!hspi_ || !tx || !len)
        return CommStatus::InvalidArg;
    csLow_();
    auto st = HAL_SPI_Transmit(hspi_, const_cast<uint8_t *>(tx), len, to);
    csHigh_();
    return toStatus(st);
}

CommStatus SpiComm::read(uint8_t *rx, size_t len, uint32_t to)
{
    if (!hspi_ || !rx || !len)
        return CommStatus::InvalidArg;
    csLow_();
    auto st = HAL_SPI_Receive(hspi_, rx, len, to);
    csHigh_();
    return toStatus(st);
}

// Example convention: read = reg | 0x80, write = reg & 0x7F (adjust per device)
CommStatus SpiComm::writeReg(uint8_t reg, uint8_t val, uint32_t to)
{
    uint8_t buf[2] = {static_cast<uint8_t>(reg & 0x7F), val};
    return write(buf, 2, to);
}

CommStatus SpiComm::readReg(uint8_t reg, uint8_t &val, uint32_t to)
{
    uint8_t tx[2] = {static_cast<uint8_t>(reg | 0x80), 0x00};
    uint8_t rx[2] = {0, 0};
    auto st = transfer(tx, rx, 2, to);
    if (st == CommStatus::OK)
        val = rx[1];
    return st;
}
