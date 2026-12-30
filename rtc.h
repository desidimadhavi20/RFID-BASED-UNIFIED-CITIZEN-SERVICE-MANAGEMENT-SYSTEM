#ifndef RTC_H
#define RTC_H

#include <stdint.h>

typedef struct {
    uint8_t sec;
    uint8_t min;
    uint8_t hour;
    uint8_t dom;
    uint8_t month;
    uint16_t year;
} RTC_Time;

void RTC_Init(void);
void RTC_SetTime(RTC_Time* time);
void RTC_GetTime(RTC_Time* time);
void RTC_ToString(char* buffer);

#endif
