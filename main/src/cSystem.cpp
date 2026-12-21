#include "utils/log.h"
#include "cSystem.h"

#include "events/iEvent.h"
#include "events/eventTypes/cEventButtonPress.h"
#include "events/eventTypes/cEventButtonRelease.h"

namespace ShmSys {
    ShmegmaSystem::ShmegmaSystem() :
            mMemory(), mEvents(), mInputs(&mEvents)
    {
        ESP_LOGI("SYS", "Starting Shmegma System");
        mEvents.RegisterHandler(this);
    };

    ShmegmaSystem::~ShmegmaSystem() {
        ESP_LOGI("SYS", "Shmegma System destructor");
    };

    bool ShmegmaSystem::IsRunning() const {
        return mIsRunning;
    }

    void ShmegmaSystem::HandleEvent(const IEvent &event) {
        ESP_LOGI("SYS", "Handling event in System of type:");
        switch(event.mType) {
            case EventType::BTN_PRESS:
                ESP_LOGI("SYS", "Button Press, %d", EventCast<cEventButtonPress>(event)->mBtnCode);
                break;
            case EventType::BTN_RELEASE:
                ESP_LOGI("SYS", "Button Release, %d", EventCast<cEventButtonRelease>(event)->mBtnCode);
                break;
            default:
                ESP_LOGI("SYS", "Other");
        }
    }
}