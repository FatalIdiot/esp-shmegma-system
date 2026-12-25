#pragma once

#include <vector>

#include "events/iEvent.h"
#include "events/iEventHandler.h"

namespace ShmSys {
    class cEvents {
        public:
            cEvents();
            ~cEvents();

            void DispatchEvent(const IEvent& event);
            void HandleEvents();
            void RegisterHandler(IEventHandler *handler);
            void ClearHandlers();

        private:
            std::vector<IEventHandler*> mEventHandlers;

            std::vector<IEvent> mEventQueue;
    };
}