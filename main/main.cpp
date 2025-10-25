#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "esp_bt.h"
#include "esp_bt_main.h"
#include "esp_gap_ble_api.h"
#include "esp_random.h"
#include "esp_sleep.h"
#include "esp_log.h"

static const char *TAG = "BLE_SENSOR_BEACON";

static esp_ble_adv_params_t adv_params = {
    .adv_int_min = 0x50, // 20 ms
    .adv_int_max = 0xA0, // 40 ms
    .adv_type = ADV_TYPE_NONCONN_IND,
    .own_addr_type = BLE_ADDR_TYPE_PUBLIC,
    .channel_map = ADV_CHNL_ALL,
    .adv_filter_policy = ADV_FILTER_ALLOW_SCAN_ANY_CON_ANY,
};

static void gap_event_handler(esp_gap_ble_cb_event_t event, esp_ble_gap_cb_param_t *param) {
    switch (event) {
        case ESP_GAP_BLE_ADV_DATA_SET_COMPLETE_EVT:
            ESP_LOGI(TAG, "Atualizado");
            esp_ble_gap_start_advertising(&adv_params);
            break;
        default:
            break;
    }
}

void update_beacon_data(uint16_t sensor_val) {
    uint8_t payload[4];
    payload[0] = sensor_val & 0xFF;
    payload[1] = (sensor_val >> 8) & 0xFF;
    payload[2] = 0x01;  // tag indentificadora
    payload[3] = 0x00;  // tag indentificadora

    esp_ble_adv_data_t adv_data = {
        .set_scan_rsp = false,
        .include_name = true,
        .include_txpower = true,
        .min_interval = 0x50,
        .max_interval = 0xA0,
        .appearance = 0x00,
        .manufacturer_len = sizeof(payload),
        .p_manufacturer_data = payload,
        .flag = (ESP_BLE_ADV_FLAG_GEN_DISC | ESP_BLE_ADV_FLAG_BREDR_NOT_SPT),
    };

    esp_ble_gap_config_adv_data(&adv_data);
}

void app_main(void) {
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
        ESP_ERROR_CHECK(nvs_flash_erase());
    ESP_ERROR_CHECK(nvs_flash_init());

    ESP_ERROR_CHECK(esp_bt_controller_mem_release(ESP_BT_MODE_CLASSIC_BT));

    esp_bt_controller_config_t bt_cfg = BT_CONTROLLER_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_bt_controller_init(&bt_cfg));
    ESP_ERROR_CHECK(esp_bt_controller_enable(ESP_BT_MODE_BLE));
    ESP_ERROR_CHECK(esp_bluedroid_init());
    ESP_ERROR_CHECK(esp_bluedroid_enable());
    ESP_ERROR_CHECK(esp_ble_gap_register_callback(gap_event_handler));

    while (1) {
        uint16_t teste_dado = esp_random() % 1000;

        update_beacon_data(teste_dado);

        esp_ble_gap_start_advertising(&adv_params);
        ESP_LOGI(TAG, "Broadcast: %u", teste_dado);

        vTaskDelay(pdMS_TO_TICKS(10000));
        esp_ble_gap_stop_advertising();
        ESP_LOGI(TAG, "Sleep");

        esp_sleep_enable_timer_wakeup(3600ULL * 1000000ULL);
        esp_deep_sleep_start();
    }
}
