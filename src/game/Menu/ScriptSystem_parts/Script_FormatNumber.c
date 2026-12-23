#include <nitro/types.h>

typedef struct {
    const char *str;
    s32 decs;
} UnkPkt_020556c0;

typedef struct {
    u8 pad0[0xc];
    UnkPkt_020556c0 *pkt;
    s32 mode;
    u8 f14[4];
} UnkArg_020556c0;

extern char data_02109080[];
u32 strlen(const char *);
char *strrchr(const char *, s32);
s32 VMRefString_Create(const char *);
void ScriptVariant_SetRefString(void *, s32);
char *_Znam(u32);
void _ZdaPv(void *);

#pragma thumb on
void Script_FormatNumber(void *unused, UnkArg_020556c0 *arg)
{
    const char *s = arg->pkt->str;
    s32 len;
    BOOL hasDec;
    s32 decs;
    const char *dot;
    s32 intlen;
    s32 n;
    char *buf;
    s32 pos;
    s32 cnt;

    if (s == NULL) {
        return;
    }
    len = strlen(s);
    if (len == 0) {
        ScriptVariant_SetRefString(arg->f14, VMRefString_Create(data_02109080));
        return;
    }
    hasDec = FALSE;
    decs = 0;
    if (arg->mode == 2) {
        decs = arg->pkt->decs;
        if (decs > 0) {
            hasDec = TRUE;
        } else {
            decs = 0;
        }
    }
    dot = strrchr(s, '.');
    if (hasDec) {
        if (dot == NULL) {
            intlen = len;
        } else {
            intlen = dot - s;
        }
    } else {
        intlen = len;
    }
    {
    s32 c = (intlen - 1) / 3;
    if (c < 0) {
        c = 0;
    }
    n = intlen + c + 1;
    }
    if (hasDec) {
        n += decs + 1;
    }
    buf = _Znam(n);
    {
    s32 end = n - 1;
    buf[end] = 0;
    pos = end - 1;
    }
    if (hasDec) {
        s32 pad;
        s32 i;
        if (dot == NULL) {
            pad = decs;
        } else {
            pad = decs - (s + len - dot - 1);
        }
        if (pad < 0) {
            pad = 0;
        }
        for (i = 0; i < pad; i++) {
            buf[pos--] = '0';
        }
        if (dot != NULL) {
            const char *q;
            for (q = dot + decs; q > dot; q--) {
                buf[pos--] = *q;
            }
        }
        buf[pos--] = '.';
    }
    cnt = 0;
    {
    s32 j;
    for (j = intlen - 1; j >= 0; j--) {
        buf[pos--] = s[j];
        cnt++;
        if (cnt == 3) {
            buf[pos--] = ',';
            cnt = 0;
        }
    }
    }
    ScriptVariant_SetRefString(arg->f14, VMRefString_Create(buf));
    _ZdaPv(buf);
}
#pragma thumb reset
