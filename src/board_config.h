#ifndef NXIC_BOARD_CONFIG_H_
#define NXIC_BOARD_CONFIG_H_

// SDK's selected board header is included before this file on the device.
#if defined(SWITCHSCIENCE_PICOSSCI_USB_HOST)
#if defined(PICO_RP2350) && PICO_RP2350
#error "Picossci USB Host requires the RP2040 platform"
#endif
#define NXIC_BOARD_NAME       "Picossci USB Host"
#define PIN_USB_HOST_DP       0
#define PIN_USB_HOST_DM       1
#define NXIC_LED_WS2812       0
#define PIN_STATUS_LED        25
#define STATUS_LED_ACTIVE_LOW 1
#else
#if defined(PICO_RP2040) && PICO_RP2040
#error "For Picossci USB Host, select -DPICO_BOARD=picossci_usb_host"
#endif
// Preserve the existing Waveshare build (-DPICO_BOARD=pico2).
#define NXIC_BOARD_NAME       "Waveshare RP2350-USB-A"
#define PIN_USB_HOST_DP       12
#define PIN_USB_HOST_DM       13
#define NXIC_LED_WS2812       1
#define PIN_WS2812            16
#endif

#endif
