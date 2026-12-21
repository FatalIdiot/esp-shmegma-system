#include "./utils/log.h"
#include "cSystem.h"

namespace ShmSys {
    ShmegmaSystem::ShmegmaSystem() :
            mMemory(), mInputs()
    {
        ESP_LOGI("SYS", "Starting Shmegma System");
    };

    ShmegmaSystem::~ShmegmaSystem() {
        ESP_LOGI("SYS", "Shmegma System destructor");
    };

    bool ShmegmaSystem::IsRunning() const {
        return mIsRunning;
    }
}