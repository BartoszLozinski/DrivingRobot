#include <stdio.h>
#include <cstring>

#include "stm32CubeMXGenerated.h"
#include "Peripherals/Timer/RegisterLevel/SoftwareTimer.hpp"
#include "../Inc/peripheralsDefinition.h"
#include "Scheduler/Task.hpp"
#include "Scheduler/Scheduler.hpp"
#include "WheelsController/WheelsController.hpp"

int main()
{
    InitSTM32CubeMXGenerated();

    WheelsController wheelsController{ tim3_ch1_pa6_left, tim3_ch2_pa7_right };

    Device::LPS25HBMeasuremntSample lps25hbSample{};
    Task<RegisterLevel::STM32_L4::SoftwareTimer> readLPS25HBSensorTask{ 500, [&]()
    {
        if (lps25hbAsync.IsAwake())
        {
            if (const auto readTemp = lps25hbAsync.ReadTemperature(); readTemp)
                lps25hbSample.temperature_C = readTemp.value();

            if (const auto readPressure = lps25hbAsync.ReadPressure(); readPressure)
                lps25hbSample.pressure_hPa = readPressure.value();
        }
        else
        {
            lps25hbAsync.WakeUp();
        }
    }};

    Task<RegisterLevel::STM32_L4::SoftwareTimer> printTemperaturePressureTask{ 2000, [&]()
    {
        char messageBuffer[48];
        snprintf(messageBuffer, sizeof(messageBuffer), "Temp: %.2f C, Pressure: %lu hPa\r\n", lps25hbSample.temperature_C, lps25hbSample.pressure_hPa);
        uart2.Transmit(reinterpret_cast<const uint8_t*>(messageBuffer), strlen(messageBuffer));
    }};

    Task<RegisterLevel::STM32_L4::SoftwareTimer> wheelsControllerTask{ 10, [&]()
    {
        if (const auto readValue = uart1.Read())
        {
            wheelsController.ParseThrottleControlOption(readValue.value());
            wheelsController.ParseSteeringControlOption(readValue.value());
        }

        wheelsController.Control();
    }};

    std::optional<AccelerometerGyroSample> accelerometerGyro = std::nullopt;

    bool initializationNotPrintedOrChanged = true;
    Task<RegisterLevel::STM32_L4::SoftwareTimer> readICM20948Accelerometer{ 50, [&]()
    {
        if (icm20948Async.IsReady())
        {
            if (const auto readValue = icm20948Async.ReadAccelerometerGyro(); readValue)
                accelerometerGyro = readValue.value();
        }
        else
        {
            icm20948Async.Init(Device::ICM20948::AccelerometerSensitivity::g4, Device::ICM20948::GyroscopeSensitivity::dps500);
            if (initializationNotPrintedOrChanged)
            {
                initializationNotPrintedOrChanged = false;
                static constexpr char initMsg[] = "Initializing ICM-20948\r\n";
                uart2.Transmit(reinterpret_cast<const uint8_t*>(initMsg), strlen(initMsg));
            }
        }
    }};

    Task<RegisterLevel::STM32_L4::SoftwareTimer> printAccelerometer{ 500, [&]()
    {
        if (accelerometerGyro)
        {
            const auto& value = accelerometerGyro.value();
            char messageBuffer[64];
            snprintf(messageBuffer, sizeof(messageBuffer), "Acc[%.2f, %.2f, %.2f] g\r\nGyro[%.2f, %.2f, %.2f] deg/s\r\n"
                    , value.accelX, value.accelY, value.accelZ
                    , value.gyroX, value.gyroY, value.gyroZ);

            uart2.Transmit(reinterpret_cast<const uint8_t*>(messageBuffer), strlen(messageBuffer));
        }
    }};
    
    Scheduler<Task<RegisterLevel::STM32_L4::SoftwareTimer>, 5> scheduler{ { readLPS25HBSensorTask
                                                      , printTemperaturePressureTask
                                                      , wheelsControllerTask
                                                      , readICM20948Accelerometer
                                                      , printAccelerometer } };

    InitPeripherals();

    while (true)
    {
        // UART 1 - Bluetooth HC-06
        // connection at linux
        // sudo rfcomm connect 0 <Address>
        // on second terminal window: screen /dev/rfcomm0 9600

        uart1.ProcessTx();
        uart2.ProcessTx();
        
        scheduler.Run();
    }
}

void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1)
    {
    }
    /* USER CODE END Error_Handler_Debug */
}

extern "C" void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C1)
    {
        lps25hbAsync.OnRxComplete();
    }
}

extern "C" void HAL_I2C_MemTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C1)
    {
        lps25hbAsync.OnTxComplete();
    }
}

extern "C" void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C1)
    {
        lps25hbAsync.OnTxComplete();
    }
}

extern "C" void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C1)
    {
        static constexpr uint8_t i2c1ErrorMsg[] = "I2C1 Error\r\n";
        uart2.Transmit(i2c1ErrorMsg, sizeof(i2c1ErrorMsg));
    }
}


extern "C" void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1)
    {
        icm20948Async.OnTxComplete();
    }
}


extern "C" void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1)
    {
        icm20948Async.OnRxComplete();
    }
}

extern "C" void USART1_IRQHandler(void)
{
    uart1.IRQHandler();
}

extern "C" void USART2_IRQHandler(void)
{
    uart2.IRQHandler();
}
