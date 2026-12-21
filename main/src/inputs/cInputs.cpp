#include <utility>

#include "utils/log.h"
#include "cInputs.h"
#include "events/eventTypes/cEventButtonPress.h"
#include "events/eventTypes/cEventButtonRelease.h"

namespace ShmSys {
    cInputs::cInputs(cEvents* eventsMrg) {
        ESP_LOGI("INP", "Input Manager constructor");
        ConfInputs();
        pEventsMgr = eventsMrg;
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
                if(btn.curState == ButtonState::PRESSED)
                    pEventsMgr->DispatchEvent(cEventButtonPress{btn.name});
                else
                    pEventsMgr->DispatchEvent(cEventButtonRelease{btn.name});
            }
            btn.prevState = btn.curState;
        }
    }
}