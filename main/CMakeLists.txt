idf_component_register(
    SRC_DIRS "." "src/" "src/memory" "src/inputs" "src/events"
    INCLUDE_DIRS "." "includes/" "src/" "src/memory" "src/inputs" "src/events"
    PRIV_REQUIRES spi_flash esp_psram heap esp_driver_gpio
)
