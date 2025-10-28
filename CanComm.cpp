#include "CanComm.hpp"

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

CommStatus CanComm::begin(uint32_t stdIdFilter, uint32_t stdIdMask)
{
    if (HAL_CAN_Start(hcan_) != HAL_OK)
        return CommStatus::Error;

    CAN_FilterTypeDef f = {};
    f.FilterActivation = ENABLE;
    f.FilterBank = 0;
    f.FilterMode = CAN_FILTERMODE_IDMASK;
    f.FilterScale = CAN_FILTERSCALE_32BIT;
    f.FilterIdHigh = (stdIdFilter << 5);
    f.FilterIdLow = 0;
    f.FilterMaskIdHigh = (stdIdMask << 5);
    f.FilterMaskIdLow = 0;
    f.FilterFIFOAssignment = CAN_FILTER_FIFO0;
    if (HAL_CAN_ConfigFilter(hcan_, &f) != HAL_OK)
        return CommStatus::Error;

    if (HAL_CAN_ActivateNotification(hcan_, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
        return CommStatus::Error;

    return CommStatus::OK;
}

CommStatus CanComm::transmitStd(uint32_t stdId, const uint8_t *data, uint8_t len)
{
    if (!data || len > 8)
        return CommStatus::InvalidArg;

    CAN_TxHeaderTypeDef hdr = {};
    hdr.StdId = stdId;
    hdr.IDE = CAN_ID_STD;
    hdr.RTR = CAN_RTR_DATA;
    hdr.DLC = len;

    uint32_t mailbox;
    auto st = HAL_CAN_AddTxMessage(hcan_, &hdr, const_cast<uint8_t *>(data), &mailbox);
    return toStatus(st);
}

CommStatus CanComm::receiveStd(uint32_t &stdId, uint8_t *data, uint8_t &len, uint32_t timeout_ms)
{
    const uint32_t start = HAL_GetTick();
    while (HAL_CAN_GetRxFifoFillLevel(hcan_, CAN_RX_FIFO0) == 0U)
    {
        if ((HAL_GetTick() - start) > timeout_ms)
            return CommStatus::Timeout;
    }

    CAN_RxHeaderTypeDef hdr;
    if (HAL_CAN_GetRxMessage(hcan_, CAN_RX_FIFO0, &hdr, data) != HAL_OK)
        return CommStatus::Error;

    stdId = hdr.StdId;
    len = hdr.DLC;
    return CommStatus::OK;
}
