#ifndef NXIC_STATUS_LED_H_
#define NXIC_STATUS_LED_H_
#include <stdint.h>
void status_led_init(void);
// RGB on Waveshare; max(r,g,b) brightness on Picossci's monochrome LED.
void led_set_rgb(uint8_t r, uint8_t g, uint8_t b);
#endif
