#include <stdio.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/adc.h"
#include "driver/ledc.h"

// Bibliotecas IoT
#include "nvs_flash.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "esp_wifi.h"

// ==================== IOT ====================

#define ESP 4

#define WIFI_SSID "coqueiro"
#define WIFI_PASS "amigos12"

#if (ESP==1)
    #define DEVICE_ID "65774aa82623fd911ab650c1"
#elif (ESP==2)
    #define DEVICE_ID "6810f5b23c10b7b2e9e4e6d8"
#elif (ESP==3)
    #define DEVICE_ID "6811023f30642df2ffeaa490"
#else
    #define DEVICE_ID "6811025d30642df2ffeaa4da"
#endif

#define W_ACCESS_KEY "76ac5ed2-ed18-4e96-9e02-d2dd572db083"
#define W_PASSWORD   "f52797619b7205bc2ac8d796d80fd0cb23f988e882cd0b82d575b26939f78c1c"

// =============================================

#define SENSOR_ESQUERDO ADC1_CHANNEL_6
#define SENSOR_DIREITO  ADC1_CHANNEL_7
#define SERVO_PIN 18

int angulo = 90;

void moverServo(int angulo) {

    uint32_t duty = 1638 + (angulo * (8192 - 1638) / 180);

    ledc_set_duty(
        LEDC_LOW_SPEED_MODE,
        LEDC_CHANNEL_0,
        duty
    );

    ledc_update_duty(
        LEDC_LOW_SPEED_MODE,
        LEDC_CHANNEL_0
    );
}

void app_main() {

    printf("Rastreador Solar Iniciado!\n");

    // Informações IoT
    printf("=====================================\n");
    printf("Modulo IoT Inicializado\n");
    printf("DEVICE_ID: %s\n", DEVICE_ID);
    printf("ACCESS_KEY: %s\n", W_ACCESS_KEY);
    printf("=====================================\n");

    // Configuração dos LDRs
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(SENSOR_ESQUERDO, ADC_ATTEN_DB_11);
    adc1_config_channel_atten(SENSOR_DIREITO, ADC_ATTEN_DB_11);

    srand(xTaskGetTickCount());

    ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = LEDC_TIMER_0,
        .duty_resolution = LEDC_TIMER_16_BIT,
        .freq_hz = 50,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ledc_timer_config(&timer);

    ledc_channel_config_t canal = {
        .gpio_num = SERVO_PIN,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0
    };

    ledc_channel_config(&canal);

    while (true) {

        int valorEsquerdo = rand() % 4096;
        int valorDireito = rand() % 4096;

        printf("\n------------------------\n");
        printf("Sensor esquerdo: %d\n", valorEsquerdo);
        printf("Sensor direito: %d\n", valorDireito);

        if (valorEsquerdo > valorDireito + 100) {

            printf("Girando para esquerda\n");

            angulo -= 10;

            if (angulo < 0) {
                angulo = 0;
            }

        } else if (valorDireito > valorEsquerdo + 100) {

            printf("Girando para direita\n");

            angulo += 10;

            if (angulo > 180) {
                angulo = 180;
            }

        } else {

            printf("Parado\n");
        }

        moverServo(angulo);

        printf("Angulo do painel: %d graus\n", angulo);

        // Dados que seriam enviados para IoT
        printf("IoT -> LDR_E: %d | LDR_D: %d | Angulo: %d\n",
               valorEsquerdo,
               valorDireito,
               angulo);

        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}