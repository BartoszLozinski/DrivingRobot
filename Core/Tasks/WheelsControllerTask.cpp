#include "WheelsControllerTask.hpp"

WheelsControllerTask::WheelsControllerTask(Peripherals::IUart_IT& uart_, WheelsController controller_)
    : uart(uart_), controller(std::move(controller_))
{}

void WheelsControllerTask::operator()()
{
    if (const auto readValue = uart.Read())
    {
        controller.ParseThrottleControlOption(readValue.value());
        controller.ParseSteeringControlOption(readValue.value());
    }

    controller.Control();
}