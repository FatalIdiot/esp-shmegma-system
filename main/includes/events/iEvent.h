#pragma once

#include <cstdint>

typedef uint8_t EVENT_ENUM_TYPE;
typedef uint8_t HANDLE_EVENT_MASK_TYPE;

namespace ShmSys {
    enum class EventType : EVENT_ENUM_TYPE {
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