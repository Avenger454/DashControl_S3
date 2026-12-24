#include "control_can.h"
#include "dash_page_can.h"
#include "sdkconfig.h"
#include "driver/twai.h"
#include "esp_intr_alloc.h"
#include "esp_log.h"

/* UART0 is routed to these GPIOs on the board. Do not let the app
 * console send serial output on the same hardware used for CAN TX. */
#if !defined(CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG) || defined(CONFIG_ESP_CONSOLE_UART)
#error "CAN BENCH requires primary USB Serial/JTAG console (not UART). See docs/DASH_PAGE_CAN.md"
#endif
static const char *TAG="control_can";
static bool ready;
static uint8_t seq;
static const char *state_name(int state)
{
    switch(state) {
    case TWAI_STATE_RUNNING: return "running";
    case TWAI_STATE_STOPPED: return "stopped";
    case TWAI_STATE_BUS_OFF: return "bus-off";
    case TWAI_STATE_RECOVERING: return "recovering";
    default: return "unknown";
    }
}

#ifdef ESP_PLATFORM
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/* Alerts coalesce. TX success is local only in NO_ACK mode. */
static void monitor_can(void *arg)
{
    (void)arg;
    for (;;) {
        uint32_t alerts = 0;
        esp_err_t e = twai_read_alerts(&alerts, pdMS_TO_TICKS(5000));
        if (e != ESP_OK && e != ESP_ERR_TIMEOUT) {
            ESP_LOGW(TAG, "alert read: %s", esp_err_to_name(e));
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
        twai_status_info_t s;
        e = twai_get_status_info(&s);
        if (e == ESP_OK) {
            ESP_LOGI(TAG, "state=%s TEC=%lu REC=%lu bus_errors=%lu tx_failed=%lu pending=%lu local_success_alert=%d alerts=0x%lx",
                state_name(s.state), (unsigned long)s.tx_error_counter,
                (unsigned long)s.rx_error_counter, (unsigned long)s.bus_error_count,
                (unsigned long)s.tx_failed_count, (unsigned long)s.msgs_to_tx,
                !!(alerts & TWAI_ALERT_TX_SUCCESS), (unsigned long)alerts);
        } else {
            ESP_LOGW(TAG, "status read: %s", esp_err_to_name(e));
        }
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}
#endif

bool control_can_init(void)
{
    twai_general_config_t g=TWAI_GENERAL_CONFIG_DEFAULT(CONTROL_CAN_TX_GPIO,CONTROL_CAN_RX_GPIO,TWAI_MODE_NO_ACK);
    /* LCD and USB can exhaust level 1. Allow any C-callable interrupt. */
    g.intr_flags = ESP_INTR_FLAG_LOWMED;
#ifdef ESP_PLATFORM
    g.alerts_enabled = TWAI_ALERT_TX_SUCCESS | TWAI_ALERT_TX_FAILED |
        TWAI_ALERT_BUS_ERROR | TWAI_ALERT_ERR_PASS | TWAI_ALERT_BUS_OFF |
        TWAI_ALERT_ARB_LOST | TWAI_ALERT_ABOVE_ERR_WARN;
#endif
    g.tx_queue_len=0; g.rx_queue_len=4;
    twai_timing_config_t t=TWAI_TIMING_CONFIG_500KBITS();
    /* No response protocol yet. Filter out the normal telemetry stream. */
    twai_filter_config_t f={
        .acceptance_code=DASH_PAGE_CMD_ID << 21,
        .acceptance_mask=~(0x7ffu << 21), .single_filter=true
    };
    esp_err_t e=twai_driver_install(&g,&t,&f);
    if(e==ESP_OK) {
        e=twai_start();
        if(e!=ESP_OK) twai_driver_uninstall();
    }
    ready=e==ESP_OK;
#ifdef ESP_PLATFORM
    if (ready && xTaskCreate(monitor_can, "can_diag", 4096, NULL, 2, NULL) != pdPASS)
        ESP_LOGW(TAG, "CAN monitor task unavailable");
#endif
    ESP_LOGI(TAG,"BENCH 500 kbps GPIO43 TX / GPIO44 RX: %s",esp_err_to_name(e));
    return ready;
}
bool control_can_ready(void)
{
    twai_status_info_t s;
    if (!ready) return false;
    esp_err_t e = twai_get_status_info(&s);
    if (e != ESP_OK) {
        ESP_LOGW(TAG, "readiness status failed: %s", esp_err_to_name(e));
        return false;
    }
    if (s.state != TWAI_STATE_RUNNING)
        ESP_LOGW(TAG, "CAN offline: %s", state_name(s.state));
    return s.state == TWAI_STATE_RUNNING;
}
control_can_result_t control_can_speedo_page(unsigned page)
{
    twai_message_t m={.identifier=DASH_PAGE_CMD_ID,.data_length_code=8,.ss=1};
    if(!dash_page_encode(page,seq,m.data) || !control_can_ready())
        return CONTROL_CAN_FAILED;
    /* UI callback only: no blocking, retries, queued commands or startup TX.
     * NO_ACK submission is NOT receiver confirmation. */
    esp_err_t e=twai_transmit(&m,0);
    if(e!=ESP_OK) {
        ESP_LOGW(TAG,"BENCH request rejected: %s",esp_err_to_name(e));
        return CONTROL_CAN_FAILED;
    }
    ESP_LOGI(TAG,"BENCH request submitted page=%u seq=%u (unconfirmed)",page,(unsigned)seq);
    ++seq;
    return CONTROL_CAN_SUBMITTED;
}
