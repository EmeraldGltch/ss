#include <rvl/os.h>

#define OS_EPOCH_DAYS 0xB2575

static s32 YearDays[12] = {
    0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334,
};

static s32 LeapYearDays[12] = {
    0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335,
};

asm OSTime OSGetTime(void) {
    nofralloc

    mftbu r3
    mftb r4
    mftbu r5
    cmpw r3, r5
    bne OSGetTime

    blr
}

asm OSTick OSGetTick(void) {
    nofralloc

    mftb r3
    blr
}

OSTime __OSGetSystemTime(void) {
    BOOL enabled;
    OSTime* timeAdjustAddr;
    OSTime result;

    timeAdjustAddr = (OSTime*)0x800030D8;
    enabled = OSDisableInterrupts();

    result = OSGetTime() + *timeAdjustAddr;
    OSRestoreInterrupts(enabled);
    return result;
}

OSTime __OSTimeToSystemTime(OSTime time) {
    BOOL enabled;
    OSTime* timeAdjustAddr;
    OSTime result;

    timeAdjustAddr = (OSTime*)0x800030D8;
    enabled = OSDisableInterrupts();
    result = *timeAdjustAddr + time;
    OSRestoreInterrupts(enabled);
    return result;
}

static inline s32 IsLeapYear(s32 year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static inline s32 GetLeapDays(s32 year) {
    if (year < 1) {
        return 0;
    }

    return (year + 3) / 4 - (year - 1) / 100 + (year - 1) / 400;
}

static inline void GetDates(s32 days, OSCalendarTime* td) {
    s32 year;
    s32 n;
    s32 month;
    s32* md;

    td->week_day = (days + 6) % 7;

    for (year = days / 365; days < (n = year * 365 + GetLeapDays(year)); year--) {
    }

    days -= n;
    td->year = year;
    td->year_day = days;

    md = IsLeapYear(year) ? LeapYearDays : YearDays;
    for (month = 12; days < md[--month];) {
    }

    td->month = month;
    td->month_day = days - md[month] + 1;
}

void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime* td) {
    s32 days;
    s32 secs;
    OSTime d;

    d = ticks % OS_SEC_TO_TICKS(1);
    if (d < 0) {
        d += OS_SEC_TO_TICKS(1);
    }

    td->usec = OS_TICKS_TO_USEC(d) % 1000;
    td->msec = OS_TICKS_TO_MSEC(d) % 1000;

    ticks -= d;

    days = (OS_TICKS_TO_SEC(ticks) / 86400) + OS_EPOCH_DAYS;
    secs = OS_TICKS_TO_SEC(ticks) % 86400;
    if (secs < 0) {
        days -= 1;
        secs += 86400;
    }

    GetDates(days, td);

    td->hour = secs / 60 / 60;
    td->min = secs / 60 % 60;
    td->sec = secs % 60;
}
