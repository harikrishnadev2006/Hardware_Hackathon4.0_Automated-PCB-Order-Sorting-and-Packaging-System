/** @file app.h
 * @brief Portable application startup contract; owns no hardware.
 */
#ifndef APP_H
#define APP_H
/** @brief Starts onboard blinking in the calling application task.
 * @pre Called once from the platform entry point in task context.
 * @note Does not return during normal operation; returns on GPIO failure.
 */
void app_start(void);
#endif /* APP_H */
