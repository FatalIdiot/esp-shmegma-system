#pragma once

#include "./iEvent.h"

namespace ShmSys {
    class IEventHandler {
        public:
            ~IEventHandler() = default;
            virtual void HandleEvent(const IEvent &event) = 0;
    };
}