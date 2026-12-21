#pragma once

namespace ShmSys {
    enum class EventType {
        BTN_PRESS,
        BTN_RELEASE
    };

    class IEvent {
        public:
            virtual ~IEvent() = default;
            EventType mType;
    };

    template<typename T>
    const T* EventCast(const IEvent& event)
    {
        return static_cast<const T*>(&event);
    }
}