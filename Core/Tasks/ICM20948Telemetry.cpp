#include "ICM20948Telemetry.hpp"

#include <cstring>
#include <stdio.h>

ICM20948Telemetry::ICM20948Telemetry(Device::ICM20948_Async_Spi& accelerometer_, Peripherals::IUart_IT& uart_)
    : accelerometer(accelerometer_), uart(uart_)
    {}

void ICM20948Telemetry::Read()
{
    if (accelerometer.IsReady())
    {
        if (const auto readValue = accelerometer.ReadAccelerometerGyro(); readValue)
            sample = readValue.value();
    }
    else
    {
        accelerometer.Init(Device::ICM20948::AccelerometerSensitivity::g4, Device::ICM20948::GyroscopeSensitivity::dps500);

    }
}

void ICM20948Telemetry::Print()
{
    if (sample)
    {
        const auto& value = sample.value();
        char messageBuffer[64];
        snprintf(messageBuffer, sizeof(messageBuffer), "Acc[%.2f, %.2f, %.2f] g\r\nGyro[%.2f, %.2f, %.2f] deg/s\r\n"
                , value.accelX, value.accelY, value.accelZ
                , value.gyroX, value.gyroY, value.gyroZ);

        uart.Transmit(reinterpret_cast<const uint8_t*>(messageBuffer), strlen(messageBuffer));
    }
    else if (initializationNotPrintedOrChanged)
    {
        initializationNotPrintedOrChanged = false;
        static constexpr char initMsg[] = "Initializing ICM-20948\r\n";
        uart.Transmit(reinterpret_cast<const uint8_t*>(initMsg), strlen(initMsg));
    }
}
