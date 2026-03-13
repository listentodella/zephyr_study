
#include <SEGGER_RTT.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/gpio.h>

LOG_MODULE_REGISTER(myapp);

#define SLEEP_TIME_MS 1000
#define LED3_R_NODE   DT_ALIAS(led3r)
#define LED3_G_NODE   DT_ALIAS(led3g)
#define LED3_B_NODE   DT_ALIAS(led3b)
#define LED4_R_NODE   DT_ALIAS(led4r)
#define LED4_G_NODE   DT_ALIAS(led4g)
#define LED4_B_NODE   DT_ALIAS(led4b)

static const struct gpio_dt_spec leds[] = {
    GPIO_DT_SPEC_GET(LED3_R_NODE, gpios), GPIO_DT_SPEC_GET(LED3_G_NODE, gpios),
    GPIO_DT_SPEC_GET(LED3_B_NODE, gpios), GPIO_DT_SPEC_GET(LED4_R_NODE, gpios),
    GPIO_DT_SPEC_GET(LED4_G_NODE, gpios), GPIO_DT_SPEC_GET(LED4_B_NODE, gpios)
};

int main(void)
{
    int ret = 0;
    SEGGER_RTT_Init();

    for (int i = 0; i < ARRAY_SIZE(leds); i++) {
        if (!gpio_is_ready_dt(&leds[i])) {
            LOG_ERR("led %d gpio not ready!", i);
            return 0;
        }

        ret = gpio_pin_configure_dt(&leds[i], GPIO_OUTPUT_ACTIVE);
        if (ret < 0) {
            LOG_ERR("Error configuring led %d gpio!", i);
            return 0;
        }
    }

    while (1) {
        for (int i = 0; i < ARRAY_SIZE(leds); i++) {
            gpio_pin_toggle_dt(&leds[i]);
            k_msleep(500);
        }
        // LOG_INF("zlog info");
        // LOG_INF("zlog debug");
        // SEGGER_RTT_printf(0, "当前 tick: %u\n", k_uptime_get_32());
        // SEGGER_RTT_WriteString(0, "RTT 直接 API 输出\n");
        // SEGGER_RTT_WriteString(1, "RTT 直接 API 输出1111\n");
        k_msleep(1000);
    }
    return 0;
}
