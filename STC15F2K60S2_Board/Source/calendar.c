#include "calendar.h"

static unsigned char code month_days[12] = {31,28,31,30,31,30,31,31,30,31,30,31};

unsigned char days_in_month(unsigned int year, unsigned char month)
{
    unsigned char days;
    days = month_days[month - 1];
    /* Public UI restricts year to 2000..2099, including leap year 2000. */
    if (month == 2 && year % 4 == 0) ++days;
    return days;
}

unsigned char weekday_of(unsigned int year, unsigned char month,
                                unsigned char day)
{
    unsigned int elapsed, offset;
    unsigned char m;
    offset = year - 2000;
    /* 累加已过整年；(offset+3)/4 计入从 2000 年起已过的闰日。 */
    elapsed = offset * 365 + (offset + 3) / 4;
    for (m = 1; m < month; ++m) elapsed += days_in_month(year, m);
    elapsed += day - 1;
    /* 2000-01-01 was Saturday. Monday=1, Sunday=7. Max elapsed=36524. */
    return (unsigned char)((elapsed + 5) % 7 + 1);
}
