#include "pico/stdlib.h"
#include "board_config.h"
#include "status_led.h"

#if NXIC_LED_WS2812
#include "hardware/pio.h"
#include "ws2812.pio.h"

// RP2350 only: keep the status LED separate from PIO-USB's PIO0/PIO1.
#define WS2812_PIO pio2
static unsigned ws2812_sm;

void status_led_init(void) {
    unsigned offset = pio_add_program(WS2812_PIO, &ws2812_program);
    ws2812_sm = pio_claim_unused_sm(WS2812_PIO, true);
    ws2812_program_init(WS2812_PIO, ws2812_sm, offset, PIN_WS2812, 800000.0f, false);
}

void led_set_rgb(uint8_t r, uint8_t g, uint8_t b) {
    static uint32_t last_color = 0xffffffff;
    // Waveshare's LED takes RGB order, not the usual WS2812 GRB.
    uint32_t color = ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
    if (color != last_color) {
        last_color = color;
        pio_sm_put_blocking(WS2812_PIO, ws2812_sm, color << 8u);
    }
}
#else
#include "hardware/gpio.h"
#include "hardware/pwm.h"
static unsigned led_slice, led_channel;

void status_led_init(void) {
    led_slice = pwm_gpio_to_slice_num(PIN_STATUS_LED);
    led_channel = pwm_gpio_to_channel(PIN_STATUS_LED);
    pwm_config cfg = pwm_get_default_config();
    pwm_config_set_wrap(&cfg, 255);
    pwm_config_set_clkdiv(&cfg, 64.0f);
    pwm_init(led_slice, &cfg, false);
    // Install the off level before connecting PWM to this active-low LED.
    led_set_rgb(0, 0, 0);
    gpio_set_function(PIN_STATUS_LED, GPIO_FUNC_PWM);
    pwm_set_enabled(led_slice, true);
}

void led_set_rgb(uint8_t r, uint8_t g, uint8_t b) {
    unsigned level = r > g ? r : g;
    if (b > level) level = b;
    // TOP=255 has 256 counts. A compare value of 256 is fully high,
    // whereas 255 would leave a one-count pulse on an active-low LED.
    level = (level * 256u + 127u) / 255u;
    if (STATUS_LED_ACTIVE_LOW) level = 256 - level;
    pwm_set_chan_level(led_slice, led_channel, level);
}
#endif
