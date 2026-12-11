#pragma once

#include "Peripherals/UART/RegisterLevel/Uart.hpp"
#include "Peripherals/GPIO/RegisterLevel/GpioAlternate.hpp"
#include "Peripherals/GPIO/RegisterLevel/GpioOutput.hpp"
#include "Peripherals/I2C/HAL/I2C_IT.hpp"
#include "Peripherals/SPI/HAL/Spi_IT.hpp"
#include "Peripherals/Timer/HAL/Pwm.hpp"
#include "Devices/LPS25HB/LPS25HB_Async.hpp"
#include "Devices/ICM20948/ICM20948_Async_Spi.hpp"

extern Peripherals::RegisterLevel::STM32_L4::GpioAlternate<9> uart1Tx;
extern Peripherals::RegisterLevel::STM32_L4::GpioAlternate<10> uart1Rx;
extern Peripherals::RegisterLevel::STM32_L476::Uart<64> uart1;
extern Peripherals::RegisterLevel::STM32_L4::GpioAlternate<2> uart2Tx;
extern Peripherals::RegisterLevel::STM32_L4::GpioAlternate<3> uart2Rx;
extern Peripherals::RegisterLevel::STM32_L476::Uart<128> uart2;
extern Peripherals::RegisterLevel::STM32_L4::GpioOutput<0> tb6612fngStandby;
extern Peripherals::RegisterLevel::STM32_L4::GpioOutput<0> tb6612fngAIn1;
extern Peripherals::RegisterLevel::STM32_L4::GpioOutput<1> tb6612fngAIn2;
extern Peripherals::RegisterLevel::STM32_L4::GpioOutput<2> tb6612fngBIn1;
extern Peripherals::RegisterLevel::STM32_L4::GpioOutput<3> tb6612fngBIn2;
extern Peripherals::HAL::I2C_IT i2c1IT;
extern Peripherals::RegisterLevel::STM32_L4::GpioOutput<4> spi1_cs;
extern Peripherals::HAL::Spi_IT spi1IT;
extern Peripherals::HAL::Pwm tim3_ch1_pa6_left;
extern Peripherals::HAL::Pwm tim3_ch2_pa7_right;

extern Device::LPS25HB_Async lps25hbAsync;
extern Device::ICM20948_Async_Spi icm20948Async;

void InitPeripherals();
//void InitTB6612FNGMotorDriver();
