#include <lpc214x.h>
#include <stdio.h>
#include "rtc.h"

void RTC_Init(void) {
    CCR = 0x01; // Enable Clock
}

void RTC_SetTime(RTC_Time* time) {
    SEC = time->sec;
    MIN = time->min;
    HOUR = time->hour;
    DOM = time->dom;
    MONTH = time->month;
    YEAR = time->year;
}

void RTC_GetTime(RTC_Time* time) {
    time->sec = SEC;
    time->min = MIN;
    time->hour = HOUR;
    time->dom = DOM;
    time->month = MONTH;
    time->year = YEAR;
}

void RTC_ToString(char* buffer) {
    RTC_Time time;
    RTC_GetTime(&time);
    sprintf(buffer, "%02d/%02d/%04d %02d:%02d", time.dom, time.month, time.year, time.hour, time.min);
}
