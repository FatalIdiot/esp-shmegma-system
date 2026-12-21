#pragma once

#include <array>
#include "driver/gpio.h"

#include "inputDefines.h"

namespace ShmSys {
    class cInputs {
        struct Button {
            ButtonName name;
            gpio_num_t pin;
            ButtonState curState = ButtonState::RELEASED;
            ButtonState prevState = ButtonState::RELEASED;
        };

        public:
            cInputs();
            ~cInputs();

            void ProcessButtons();
        private:
            std::array<Button, 2> mButtons = {{
                { ButtonName::UP, GPIO_NUM_4 },
                { ButtonName::DOWN, GPIO_NUM_5 }
            }};

            bool ConfInputs();
    };
}