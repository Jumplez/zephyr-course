#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>

/* The devicetree node identifier for the "led0" alias. */
#define LED_NODE DT_ALIAS(app_led)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED_NODE, gpios);

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

int main(void)
{
	const struct device *dev = DEVICE_DT_GET_ANY(our_led_sensor);
	struct sensor_value val;

	if (!device_is_ready(dev)) {
		LOG_ERR("LED sensor device not ready");
		return -ENODEV;
	}

	LOG_INF("LED sensor ready, starting blink loop...");

	while (1) {
		sensor_sample_fetch(dev);
		k_sleep(K_MSEC(500));

		sensor_channel_get(dev, SENSOR_CHAN_ALL, &val);
		k_sleep(K_MSEC(500));
	}

	return 0;
}
