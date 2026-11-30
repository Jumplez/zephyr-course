#ifndef OUR_DRIVERS_LED_SENSOR_H_
#define OUR_DRIVERS_LED_SENSOR_H_

#include <stdint.h>
#include <zephyr/device.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Custom extension API function to update a runtime parameter in dynamic driver data.
 *
 * @param dev Pointer to the LED sensor device instance.
 * @param value New parameter value to store in dev->data.
 * @return 0 on success, negative errno on failure.
 */
int led_sensor_set_custom_param(const struct device *dev, int32_t value);

#ifdef __cplusplus
}
#endif

#endif /* OUR_DRIVERS_LED_SENSOR_H_ */