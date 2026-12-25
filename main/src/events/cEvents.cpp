#include "cEvents.h"

#include "configs.h"
#include "utils/log.h"

namespace ShmSys {
    cEvents::cEvents() {
        ESP_LOGI("EVT", "Event Manager constructor");
        mEventQueue.reserve(10);
    }

    cEvents::~cEvents() {
        ESP_LOGI("EVT", "Event Manager destructor");
    }

    void cEvents::DispatchEvent(const IEvent& event) {
        // TODO: add dispatch time
        mEventQueue.push_back(event);
    }

    void cEvents::HandleEvents() {
        if(mEventQueue.size() == 0)
            return;
        
        const unsigned int lastIndex = mEventQueue.size() > MAX_EVENTS_PER_FRAME 
            ? MAX_EVENTS_PER_FRAME - 1 : mEventQueue.size() - 1;
        for(int i = 0; i < lastIndex + 1; i++) {
            for(auto &handler : mEventHandlers) {
                if(handler->CanHandle(mEventQueue[i].mType))
                    handler->HandleEvent(mEventQueue[i]);
            }
        }
        mEventQueue.erase(mEventQueue.begin(), mEventQueue.begin() + (lastIndex + 1));
    }

    void cEvents::RegisterHandler(IEventHandler *handler) {
        ESP_LOGI("EVT", "Registering event handler");
        mEventHandlers.push_back(handler);
    }

    void cEvents::ClearHandlers() {
        ESP_LOGI("EVT", "Clearing event handlers");
        mEventHandlers.clear();
    }
}