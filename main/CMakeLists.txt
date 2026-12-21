idf_component_register(
    SRC_DIRS "." "src/" "src/memory" "src/inputs"
    INCLUDE_DIRS "." "src/" "src/memory" "src/inputs"
    PRIV_REQUIRES spi_flash esp_psram heap esp_driver_gpio
)
