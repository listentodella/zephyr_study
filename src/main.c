
#include <SEGGER_RTT.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(myapp);

int main(void)
{
    SEGGER_RTT_Init();

    // SEGGER_RTT_WriteString(0, "RTT 直接 API 输出\n");
    // SEGGER_RTT_printf(0, "当前 tick: %u\n", k_uptime_get_32());

    // static char up_buf[256];
    // SEGGER_RTT_ConfigUpBuffer(1, "BinaryData", up_buf, sizeof(up_buf),
    //                           SEGGER_RTT_MODE_NO_BLOCK_SKIP);

    // uint8_t sensor_data[] = { 0xAA, 0xBB, 0xCC };
    // SEGGER_RTT_Write(1, sensor_data, sizeof(sensor_data));

    // char input[32];
    // int  len = SEGGER_RTT_Read(0, input, sizeof(input));
    // if (len > 0) {
    //     // SEGGER_RTT_printf(0, "收到输入: %.*s\n", len, input);
    // }

    while (1) {
        // LOG_INF("zlog info");
        // LOG_INF("zlog debug");
        SEGGER_RTT_printf(0, "当前 tick: %u\n", k_uptime_get_32());
        SEGGER_RTT_WriteString(0, "RTT 直接 API 输出\n");
        // SEGGER_RTT_WriteString(1, "RTT 直接 API 输出1111\n");
        k_msleep(1000);
    }
    return 0;
}
