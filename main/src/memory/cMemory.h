#pragma once

namespace ShmSys {
    class cMemory {
        public:
            cMemory();
            ~cMemory();

        private:
            void LogMem() const;
    };
}