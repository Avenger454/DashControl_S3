#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include "esp_intr_alloc.h"
#define ESP_OK 0
#define ESP_FAIL 1
#define TWAI_MODE_NO_ACK 1
#define TWAI_STATE_STOPPED 0
#define TWAI_STATE_RUNNING 1
#define TWAI_STATE_BUS_OFF 2
#define TWAI_STATE_RECOVERING 3
typedef int esp_err_t;
typedef struct {int tx_io,rx_io,mode,tx_queue_len,rx_queue_len,intr_flags;} twai_general_config_t;
typedef struct {int unused;} twai_timing_config_t;
typedef struct {uint32_t acceptance_code,acceptance_mask;bool single_filter;} twai_filter_config_t;
typedef struct {uint32_t identifier;unsigned extd,rtr,ss;uint8_t data_length_code,data[8];} twai_message_t;
typedef struct {int state;} twai_status_info_t;
#define TWAI_GENERAL_CONFIG_DEFAULT(a,b,c) ((twai_general_config_t){.tx_io=(a),.rx_io=(b),.mode=(c)})
#define TWAI_TIMING_CONFIG_500KBITS() {0}
static bool fake_fail_install,fake_fail_start,fake_started,fake_fail_send;
static int fake_state=TWAI_STATE_RUNNING;
static unsigned submissions,uninstalls;
static twai_message_t last_message;
static inline const char *esp_err_to_name(esp_err_t e){return e?"ERR":"OK";}
static inline esp_err_t twai_driver_install(const twai_general_config_t *g,const twai_timing_config_t*t,const twai_filter_config_t*f){
 assert(g->intr_flags==ESP_INTR_FLAG_LOWMED);
 (void)t;assert(g->tx_io==43&&g->rx_io==44&&g->mode==TWAI_MODE_NO_ACK&&g->tx_queue_len==0&&g->rx_queue_len==4);
 assert(f->single_filter&&f->acceptance_code==(0x510u<<21)&&f->acceptance_mask==~(0x7ffu<<21));
 return fake_fail_install?ESP_FAIL:ESP_OK;
}
static inline esp_err_t twai_start(void){if(fake_fail_start)return ESP_FAIL;fake_started=true;return ESP_OK;}
static inline esp_err_t twai_driver_uninstall(void){uninstalls++;fake_started=false;return ESP_OK;}
static inline esp_err_t twai_get_status_info(twai_status_info_t*s){s->state=fake_state;return fake_started?ESP_OK:ESP_FAIL;}
static inline esp_err_t twai_transmit(const twai_message_t*m,int ticks){assert(ticks==0&&m->ss);if(fake_fail_send)return ESP_FAIL;last_message=*m;submissions++;return ESP_OK;}
