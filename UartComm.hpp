#pragma once
#include "main.h"
#include "CommStatus.hpp"
#include <cstdint>
#include <cstddef>

class UartComm
{
public:
    UartComm(UART_HandleTypeDef *huart,
             uint8_t *rxBuf, size_t rxLen)
        : huart_(huart), rxBuf_(rxBuf), rxLen_(rxLen) {}

    // start RX DMA (circular)
    CommStatus begin();

    // write raw bytes (blocking). For DMA TX, add a HAL_UART_Transmit_DMA path.
    CommStatus write(const uint8_t *data, size_t len, uint32_t timeout_ms = 100);

    // convenience for C-strings
    CommStatus writeStr(const char *s, uint32_t timeout_ms = 100);

    // non-blocking read from ring (returns bytes copied)
    size_t read(uint8_t *out, size_t maxLen);

    // bytes currently in ring
    size_t available() const;

private:
    UART_HandleTypeDef *huart_;
    uint8_t *rxBuf_;
    size_t rxLen_;
    volatile size_t rxHead_ = 0; // what HAL has written up to

    size_t dmaPos_() const; // current DMA write index
    void updateHead_();     // sync rxHead_ with DMA position
};
