#ifndef TEST_HARDWARE_PWM_H_
#define TEST_HARDWARE_PWM_H_
#include <stdbool.h>
#include <stdint.h>
typedef struct { unsigned wrap; float divider; } pwm_config;
static inline pwm_config pwm_get_default_config(void) { return (pwm_config){65535, 1.0f}; }
static inline void pwm_config_set_wrap(pwm_config *c, uint16_t wrap) { c->wrap = wrap; }
static inline void pwm_config_set_clkdiv(pwm_config *c, float divider) { c->divider = divider; }
unsigned pwm_gpio_to_slice_num(unsigned gpio);
unsigned pwm_gpio_to_channel(unsigned gpio);
void pwm_init(unsigned slice, const pwm_config *config, bool start);
void pwm_set_chan_level(unsigned slice, unsigned channel, uint16_t level);
void pwm_set_enabled(unsigned slice, bool enabled);
#endif
