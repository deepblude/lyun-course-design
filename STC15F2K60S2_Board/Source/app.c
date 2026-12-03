#include "app.h"
#include "clock.h"
#include "keys.h"
#include "display.h"
#include "calendar.h"
#include "led_effect.h"

/* 四种界面状态：走时、校时、日期输入、星期结果。 */
#define MODE_CLOCK 0
#define MODE_SET_TIME 1
#define MODE_DATE 2
#define MODE_WEEKDAY 3
/* time_page：0=时分、1=分秒；edit_field：时/分或年/月/日的索引。 */
static unsigned char ui_mode = MODE_CLOCK, time_page = 0, edit_field = 0;
static unsigned char edit_hour = 0, edit_minute = 0;
static unsigned int query_year = 2026;
static unsigned char query_month = 12, query_day = 3, query_weekday = 4;

/* 改年或月后，把超出本月范围的日修正到月末。 */
static void date_clamp(void)
{
    unsigned char limit;
    limit = days_in_month(query_year, query_month);
    if (query_day > limit) query_day = limit;
}

static void ui_key(unsigned char key)
{
    ClockSnapshot snapshot;
    /* 按当前页面解释同一个按键事件，只有走时页允许长按切灯效。 */
    if (key == KEY_NONE) return;
    if (ui_mode == MODE_CLOCK) {
        if (key == KEY_1_LONG) led_effect_next();
        else if (key == KEY_1) time_page = !time_page;
        else if (key == KEY_2) {
            clock_edit_begin(&snapshot);
            edit_hour = snapshot.hour;
            edit_minute = snapshot.minute;
            edit_field = 0;
            ui_mode = MODE_SET_TIME;
        } else if (key == KEY_3) {
            edit_field = 0;
            ui_mode = MODE_DATE;
        }
    } else if (ui_mode == MODE_SET_TIME) {
        if (key == KEY_1) edit_field = !edit_field;
        else if (key == KEY_2) {
            if (edit_field == 0) edit_hour = (edit_hour + 1) % 24;
            else edit_minute = (edit_minute + 1) % 60;
        } else if (key == KEY_3) {
            clock_save(edit_hour, edit_minute);
            time_page = 0;
            ui_mode = MODE_CLOCK;
        }
    } else if (ui_mode == MODE_DATE) {
        if (key == KEY_1) edit_field = (edit_field + 1) % 3;
        else if (key == KEY_2) {
            if (edit_field == 0) {
                if (++query_year > 2099) query_year = 2000;
            } else if (edit_field == 1) {
                if (++query_month > 12) query_month = 1;
            } else {
                if (++query_day > days_in_month(query_year, query_month)) query_day = 1;
            }
            date_clamp();
        } else if (key == KEY_3) {
            query_weekday = weekday_of(query_year, query_month, query_day);
            ui_mode = MODE_WEEKDAY;
        }
    } else if (ui_mode == MODE_WEEKDAY) {
        if (key == KEY_1) {
            edit_field = 0;
            ui_mode = MODE_DATE;
        } else if (key == KEY_3) {
            time_page = 0;
            ui_mode = MODE_CLOCK;
        }
    }
    /* Every accepted single-key gesture starts a visible edit phase. */
    clock_blink_restart();
}

static void display_render(void)
{
    unsigned char frame[4], left, right, visible, h, m, s;
    ClockSnapshot snapshot;
    /* 一次读取完整快照，避免进位瞬间出现新秒配旧分钟。 */
    clock_read(&snapshot);
    h = snapshot.hour;
    m = snapshot.minute;
    s = snapshot.second;
    visible = snapshot.visible;
    left = h;
    right = m;
    if (ui_mode == MODE_CLOCK && time_page) {
        left = m;
        right = s;
    } else if (ui_mode == MODE_SET_TIME) {
        left = edit_hour;
        right = edit_minute;
    } else if (ui_mode == MODE_DATE) {
        if (edit_field == 0) {
            left = (unsigned char)(query_year / 100);
            right = (unsigned char)(query_year % 100);
        } else {
            left = query_month;
            right = query_day;
        }
    }
    /* 每个两位数拆为十位、个位，因而自动保留前导零。 */
    frame[0] = display_digit(left / 10);
    frame[1] = display_digit(left % 10);
    frame[2] = display_digit(right / 10);
    frame[3] = display_digit(right % 10);
    if (ui_mode == MODE_WEEKDAY) {
        frame[0] = frame[1] = frame[2] = SEG_DASH;
        frame[3] = display_digit(query_weekday);
    } else if (ui_mode == MODE_CLOCK && time_page) {
        /* 第二位的小数点位于四位数字中间；低有效段码清 bit7 点亮。 */
        frame[1] &= 0x7F;
    }
    else if (!visible) {
        if ((ui_mode == MODE_SET_TIME && edit_field == 0) ||
            (ui_mode == MODE_DATE && edit_field <= 1)) {
            frame[0] = frame[1] = SEG_BLANK;
        }
        if ((ui_mode == MODE_SET_TIME && edit_field == 1) ||
            (ui_mode == MODE_DATE && edit_field != 1)) {
            frame[2] = frame[3] = SEG_BLANK;
        }
    }
    /* Publish one coherent frame; ISR latches it only at digit zero. */
    display_publish(frame);
}

void app_step(void)
{
    ui_key(keys_take());
    keys_set_long_enabled(ui_mode == MODE_CLOCK);
    display_render();
}
