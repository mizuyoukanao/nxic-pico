#include <assert.h>
#include <stdio.h>
#include "board_config.h"
#include "status_led.h"
#include "hardware/gpio.h"
#include "hardware/pwm.h"

// Verify the new driver without requiring PIO2 or a WS2812 program on RP2040.
_Static_assert(PIN_USB_HOST_DP == 0 && PIN_USB_HOST_DM == 1, "Picossci USB pins");
_Static_assert(PIN_STATUS_LED == 25 && STATUS_LED_ACTIVE_LOW, "Picossci LED wiring");
_Static_assert(!NXIC_LED_WS2812, "Picossci must not allocate WS2812 PIO");
static bool initialized, pin_connected, started;
static unsigned last_level;

unsigned pwm_gpio_to_slice_num(unsigned gpio) { assert(gpio == 25); return 4; }
unsigned pwm_gpio_to_channel(unsigned gpio) { assert(gpio == 25); return 1; }
void pwm_init(unsigned slice, const pwm_config *config, bool start) {
    assert(slice == 4 && config->wrap == 255 && config->divider == 64.0f && !start);
    initialized = true;
}
void pwm_set_chan_level(unsigned slice, unsigned channel, uint16_t level) {
    assert(initialized && slice == 4 && channel == 1 && level <= 256);
    last_level = level;
}
void gpio_set_function(unsigned gpio, unsigned function) {
    assert(initialized && !started && last_level == 256); // configure off before attaching PWM
    assert(gpio == 25 && function == GPIO_FUNC_PWM);
    pin_connected = true;
}
void pwm_set_enabled(unsigned slice, bool enabled) {
    assert(pin_connected && slice == 4 && enabled); started = true;
}
int main(void) {
    status_led_init(); assert(started && last_level == 256);
    led_set_rgb(0,0,255); assert(last_level == 0); // waiting, full brightness
    led_set_rgb(0,32,0); assert(last_level == 224); // normal operation
    led_set_rgb(24,0,32); assert(last_level == 224); // web config uses max(R,G,B)
    led_set_rgb(40,0,0); assert(last_level == 216); // errors still light up
    led_set_rgb(0,0,0); assert(last_level == 256); // brightness zero turns it fully off
    puts("PASS: Picossci GP0/GP1 profile, active-low GP25 PWM init/brightness/off without PIO");
}
