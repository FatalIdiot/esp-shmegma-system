#include <esp_heap_caps.h>
#include <esp_flash.h>
#include <esp_psram.h>
#include "esp_system.h"

#if CONFIG_SPIRAM
    #include "esp_psram.h"
#endif

#include "../utils/log.h"
#include "cMemory.h"

namespace ShmSys {
    cMemory::cMemory() {
        ESP_LOGI("MEM", "Memory Manager constructor\n");
        LogMem();
    }
    cMemory::~cMemory() {
        ESP_LOGI("MEM", "Memory Manager destructor\n");
    }

    void cMemory::LogMem() const {
        // 1. Flash Memory (Non-volatile)
        uint32_t flash_size = 0;
        if (esp_flash_get_size(NULL, &flash_size) == ESP_OK) {
            ESP_LOGI("MEM", "Flash Size:          %lu MB (%lu bytes)", flash_size / (1024 * 1024), flash_size);
        }

        // 2. PSRAM (External SPI RAM)
        #if CONFIG_SPIRAM
            if (esp_psram_is_initialized()) {
                size_t psram_total = esp_psram_get_size();
                size_t psram_free  = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
                ESP_LOGI("MEM", "PSRAM Total / Free:  %zu MB / %zu bytes", psram_total / (1024 * 1024), psram_free);
            } else {
                ESP_LOGI("MEM", "PSRAM:               Enabled in config, but not detected/initialized");
            }
        #else
            ESP_LOGI("MEM", "PSRAM:               Disabled in menuconfig");
        #endif

        // 3. Internal SRAM Breakdown (Total vs. Free)
        ESP_LOGI("MEM", "Internal RAM (All):  %zu / %zu bytes (Free / Total)",
            heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
            heap_caps_get_total_size(MALLOC_CAP_INTERNAL));

        ESP_LOGI("MEM", "Internal 8-bit DRAM: %zu / %zu bytes (Free / Total)",
            heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
            heap_caps_get_total_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT));

        ESP_LOGI("MEM", "Internal 32-bit IRAM:%zu / %zu bytes (Free / Total)",
            heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_32BIT),
            heap_caps_get_total_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_32BIT));

        ESP_LOGI("MEM", "DMA Capable RAM:     %zu / %zu bytes (Free / Total)",
            heap_caps_get_free_size(MALLOC_CAP_DMA),
            heap_caps_get_total_size(MALLOC_CAP_DMA));

        // 4. Fragmentation & Low-Water Marks
        ESP_LOGI("MEM", "Largest Free DRAM:   %zu bytes",
            heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT));

        ESP_LOGI("MEM", "Min Free Heap Ever:  %lu bytes (Internal + PSRAM)\n",
            esp_get_minimum_free_heap_size());
    }
}