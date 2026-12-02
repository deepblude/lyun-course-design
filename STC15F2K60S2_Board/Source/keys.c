#include "board.h"
#include "keys.h"

static volatile unsigned char key_event = KEY_NONE;
static unsigned char key_candidate = KEY_NONE, key_count = 0;
static bit key_locked = 1;
static volatile bit long_enabled = 1; /* 上电为正常走时页 */
static bit k1_pending = 0;
static unsigned int hold_ms = 0;

/* 每毫秒采样。正常走时页 K1 短按延迟到松开确认，长按只发一次。
 * 其他页仍在稳定按下时立即发事件；本次按下的策略不随持有时长改变。
 */
void keys_sample(void)
{
    unsigned char raw;
    /* 低电平按下：取反后把 P3.2～P3.4 映射为位掩码 1、2、4。 */
    raw = ((~P3) >> 2) & 7;
    if (raw != 0 && raw != KEY_1 && raw != KEY_2 && raw != KEY_3) {
        key_locked = 1;
        k1_pending = 0;
        key_event = KEY_NONE;
    }
    /* 未完全释放就换成其他键，也取消待定 K1 短按。 */
    if (k1_pending && raw != KEY_NONE && raw != KEY_1) k1_pending = 0;
    /* 连续 20 次约 1 ms 采样相同才确认；读数变化就重新计数。 */
    if (raw != key_candidate) {
        key_candidate = raw;
        key_count = 1;
    } else if (key_count < DEBOUNCE_MS) ++key_count;
    if (key_count == DEBOUNCE_MS) {
        if (raw == KEY_NONE) {
            if (k1_pending && key_event == KEY_NONE) key_event = KEY_1;
            k1_pending = 0;
            key_locked = 0;
        } else if (!key_locked) {
            key_locked = 1;
            if (raw == KEY_1 && long_enabled) {
                k1_pending = 1;
                /* 计入已消抖的按住时间；本次采样会在下方再加一次。 */
                hold_ms = DEBOUNCE_MS - 1;
            } else if (key_event == KEY_NONE) key_event = raw;
        }
    }
    if (k1_pending && raw == KEY_1) {
        if (++hold_ms >= KEY_LONG_MS) {
            if (key_event == KEY_NONE) key_event = KEY_1_LONG;
            k1_pending = 0; /* 持续按住不重复，释放不再补发短按 */
        }
    }
}

void keys_set_long_enabled(unsigned char enabled)
{
    long_enabled = enabled != 0; /* 单比特写入；主循环按当前页面设置 */
}

/* 取出并清空单个事件，防止主循环重复消费同一次按键。 */
unsigned char keys_take(void)
{
    bit saved_ea;
    unsigned char event;
    saved_ea = EA; EA = 0;
    event = key_event;
    key_event = KEY_NONE;
    EA = saved_ea;
    return event;
}
