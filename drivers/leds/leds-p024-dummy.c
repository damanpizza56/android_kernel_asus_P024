/*
 * No-op "red" / "green" LED class devices for the ZenPad 8 Z380KL (P024).
 *
 * The Z00L light HAL (android.hardware.light@2.0-service.asus_8953) opens
 * /sys/class/leds/{red,green}/{brightness,pwm_us} at start-up and exits if
 * they are missing. The P024 has no notification LED, so these devices just
 * remember the last written values.
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/leds.h>
#include <linux/device.h>
#include <linux/kernel.h>

struct p024_led {
	struct led_classdev cdev;
	unsigned long pwm_us;
};

static struct p024_led p024_leds[] = {
	{ .cdev = { .name = "red",   .max_brightness = LED_FULL } },
	{ .cdev = { .name = "green", .max_brightness = LED_FULL } },
};

static void p024_led_set(struct led_classdev *cdev, enum led_brightness value)
{
	/* nothing to drive on this board */
}

static ssize_t pwm_us_show(struct device *dev, struct device_attribute *attr,
			   char *buf)
{
	struct led_classdev *cdev = dev_get_drvdata(dev);
	struct p024_led *led = container_of(cdev, struct p024_led, cdev);

	return scnprintf(buf, PAGE_SIZE, "%lu\n", led->pwm_us);
}

static ssize_t pwm_us_store(struct device *dev, struct device_attribute *attr,
			    const char *buf, size_t count)
{
	struct led_classdev *cdev = dev_get_drvdata(dev);
	struct p024_led *led = container_of(cdev, struct p024_led, cdev);
	unsigned long val;

	if (kstrtoul(buf, 10, &val))
		return -EINVAL;
	led->pwm_us = val;
	return count;
}

static DEVICE_ATTR(pwm_us, 0664, pwm_us_show, pwm_us_store);

static int __init p024_dummy_leds_init(void)
{
	int i, ret;

	for (i = 0; i < ARRAY_SIZE(p024_leds); i++) {
		p024_leds[i].cdev.brightness_set = p024_led_set;
		ret = led_classdev_register(NULL, &p024_leds[i].cdev);
		if (ret) {
			pr_err("p024-dummy-leds: %s register failed %d\n",
			       p024_leds[i].cdev.name, ret);
			continue;
		}
		ret = device_create_file(p024_leds[i].cdev.dev, &dev_attr_pwm_us);
		if (ret)
			pr_err("p024-dummy-leds: %s pwm_us failed %d\n",
			       p024_leds[i].cdev.name, ret);
	}
	pr_info("p024-dummy-leds: registered red/green\n");
	return 0;
}
late_initcall(p024_dummy_leds_init);

MODULE_LICENSE("GPL");
