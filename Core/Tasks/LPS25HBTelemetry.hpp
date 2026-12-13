#pragma once

#include "Devices/LPS25HB/LPS25HB_Async.hpp"
#include "Peripherals/UART/Interfaces/IUart_IT.hpp"


class LPS25HBTelemetry
{
private:
    Device::LPS25HB_Async& sensor;
    Peripherals::IUart_IT& uart;
    Device::LPS25HBMeasuremntSample sample{};

public:
    explicit LPS25HBTelemetry(Device::LPS25HB_Async& sensor_, Peripherals::IUart_IT& uart_);

    void Read();
    void Print();
};