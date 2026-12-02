/* 主入口仅组织初始化与调度，具体业务放在对应 .c/.h 模块。 */
#include "board.h"
#include "timer.h"
#include "app.h"
#include "led_effect.h"

void main(void)
{
    /* 先关闭危险输出、配置引脚，再建立灯效首帧，最后开放定时中断。 */
    board_init();
    led_effect_init();
    timer0_init();
    /* 前台反复处理事件和灯效；计时与扫描由中断推进，不用延时等待。 */
    while (1) {
        app_step();
        led_effect_poll();
    }
}
