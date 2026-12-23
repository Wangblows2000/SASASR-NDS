#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiInfo.h"
#include "libs/GameSpy/gp/gpiUtility.h"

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

s32 gpiIntToDate(void *p, s32 date, s32 *day, s32 *month, s32 *year) {
    s32 d = (date >> 24) & 0xff;
    s32 m = (date >> 16) & 0xff;
    s32 y = date & 0xffff;
    if (!gpiIsValidDate(d, m, y)) {
        gpiSetErrorString(p, (s32)data_0211090c);
        return 2;
    }
    *day = d;
    *month = m;
    *year = y;
    return 0;
}

void gpiInfoCacheToArg(Src_020a7264 *s, Dst_020a7264 *d) {
    if (s->nick)
        strzcpy((s32)d->nick, (s32)s->nick, 0x1f);
    else
        d->nick[0] = '\0';
    if (s->uniq)
        strzcpy((s32)d->uniq, (s32)s->uniq, 0x15);
    else
        d->uniq[0] = '\0';
    if (s->email)
        strzcpy((s32)d->email, (s32)s->email, 0x33);
    else
        d->email[0] = '\0';
    if (s->first)
        strzcpy((s32)d->first, (s32)s->first, 0x1f);
    else
        d->first[0] = '\0';
    if (s->last)
        strzcpy((s32)d->last, (s32)s->last, 0x1f);
    else
        d->last[0] = '\0';
    if (s->home)
        strzcpy((s32)d->home, (s32)s->home, 0x4c);
    else
        d->home[0] = '\0';
    d->ffc = s->f18;
    strzcpy((s32)d->f100, (s32)s->f1c, 0xb);
    strzcpy((s32)d->f10b, (s32)s->f27, 3);
    d->f110 = s->f2c;
    d->f114 = s->f30;
    if (s->f34)
        strzcpy((s32)d->f118, (s32)s->f34, 0x80);
    else
        d->f118[0] = '\0';
    d->f198 = s->fb4;
    d->f19c = s->fb8;
    d->f1a0 = s->fbc;
    d->f1a4 = s->fc0;
    d->f1a8 = s->fc4;
    if (s->fc8)
        strzcpy((s32)d->f1ac, (s32)s->fc8, 0x33);
    else
        d->f1ac[0] = '\0';
    d->ffc = s->f18;
    d->f110 = s->f2c;
    d->f114 = s->f30;
    d->f198 = s->fb4;
    d->f19c = s->fb8;
    d->f1a0 = s->fbc;
    d->f1a4 = s->fc0;
    d->f1a8 = s->fc4;
    d->f1e0 = s->fcc;
    d->f1e4 = s->fd0;
    d->f1e8 = s->fd4;
    d->f1ec = s->fd8;
    d->f1f0 = s->fdc;
    d->f1f4 = s->fe0;
    d->f1f8 = s->fe4;
    d->f1fc = s->fe8;
    d->f200 = s->fec;
}

#pragma thumb reset

