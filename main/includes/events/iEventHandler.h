#pragma once

#include "./iEvent.h"

namespace ShmSys {
    class IEventHandler {
        public:
            ~IEventHandler() = default;
            virtual void HandleEvent(const IEvent &event) = 0;
            void SetHandledTypes(std::initializer_list<EventType> handleTypes) {
                for (EventType t : handleTypes) {
                    mHandleEventsMask |= (1U << static_cast<uint8_t>(t));
                }
            }

            bool CanHandle(EventType eventType) const {
                return mHandleEventsMask == 0 || (mHandleEventsMask & (1U << static_cast<EVENT_ENUM_TYPE>(eventType))) != 0;
            }

        private:
            HANDLE_EVENT_MASK_TYPE mHandleEventsMask = 0;
    };
}