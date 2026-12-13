#pragma once

#include "Devices/ICM20948/ICM20948_Async_Spi.hpp"
#include "Peripherals/UART/Interfaces/IUart_IT.hpp"

class ICM20948Telemetry
{
private:
    Device::ICM20948_Async_Spi& accelerometer;
    Peripherals::IUart_IT& uart;
    std::optional<AccelerometerGyroSample> sample = std::nullopt;
    bool initializationNotPrintedOrChanged = true;

public:
    explicit ICM20948Telemetry(Device::ICM20948_Async_Spi& accelerometer_, Peripherals::IUart_IT& uart_);

    void Read();
    void Print();
};