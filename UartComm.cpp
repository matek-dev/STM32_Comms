#include "UartComm.hpp"
#include <cstring>

extern "C"
{
    // HAL callback used to keep DMA circular RX running
    void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) { /* not used (circular) */ }
    void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart) { /* optional logging  */ }
}

CommStatus UartComm::begin()
{
    if (!huart_ || !rxBuf_ || rxLen_ == 0)
        return CommStatus::InvalidArg;

    // Start circular DMA reception (HAL uses the buffer fully)
    if (HAL_UART_Receive_DMA(huart_, rxBuf_, rxLen_) != HAL_OK)
        return CommStatus::Error;

    // Make DMA circular
    __HAL_DMA_DISABLE_IT(huart_->hdmarx, DMA_IT_HT); // half-transfer not needed
    return CommStatus::OK;
}

CommStatus UartComm::write(const uint8_t *data, size_t len, uint32_t timeout_ms)
{
    if (!huart_ || !data || len == 0)
        return CommStatus::InvalidArg;
    auto st = HAL_UART_Transmit(huart_, const_cast<uint8_t *>(data),
                                static_cast<uint16_t>(len), timeout_ms);
    switch (st)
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

CommStatus UartComm::writeStr(const char *s, uint32_t timeout_ms)
{
    return write(reinterpret_cast<const uint8_t *>(s), std::strlen(s), timeout_ms);
}

size_t UartComm::dmaPos_() const
{
    // NDTR = remaining items; DMA length - remaining = write index
    const size_t remaining = huart_->hdmarx->Instance->NDTR;
    return rxLen_ - remaining;
}

void UartComm::updateHead_()
{
    rxHead_ = dmaPos_();
}

size_t UartComm::available() const
{
    const size_t dmaPos = dmaPos_();
    if (dmaPos >= rxHead_)
        return dmaPos - rxHead_;
    return (rxLen_ - rxHead_) + dmaPos; // wrap
}

size_t UartComm::read(uint8_t *out, size_t maxLen)
{
    if (!out || maxLen == 0)
        return 0;

    size_t copied = 0;
    const size_t dmaPos = dmaPos_();

    while (copied < maxLen)
    {
        if (rxHead_ == dmaPos)
            break; // nothing new
        out[copied++] = rxBuf_[rxHead_++];
        if (rxHead_ >= rxLen_)
            rxHead_ = 0; // wrap
    }
    return copied;
}
