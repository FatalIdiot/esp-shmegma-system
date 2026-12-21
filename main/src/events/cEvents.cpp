#include "cEvents.h"

#include "utils/log.h"

namespace ShmSys {
    cEvents::cEvents() {
        ESP_LOGI("EVT", "Event Manager constructor");
    }

    cEvents::~cEvents() {
        ESP_LOGI("EVT", "Event Manager destructor");
    }

    void cEvents::DispatchEvent(const IEvent& event) {
        for(auto &handler : mEventHandlers) {
            handler->HandleEvent(event);
        }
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