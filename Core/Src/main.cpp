#include "stm32CubeMXGenerated.h"
#include "Peripherals/Timer/RegisterLevel/SoftwareTimer.hpp"
#include "../Inc/peripheralsDefinition.h"
#include "Scheduler/Task.hpp"
#include "Scheduler/Scheduler.hpp"
#include "WheelsController/WheelsController.hpp"
#include "../Tasks/WheelsControllerTask.hpp"
#include "../Tasks/ICM20948Telemetry.hpp"
#include "../Tasks/LPS25HBTelemetry.hpp"

int main()
{
    InitSTM32CubeMXGenerated();

    using RobotTask = Task<RegisterLevel::STM32_L4::SoftwareTimer>;

    LPS25HBTelemetry lps25hbTelemetry{ lps25hbAsync, uart2 };
    ICM20948Telemetry icm20948Telemetry{ icm20948Async, uart2 };

    Scheduler<RobotTask, 5> scheduler{ { RobotTask{ 500, [&](){ lps25hbTelemetry.Read(); } }
                                       , RobotTask{ 2000, [&](){ lps25hbTelemetry.Print(); } }
                                       , RobotTask{ 10, WheelsControllerTask{ uart1, WheelsController{ tim3_ch1_pa6_left, tim3_ch2_pa7_right }} }
                                       , RobotTask{ 50, [&](){ icm20948Telemetry.Read(); } }
                                       , RobotTask{ 500, [&](){ icm20948Telemetry.Print(); }} 
                                       } };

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
