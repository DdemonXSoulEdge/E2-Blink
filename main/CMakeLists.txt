idf_component_register(
    SRCS "hello_world_main.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES driver spi_flash esp_http_server
    REQUIRES esp_wifi esp_event nvs_flash bt
)
