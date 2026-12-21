#pragma once

#include "events/iEvent.h"
#include "inputs/inputDefines.h"

namespace ShmSys {
    class cEventButtonRelease : public IEvent {
        public:
            cEventButtonRelease() = delete;
            cEventButtonRelease(ButtonName btnCode) :
                mBtnCode(btnCode) 
            {
                mType = EventType::BTN_RELEASE;
            };

            ButtonName mBtnCode;
    };
}