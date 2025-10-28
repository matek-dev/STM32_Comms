#include "main.h"
#include "UartComm.hpp"
#include "I2cComm.hpp"
#include "SpiComm.hpp"
// #include "CanComm.hpp"  // if used

extern UART_HandleTypeDef huart2;
extern I2C_HandleTypeDef hi2c1;
extern SPI_HandleTypeDef hspi1;
// extern CAN_HandleTypeDef  hcan1;

static uint8_t UART_RX[256];

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_DMA_Init();
    MX_USART2_UART_Init();
    MX_I2C1_Init();
    MX_SPI1_Init();
    // MX_CAN1_Init();

    UartComm uart(&huart2, UART_RX, sizeof(UART_RX));
    I2cComm i2c(&hi2c1);
    SpiComm spi(&hspi1, GPIOA, GPIO_PIN_4); // example CS: PA4

    uart.begin();
    uart.writeStr("Booting...\r\n");

    // I2C: probe first device
    auto found = i2c.scanFirst();
    if (found != 0xFFFF)
    {
        uart.writeStr("I2C device found at 0x");
        char buf[8];
        snprintf(buf, sizeof(buf), "%02X\r\n", (unsigned)found);
        uart.write(reinterpret_cast<uint8_t *>(buf), strlen(buf));
    }

    // SPI: read example reg 0x00
    uint8_t whoami = 0;
    if (spi.readReg(0x00, whoami) == CommStatus::OK)
    {
        char line[32];
        snprintf(line, sizeof(line), "SPI WHOAMI=0x%02X\r\n", whoami);
        uart.write(reinterpret_cast<uint8_t *>(line), strlen(line));
    }

    // CAN?
    // CanComm can(&hcan1);
    // can.begin(0x000, 0x000); // open filter

    uint8_t in[32];
    for (;;)
    {
        // echo any UART
        const auto n = uart.read(in, sizeof(in));
        if (n)
            uart.write(in, n);

        HAL_Delay(1);
    }
}
