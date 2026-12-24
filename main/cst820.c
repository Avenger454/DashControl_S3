#include "GT911.h"  /* Existing board definitions and LVGL touch interface */
#include "cst820_point.h"

#define CST_ADDR 0x15
static const char *TAG = "cst820";
static bool identified;

/* Only the LVGL task polls and consumes points, in that order. */
static esp_err_t poll_point(esp_lcd_touch_handle_t dev)
{
    static unsigned failures;
    static bool held;
    uint8_t reg = 2, raw[5];
    dev->data.points = 0;
    if (!identified) return ESP_ERR_INVALID_STATE;
    esp_err_t err = i2c_master_write_read_device(I2C_MASTER_NUM, CST_ADDR,
        &reg, 1, raw, sizeof(raw), pdMS_TO_TICKS(20));
    if (err != ESP_OK) {
        if (failures++ % 200 == 0) ESP_LOGW(TAG, "poll failed %s", esp_err_to_name(err));
        held = false;
        return err;
    }
    if (failures) ESP_LOGI(TAG, "poll recovered after %u failures", failures);
    failures = 0;
    uint16_t x, y;
    bool down = cst820_point(raw, &x, &y);
    if (down) {
        dev->data.coords[0].x = x;
        dev->data.coords[0].y = y;
        dev->data.points = 1;
        if (!held) ESP_LOGI(TAG, "down %u,%u", (unsigned)x, (unsigned)y);
    }
    held = down;
    return ESP_OK;
}

static bool get_point(esp_lcd_touch_handle_t dev, uint16_t *x, uint16_t *y,
                      uint16_t *strength, uint8_t *count, uint8_t capacity)
{
    *count = 0;
    if (!capacity || !dev->data.points) return false;
    *x = dev->data.coords[0].x;
    *y = dev->data.coords[0].y;
    if (strength) *strength = 1;
    *count = 1;
    dev->data.points = 0;
    return true;
}

static esp_lcd_touch_t panel = { .read_data = poll_point, .get_xy = get_point };
esp_lcd_touch_handle_t tp = &panel;

void Touch_Init(void)
{
    Set_EXIO(TCA9554_EXIO2, false);
    vTaskDelay(pdMS_TO_TICKS(150));
    Set_EXIO(TCA9554_EXIO2, true);
    vTaskDelay(pdMS_TO_TICKS(100));
    uint8_t reg = 0xa7, id = 0;
    esp_err_t err = i2c_master_write_read_device(I2C_MASTER_NUM, CST_ADDR,
        &reg, 1, &id, 1, pdMS_TO_TICKS(100));
    identified = err == ESP_OK && id == 0xb7;
    if (identified) {
        /* LVGL polls continuously. Keep the controller awake until reset. */
        const uint8_t awake[] = {0xfe, 0x01};
        err = i2c_master_write_to_device(I2C_MASTER_NUM, CST_ADDR,
            awake, sizeof(awake), pdMS_TO_TICKS(100));
        if (err != ESP_OK) ESP_LOGW(TAG, "disable auto sleep failed %s", esp_err_to_name(err));
    }
    ESP_LOGI(TAG, "ID %02x %s, polling %s", (unsigned)id, esp_err_to_name(err),
             identified ? "enabled" : "disabled");
}
