#pragma once

#include "events/iEvent.h"
#include "inputs/inputDefines.h"

namespace ShmSys {
    class cEventButtonPress : public IEvent {
        public:
            cEventButtonPress() = delete;
            cEventButtonPress(ButtonName btnCode) :
                mBtnCode(btnCode) 
            {
                mType = EventType::BTN_PRESS;
            };

            ButtonName mBtnCode;
    };
}