#pragma once
#include "main.h"
#include "CommStatus.hpp"
#include <cstdint>

class CanComm
{
public:
    explicit CanComm(CAN_HandleTypeDef *hcan) : hcan_(hcan) {}

    CommStatus begin(uint32_t stdIdFilter = 0, uint32_t stdIdMask = 0); // simple mask filter
    CommStatus transmitStd(uint32_t stdId, const uint8_t *data, uint8_t len);
    CommStatus receiveStd(uint32_t &stdId, uint8_t *data, uint8_t &len, uint32_t timeout_ms = 10);

private:
    CAN_HandleTypeDef *hcan_;
};
