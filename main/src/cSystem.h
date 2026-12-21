#pragma once

#include "cEvents.h"
#include "events/iEvent.h"
#include "events/iEventHandler.h"
#include "cMemory.h"
#include "cInputs.h"

namespace ShmSys {
    class ShmegmaSystem : public IEventHandler {
        public:
            ShmegmaSystem();
            ~ShmegmaSystem();

            bool IsRunning() const;

            cMemory mMemory;
            cEvents mEvents;
            cInputs mInputs;
            
        private:
            bool mIsRunning = true;

            void HandleEvent(const IEvent &event);
    };
}