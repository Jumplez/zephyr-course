#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>
#include <our_drivers/led_sensor.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

int main(void)
{
	const struct device *dev = DEVICE_DT_GET_ANY(our_led_sensor);
	struct sensor_value val;
    int32_t counter = 1;

	if (!device_is_ready(dev)) {
		LOG_ERR("LED sensor device not ready");
		return -ENODEV;
	}

    LOG_INF("LED sensor ready, starting blink + custom API loop...");
    while (1) {
		led_sensor_set_custom_param(dev, counter++);

		sensor_sample_fetch(dev);
		k_sleep(K_MSEC(500));

		sensor_channel_get(dev, SENSOR_CHAN_ALL, &val);
		LOG_INF("Read back via sensor_channel_get: val1=%d", val.val1);
		k_sleep(K_MSEC(500));
	}

	return 0;
}
