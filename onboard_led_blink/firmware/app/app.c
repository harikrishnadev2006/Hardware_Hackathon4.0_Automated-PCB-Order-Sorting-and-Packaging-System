/** @file app.c
 * @brief Starts the blink runner using the existing application task.
 */
#include "app.h"
#include "led_blink.h"

void app_start(void)
{
    led_blink_run();
}
