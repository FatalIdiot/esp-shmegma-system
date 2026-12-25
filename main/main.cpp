#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "cSystem.h"

extern "C" void app_main(void)
{
    ShmSys::ShmegmaSystem system;
    
    while(system.IsRunning()) {
        system.mEvents.HandleEvents();
        system.mInputs.ProcessButtons();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
