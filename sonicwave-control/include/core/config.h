/* --- config.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

namespace Config
{
    // Liaison PC (UART)
    constexpr uint32_t DEFAULT_BAUD = 115200;
    constexpr uint32_t SERIAL_READY_TIMEOUT_MS = 2000;
    constexpr uint32_t SYNC_TIMEOUT_MS = 10000;

    // Broches & niveaux actifs des LEDs
    constexpr uint8_t PIN_STATUS_LED = LED_BUILTIN;
    constexpr bool STATUS_LED_ON_LEVEL = 0;
    constexpr uint8_t PIN_BPM_LED = D5;
    constexpr bool BPM_LED_ON_LEVEL = 1;

    // Timings applicatifs
    constexpr int MSG_BLINK_MS = 50;
    constexpr uint32_t STARTUP_DELAY_MS = 3000;
    constexpr uint32_t ERROR_BLINK_MS = 100;
    constexpr uint32_t LOOP_DELAY_MS = 1;
    constexpr uint32_t DRAW_DELAY_MS = 200;

    // Séquenceur & écran LCD
    constexpr uint8_t DEFAULT_BPM = 125;
    constexpr uint8_t BEATS_PER_BAR = 4;
    constexpr uint8_t STEPS_PER_BEAT = 4;
    constexpr uint8_t TOTAL_STEPS = BEATS_PER_BAR * STEPS_PER_BEAT;
    constexpr uint8_t LCD_COLS = 16;
    constexpr uint8_t LCD_ROWS = 2;

    // Entrées (capteurs)
    constexpr uint32_t BUTTON_DEBOUNCE_MS = 50;
    constexpr int POT_CHANGE_THRESHOLD = 5;
}

#endif // CONFIG_H
