#include "LPS25HBTelemetry.hpp"

#include <cstring>
#include <stdio.h>

LPS25HBTelemetry::LPS25HBTelemetry(Device::LPS25HB_Async& sensor_, Peripherals::IUart_IT& uart_)
    : sensor(sensor_), uart(uart_) {}

void LPS25HBTelemetry::Read()
{
    if (sensor.IsAwake())
    {
        if (const auto readTemp = sensor.ReadTemperature(); readTemp)
            sample.temperature_C = readTemp.value();

        if (const auto readPressure = sensor.ReadPressure(); readPressure)
            sample.pressure_hPa = readPressure.value();
    }
    else
    {
        sensor.WakeUp();
    }
}

void LPS25HBTelemetry::Print()
{
        char messageBuffer[48];
        snprintf(messageBuffer, sizeof(messageBuffer), "Temp: %.2f C, Pressure: %lu hPa\r\n", sample.temperature_C, sample.pressure_hPa);
        uart.Transmit(reinterpret_cast<const uint8_t*>(messageBuffer), strlen(messageBuffer));
}
