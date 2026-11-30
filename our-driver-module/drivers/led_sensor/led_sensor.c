#define DT_DRV_COMPAT our_led_sensor

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <our_drivers/led_sensor.h>

LOG_MODULE_REGISTER(led_sensor, CONFIG_SENSOR_LOG_LEVEL);

struct led_sensor_config {
	struct gpio_dt_spec led;
};

struct led_sensor_data {
	int32_t led_state;
	int32_t custom_param;
};

int led_sensor_set_custom_param(const struct device *dev, int32_t value)
{
	if (!device_is_ready(dev)) {
		return -ENODEV;
	}

	struct led_sensor_data *data = dev->data;
	data->custom_param = value;

	LOG_INF("Custom extension API called: custom_param updated to %d", data->custom_param);
	return 0;
}

static int led_sensor_sample_fetch(const struct device *dev, enum sensor_channel chan)
{
	const struct led_sensor_config *cfg = dev->config;
	struct led_sensor_data *data = dev->data;

	ARG_UNUSED(chan);

	int ret = gpio_pin_set_dt(&cfg->led, 1);
	if (ret < 0) {
		return ret;
	}

	data->led_state = 1;
	LOG_INF("sample_fetch: LED ON");
	return 0;
}

static int led_sensor_channel_get(const struct device *dev, enum sensor_channel chan,
				  struct sensor_value *val)
{
	const struct led_sensor_config *cfg = dev->config;
	struct led_sensor_data *data = dev->data;

	ARG_UNUSED(chan);

	int ret = gpio_pin_set_dt(&cfg->led, 0);
	if (ret < 0) {
		return ret;
	}

	data->led_state = 0;
	val->val1 = data->custom_param;
	val->val2 = 0;
	LOG_INF("channel_get: LED OFF (returned val1=%d)", val->val1);
	return 0;
}

static DEVICE_API(sensor, led_sensor_api) = {
	.sample_fetch = led_sensor_sample_fetch,
	.channel_get = led_sensor_channel_get,
};

static int led_sensor_init(const struct device *dev)
{
	const struct led_sensor_config *cfg = dev->config;
	struct led_sensor_data *data = dev->data;

	if (!gpio_is_ready_dt(&cfg->led)) {
		LOG_ERR("LED GPIO device not ready");
		return -ENODEV;
	}

	return gpio_pin_configure_dt(&cfg->led, GPIO_OUTPUT_INACTIVE);
}

#define LED_SENSOR_DEFINE(inst)                                                                    \
	static struct led_sensor_data data_##inst;                                                 \
	static const struct led_sensor_config cfg_##inst = {                                       \
		.led = GPIO_DT_SPEC_INST_GET(inst, led_gpios),                                     \
	};                                                                                         \
	DEVICE_DT_INST_DEFINE(inst, led_sensor_init, NULL, &data_##inst, &cfg_##inst, POST_KERNEL, \
			      CONFIG_SENSOR_INIT_PRIORITY, &led_sensor_api);

DT_INST_FOREACH_STATUS_OKAY(LED_SENSOR_DEFINE)