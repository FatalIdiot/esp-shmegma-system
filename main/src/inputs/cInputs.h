#pragma once

#include <array>
#include "driver/gpio.h"

#include "inputs/inputDefines.h"
#include "events/cEvents.h"

namespace ShmSys {
    class cInputs {
        struct Button {
            ButtonName name;
            gpio_num_t pin;
            ButtonState curState = ButtonState::RELEASED;
            ButtonState prevState = ButtonState::RELEASED;
        };

        public:
            cInputs(cEvents* eventsMrg);
            ~cInputs();

            void ProcessButtons();
        private:
            cEvents* pEventsMgr;

            std::array<Button, 2> mButtons = {{
                { ButtonName::UP, GPIO_NUM_4 },
                { ButtonName::DOWN, GPIO_NUM_5 }
            }};

            bool ConfInputs();
    };
}