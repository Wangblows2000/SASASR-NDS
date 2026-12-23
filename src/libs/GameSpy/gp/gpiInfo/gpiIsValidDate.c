#include <nitro/types.h>

#pragma thumb on

BOOL gpiIsValidDate(s32 day, s32 month, s32 year) {
    if (day == 0 && month == 0 && year == 0)
        return TRUE;
    if (day < 0 || month < 0 || year < 0)
        return FALSE;
    switch (month) {
    case 0:
        if (day != 0)
            return FALSE;
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        if (day > 31)
            return FALSE;
        break;
    case 4:
    case 6:
    case 9:
    case 11:
        if (day > 30)
            return FALSE;
        break;
    case 2:
        if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
            if (day > 29)
                return FALSE;
        } else {
            if (day > 28)
                return FALSE;
        }
        break;
    default:
        return FALSE;
    }
    if (year < 1900)
        return FALSE;
    if (year > 2079)
        return FALSE;
    if (year == 2079) {
        if (month > 6)
            return FALSE;
        if (month == 6 && day > 6)
            return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
