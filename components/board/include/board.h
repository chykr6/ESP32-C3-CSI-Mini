#pragma once

#include "driver/gpio.h"

// D1 and R10 are optional. SW1 drives EN directly.
#define BOARD_LED_GPIO GPIO_NUM_8
#define BOARD_LED_ON 0
#define BOARD_BOOT_GPIO GPIO_NUM_9
#define BOARD_BOOT_PRESSED 0
#define BOARD_USB_DM_GPIO GPIO_NUM_18
#define BOARD_USB_DP_GPIO GPIO_NUM_19
#define BOARD_UART0_RX_GPIO GPIO_NUM_20
#define BOARD_UART0_TX_GPIO GPIO_NUM_21
