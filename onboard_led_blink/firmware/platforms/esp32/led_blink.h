/** @file led_blink.h
 * @brief Blocking blink runner for the ESP-IDF application task.
 */
#ifndef LED_BLINK_H
#define LED_BLINK_H

/** @brief Configures the onboard LED off and toggles every configured interval.
 *
 * Runs indefinitely on success, sleeping the calling task between transitions.
 * Other system tasks remain schedulable. Missed deadlines restart the interval
 * rather than producing catch-up bursts. GPIO errors are logged and the LED
 * is driven inactive on a best-effort basis before returning.
 * @pre Call once from task context, never from an ISR.
 */
void led_blink_run(void);
#endif /* LED_BLINK_H */
