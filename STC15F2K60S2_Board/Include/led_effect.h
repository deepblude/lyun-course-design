#ifndef PROJECT_LED_EFFECT_H
#define PROJECT_LED_EFFECT_H
/* 上电自动循环；固定200ms，K1长按切模式，不提供调速/暂停键。 */
void led_effect_init(void);
void led_effect_tick(void); /* ISR 仅计数 */
void led_effect_poll(void); /* 主循环推进并输出 */
void led_effect_next(void); /* 主循环切换自动/四种固定灯效 */
#endif
