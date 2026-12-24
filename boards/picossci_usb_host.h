// Switch Science Picossci USB Host, SSCI-091589 (product 9158).
// This file is also parsed by CMake and included by assembler.
#ifndef NXIC_BOARDS_PICOSSCI_USB_HOST_H_
#define NXIC_BOARDS_PICOSSCI_USB_HOST_H_

pico_board_cmake_set(PICO_PLATFORM, rp2040)
#define SWITCHSCIENCE_PICOSSCI_USB_HOST 1

// Onboard green LED: 3V3 -> resistor -> LED -> GP25 (active low).
#define PICO_DEFAULT_LED_PIN 25
#define PICO_DEFAULT_LED_PIN_INVERTED 1

// W25Q16JV: 16 Mbit / 2 MiB, compatible with the SDK Winbond boot stage.
#define PICO_BOOT_STAGE2_CHOOSE_W25Q080 1
#ifndef PICO_FLASH_SPI_CLKDIV
#define PICO_FLASH_SPI_CLKDIV 2
#endif
pico_board_cmake_set_default(PICO_FLASH_SIZE_BYTES, (2 * 1024 * 1024))
#ifndef PICO_FLASH_SIZE_BYTES
#define PICO_FLASH_SIZE_BYTES (2 * 1024 * 1024)
#endif

// No default UART: GP0/GP1 are wired to USB-A D+/D-.
// The 12 MHz external oscillator uses the SDK's default reference frequency.
#endif
