#ifndef PROJECT_CALENDAR_H
#define PROJECT_CALENDAR_H

/* 纯计算模块；输入范围 2000..2099、月 1..12、合法日期。 */
unsigned char days_in_month(unsigned int year, unsigned char month);
unsigned char weekday_of(unsigned int year, unsigned char month, unsigned char day);

#endif
