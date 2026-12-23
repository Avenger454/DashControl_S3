#pragma once
#include <stdbool.h>
/* On Waveshare 2.1 UART header; use native USB and avoid USB-UART mux. */
#define CONTROL_CAN_TX_GPIO 43
#define CONTROL_CAN_RX_GPIO 44
typedef enum {CONTROL_CAN_OFF, CONTROL_CAN_SUBMITTED, CONTROL_CAN_FAILED} control_can_result_t;
bool control_can_init(void);
bool control_can_ready(void);
control_can_result_t control_can_speedo_page(unsigned page);
