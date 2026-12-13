#pragma once

#include <utility>

#include "Peripherals/UART/Interfaces/IUart_IT.hpp"
#include "WheelsController/WheelsController.hpp"

struct WheelsControllerTask
{
    Peripherals::IUart_IT& uart;
    WheelsController controller;

    explicit WheelsControllerTask(Peripherals::IUart_IT& uart_, WheelsController controller_);
    void operator()();
};
