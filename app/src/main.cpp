#include <stdlib.h>
#include <errno.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/shell/shell.h>
#include <our_drivers/led_sensor.h>

#define CUSTOM_PARAM_MIN 0
#define CUSTOM_PARAM_MAX 100

static const struct device *const led_dev = DEVICE_DT_GET_ANY(our_led_sensor);

static int cmd_sensor_fetch(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	if (!device_is_ready(led_dev)) {
		shell_error(sh, "Sensor device not ready");
		return -ENODEV;
	}

	int ret = sensor_sample_fetch(led_dev);
	if (ret < 0) {
		shell_error(sh, "sensor_sample_fetch failed (%d)", ret);
		return ret;
	}

	shell_print(sh, "Sample fetched (LED ON)");
	return 0;
}

static int cmd_sensor_read(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	if (!device_is_ready(led_dev)) {
		shell_error(sh, "Sensor device not ready");
		return -ENODEV;
	}

	struct sensor_value val;
	int ret = sensor_channel_get(led_dev, SENSOR_CHAN_ALL, &val);
	if (ret < 0) {
		shell_error(sh, "sensor_channel_get failed (%d)", ret);
		return ret;
	}

	shell_print(sh, "Sensor value: val1=%d, val2=%d (LED OFF)", val.val1, val.val2);
	return 0;
}

static int cmd_sensor_info(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	if (led_dev == NULL) {
		shell_error(sh, "Sensor device not found in Devicetree");
		return -ENODEV;
	}

	shell_print(sh, "Device name: %s", led_dev->name);
	shell_print(sh, "Ready state: %s", device_is_ready(led_dev) ? "READY" : "NOT READY");
	return 0;
}

static int cmd_sensor_set(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);

	if (!device_is_ready(led_dev)) {
		shell_error(sh, "Sensor device not ready");
		return -ENODEV;
	}

	char *endptr = NULL;
	errno = 0;
	long parsed = strtol(argv[1], &endptr, 10);

	if (errno != 0 || endptr == argv[1] || *endptr != '\0') {
		shell_error(sh, "Invalid integer '%s'. Expected value between %d and %d",
			    argv[1], CUSTOM_PARAM_MIN, CUSTOM_PARAM_MAX);
		return -EINVAL;
	}

	if (parsed < CUSTOM_PARAM_MIN || parsed > CUSTOM_PARAM_MAX) {
		shell_error(sh, "Value %ld out of range [%d..%d]",
			    parsed, CUSTOM_PARAM_MIN, CUSTOM_PARAM_MAX);
		return -EINVAL;
	}

	int ret = led_sensor_set_custom_param(led_dev, (int32_t)parsed);
	if (ret < 0) {
		shell_error(sh, "Failed to set custom param (%d)", ret);
		return ret;
	}

	shell_print(sh, "Custom parameter set to %d", (int32_t)parsed);
	return 0;
}

SHELL_STATIC_SUBCMD_SET_CREATE(sub_sensor,
	SHELL_CMD(fetch, NULL, "Fetch a sample (turns LED ON)", cmd_sensor_fetch),
	SHELL_CMD(read, NULL, "Read sensor channel (turns LED OFF)", cmd_sensor_read),
	SHELL_CMD(info, NULL, "Print device name and ready state", cmd_sensor_info),
    SHELL_CMD_ARG(set, NULL, "Set custom driver parameter <0..100>", cmd_sensor_set, 2, 0), // enforces exactly 2 arguments, such as set(1) x(2)
	SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(sensor, &sub_sensor, "LED sensor commands", NULL);

int main(void)
{
	if (!device_is_ready(led_dev)) {
		printk("Warning: LED sensor device not ready at boot\n");
	}

	return 0;
}
