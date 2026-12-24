// NXIC-pico: USB gamepad + keyboard/mouse -> Switch Pro Controller converter
// for Waveshare RP2350-USB-A and Switch Science Picossci USB Host.
//
//   core0: TinyUSB device stack on the native USB (USB-C) -> Switch dock
//   core1: TinyUSB host stack on PIO-USB (board-specific pins) -> USB-A hub

#include "hardware/clocks.h"
#include "hardware/watchdog.h"
#include "pico/multicore.h"
#include "pico/stdlib.h"

#include "pio_usb.h"
#include "tusb.h"

#include "config.h"
#include "config_mode.h"
#include "hid_input.h"
#include "mapping.h"
#include "procon.h"
#include "settings.h"
#include "status_led.h"

// Watchdog scratch magic that requests web config mode after reboot
#define CONFIG_MODE_MAGIC 0x4E434647u // 'NCFG'

static void core1_main(void) {
    sleep_ms(10);

    pio_usb_configuration_t pio_cfg = PIO_USB_DEFAULT_CONFIG;
    pio_cfg.pin_dp = PIN_USB_HOST_DP;
    pio_cfg.pinout = PIO_USB_PINOUT_DPDM; // D- = D+ + 1 on both boards
    tuh_configure(BOARD_TUH_RHPORT, TUH_CFGID_RPI_PIO_USB_CONFIGURATION, &pio_cfg);
    tuh_init(BOARD_TUH_RHPORT);

    for (;;) {
        tuh_task();
        hid_input_task();
    }
}

static void led_task(void) {
    uint32_t ms = to_ms_since_boot(get_absolute_time());
    uint8_t bright = g_settings.led_brightness;
    uint8_t r = 0, g = 0, b = 0;

    if (!procon_active()) {
        // Waiting for the Switch handshake: blinking blue
        if ((ms / 500) & 1) b = bright;
    } else {
        switch (mapping_debug_accel_mode()) {
            default: g = bright; break;             // attitude tilt: green
            case 1:  r = bright; g = bright; break; // constant flat: yellow
            case 2:  r = bright; break;             // zero (NXIC): red
        }
    }
    led_set_rgb(r, g, b);
}

// Ctrl+Alt+W reboots into the web configurator
static void config_chord_task(void) {
    uint8_t mods = hid_kbd_modifiers();
    if ((mods & KEYBOARD_MODIFIER_LEFTCTRL) && (mods & KEYBOARD_MODIFIER_LEFTALT) &&
        hid_key_down(HID_KEY_W)) {
        watchdog_hw->scratch[2] = CONFIG_MODE_MAGIC;
        watchdog_reboot(0, 0, 0);
        for (;;) tight_loop_contents();
    }
}

int main(void) {
    // Pico-PIO-USB requires the system clock to be a multiple of 12 MHz
    set_sys_clock_khz(120000, true);

    settings_init();
    status_led_init();

    if (watchdog_hw->scratch[2] == CONFIG_MODE_MAGIC) {
        watchdog_hw->scratch[2] = 0;
        config_mode_main(); // core0 only, never returns
    }

    hid_input_init();
    procon_init();

    multicore_reset_core1();
    multicore_launch_core1(core1_main);

    tud_init(BOARD_TUD_RHPORT);

    for (;;) {
        tud_task();
        procon_task();
        config_chord_task();
        led_task();
    }
}
