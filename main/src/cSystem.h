#pragma once

#include "cMemory.h"
#include "cInputs.h"

namespace ShmSys {
    class ShmegmaSystem {
        public:
            ShmegmaSystem();
            ~ShmegmaSystem();

            bool IsRunning() const;

            cMemory mMemory;
            cInputs mInputs;
            
        private:
            bool mIsRunning = true;
    };
}