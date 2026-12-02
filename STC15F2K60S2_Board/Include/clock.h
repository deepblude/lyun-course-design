#ifndef PROJECT_CLOCK_H
#define PROJECT_CLOCK_H

#define BLINK_MS 500
#define SECOND_MS 1000
typedef struct {
    unsigned char hour, minute, second, visible;
} ClockSnapshot;
/* tick 仅由定时中断调用；其余接口仅在主循环调用。 */
void clock_tick(void);
void clock_read(ClockSnapshot *out);
void clock_edit_begin(ClockSnapshot *out);
void clock_save(unsigned char hour, unsigned char minute);
void clock_blink_restart(void);

#endif
