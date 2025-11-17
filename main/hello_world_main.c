#include <stdio.h>
#include <inttypes.h>

#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "driver/gpio.h"
#include "driver/uart.h"

#define BLINK_GPIO 2
#define UART_NUM UART_NUM_0

void mostrar_info_chip(void)
{
    esp_chip_info_t chip_info;
    uint32_t flash_size;

    esp_chip_info(&chip_info);

    printf("Este es un chip %s con %d núcleo(s)\n",
           CONFIG_IDF_TARGET,
           chip_info.cores);

    if (esp_flash_get_size(NULL, &flash_size) == ESP_OK) {
        printf("Tamaño de flash: %" PRIu32 " MB\n", flash_size / (1024 * 1024));
    }
}

void app_main(void)
{
    mostrar_info_chip();

    gpio_reset_pin(BLINK_GPIO);
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);

    // Configurar UART
    uart_driver_install(UART_NUM, 256, 0, 0, NULL, 0);

    printf("Control del LED por teclado\n");
    printf("Presiona ESPACIO para encender el LED, cualquier otra tecla para apagarlo.\n\n");

    while (1) {
        uint8_t c;
        int len = uart_read_bytes(UART_NUM, &c, 1, pdMS_TO_TICKS(10));

        if (len > 0) {
            if (c == ' ') {
                gpio_set_level(BLINK_GPIO, 1);
                printf("LED ENCENDIDO\n");
            } else {
                gpio_set_level(BLINK_GPIO, 0);
                printf("LED APAGADO\n");
            }
        }

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
