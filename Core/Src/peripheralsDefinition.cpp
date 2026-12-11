#include "../Inc/peripheralsDefinition.h"

#include "stm32CubeMXGenerated.h"
Peripherals::RegisterLevel::STM32_L4::GpioAlternate<9> uart1Tx{ GPIOA, Peripherals::RegisterLevel::STM32_L4::Gpio::AlternateFunction::AF7 };
Peripherals::RegisterLevel::STM32_L4::GpioAlternate<10> uart1Rx{ GPIOA, Peripherals::RegisterLevel::STM32_L4::Gpio::AlternateFunction::AF7 };
Peripherals::RegisterLevel::STM32_L476::Uart<64> uart1{ USART1 };
Peripherals::RegisterLevel::STM32_L4::GpioAlternate<2> uart2Tx{ GPIOA, Peripherals::RegisterLevel::STM32_L4::Gpio::AlternateFunction::AF7 };
Peripherals::RegisterLevel::STM32_L4::GpioAlternate<3> uart2Rx{ GPIOA, Peripherals::RegisterLevel::STM32_L4::Gpio::AlternateFunction::AF7 };
Peripherals::RegisterLevel::STM32_L476::Uart<128> uart2{ USART2 };
Peripherals::RegisterLevel::STM32_L4::GpioOutput<0> tb6612fngStandby{ GPIOB };
Peripherals::RegisterLevel::STM32_L4::GpioOutput<0> tb6612fngAIn1{ GPIOC };
Peripherals::RegisterLevel::STM32_L4::GpioOutput<1> tb6612fngAIn2{ GPIOC };
Peripherals::RegisterLevel::STM32_L4::GpioOutput<2> tb6612fngBIn1{ GPIOC };
Peripherals::RegisterLevel::STM32_L4::GpioOutput<3> tb6612fngBIn2{ GPIOC };
Peripherals::HAL::I2C_IT i2c1IT{ hi2c1 };
Peripherals::RegisterLevel::STM32_L4::GpioOutput<4> spi1_cs{ GPIOC };
Peripherals::HAL::Spi_IT spi1IT{ hspi1 };
Peripherals::HAL::Pwm tim3_ch1_pa6_left{ htim3, TIM_CHANNEL_1 }; //PA6
Peripherals::HAL::Pwm tim3_ch2_pa7_right{ htim3, TIM_CHANNEL_2 }; //PA7

Device::LPS25HB_Async lps25hbAsync{ i2c1IT };
Device::ICM20948_Async_Spi icm20948Async{ spi1IT, spi1_cs };

void InitUart()
{
    static constexpr uint32_t uart1BaudRate = 9600;
    static constexpr uint32_t uart2BaudRate = 115200;
    static constexpr uint8_t uart1Priority = 1;
    static constexpr uint8_t uart2Priority = 2;

    uart1.Init(uart1Tx, uart1Rx, uart1BaudRate, IRQn_Type::USART1_IRQn, uart1Priority);
    uart2.Init(uart2Tx, uart2Rx, uart2BaudRate, IRQn_Type::USART2_IRQn, uart2Priority);
}

void InitSpi()
{
    spi1_cs.Init();
    spi1_cs.Set();
}

void InitPwm()
{
    tim3_ch1_pa6_left.Start();
    tim3_ch2_pa7_right.Start();
}

void InitTB6612FNGMotorDriver()
{
    tb6612fngStandby.Init();
    tb6612fngAIn1.Init();
    tb6612fngAIn2.Init();
    tb6612fngBIn1.Init();
    tb6612fngBIn2.Init();

    tb6612fngStandby.Set();
    tb6612fngAIn1.Clear();
    tb6612fngAIn2.Set();
    tb6612fngBIn1.Clear();
    tb6612fngBIn2.Set();
}

void InitPeripherals()
{
    InitUart();
    InitSpi();
    InitPwm();
    InitTB6612FNGMotorDriver();
}