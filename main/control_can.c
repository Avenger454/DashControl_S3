#include "control_can.h"
#include "dash_page_can.h"
#include "sdkconfig.h"
#include "driver/twai.h"
#include "esp_log.h"

/* UART0 is routed to these GPIOs on the board. Do not let the app
 * console send serial output on the same hardware used for CAN TX. */
#if !defined(CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG) || defined(CONFIG_ESP_CONSOLE_UART)
#error "CAN BENCH requires primary USB Serial/JTAG console (not UART). See docs/DASH_PAGE_CAN.md"
#endif
static const char *TAG="control_can";
static bool ready;
static uint8_t seq;
bool control_can_init(void)
{
    twai_general_config_t g=TWAI_GENERAL_CONFIG_DEFAULT(CONTROL_CAN_TX_GPIO,CONTROL_CAN_RX_GPIO,TWAI_MODE_NO_ACK);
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
    ESP_LOGI(TAG,"BENCH 500 kbps GPIO43 TX / GPIO44 RX: %s",esp_err_to_name(e));
    return ready;
}
bool control_can_ready(void)
{
    twai_status_info_t s;
    return ready && twai_get_status_info(&s)==ESP_OK && s.state==TWAI_STATE_RUNNING;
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
