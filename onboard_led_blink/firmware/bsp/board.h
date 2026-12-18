/** @file board.h
 * @brief Declarative onboard LED wiring; owns no peripheral resources.
 */
#ifndef BOARD_H
#define BOARD_H
#include <stdbool.h>
#include <stdint.h>
#include "app_config.h"

#define BOARD_NAME "GLYPH ESP32-S3"
#define BOARD_LED_GPIO APP_LED_GPIO
/* Active-high supplied by the user; physical validation remains pending. */
#define BOARD_LED_ACTIVE_LEVEL (1U)

/** @brief Returns the board identity string.
 * @return Borrowed static string, never NULL. Non-blocking.
 */
const char *board_name(void);

/** @brief Maps a logical LED state to its electrical output level.
 * @param[in] on True for illuminated, false for inactive.
 * @return GPIO level 0 or 1. Pure and non-blocking; performs no I/O.
 */
static inline uint32_t board_led_level(bool on)
{
    return on ? BOARD_LED_ACTIVE_LEVEL : (1U - BOARD_LED_ACTIVE_LEVEL);
}
#endif /* BOARD_H */
