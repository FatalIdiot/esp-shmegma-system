#include <utility>

#include "../utils/log.h"
#include "cInputs.h"

namespace ShmSys {
    cInputs::cInputs() {
        ESP_LOGI("INP", "Input Manager constructor");
        ConfInputs();
    }
    cInputs::~cInputs() {
        ESP_LOGI("INP", "Input Manager destructor");
    }

    bool cInputs::ConfInputs() {
        for(Button btn : mButtons) {
            gpio_config_t io_conf = {
                .pin_bit_mask = (1ULL << btn.pin),
                .mode = GPIO_MODE_INPUT,
                .pull_up_en = GPIO_PULLUP_ENABLE,
                .pull_down_en = GPIO_PULLDOWN_DISABLE,
                .intr_type = GPIO_INTR_DISABLE,
            };
            gpio_config(&io_conf);
            gpio_set_level(btn.pin, 1);
        }
        return true;
    }

    void cInputs::ProcessButtons() {
        for(Button& btn : mButtons) {
            btn.curState = static_cast<ButtonState>(gpio_get_level(btn.pin));
            if(btn.curState != btn.prevState) {
                ESP_LOGI("INP", "Prev state: %d, Cur state: %d", btn.prevState, btn.curState);
                ESP_LOGI("INP", "Button %d changed to %s", btn.pin, 
                    btn.curState == ButtonState::PRESSED ? "pressed" : "released");
            }
            btn.prevState = btn.curState;
        }
    }
}