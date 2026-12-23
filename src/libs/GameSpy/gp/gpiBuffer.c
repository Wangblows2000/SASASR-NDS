#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"

#pragma thumb on

int gpiAppendCharToBuffer(void *p, GPIMessage *b, int c) {
    s32 len = b->buffer.len;
    s32 cap = b->buffer.size;
    char *d = b->buffer.buffer;
    if (cap == len) {
        cap += 0x800;
        d = ((char * (*)(char *, int))gsirealloc)(d, cap + 1);
        if (d == 0) {
            gpiSetErrorString(p, (s32)data_02110338);
            return 1;
        }
    }
    d[len] = c;
    d[(u32)(len + 1)] = 0;
    b->buffer.len++;
    b->buffer.buffer = d;
    b->buffer.size = cap;
    return 0;
}

int gpiAppendStringToBufferLen(void *p, GPIMessage *b, const char *s, s32 n) {
    s32 len;
    s32 cap;
    char *d;
    if (s == 0)
        return 0;
    len = b->buffer.len;
    cap = b->buffer.size;
    d = b->buffer.buffer;
    if (cap - len < n) {
        cap += (n < 0x800) ? 0x800 : n;
        d = ((char * (*)(char *, int))gsirealloc)(d, cap + 1);
        if (d == 0) {
            gpiSetErrorString(p, (s32)data_02110338);
            return 1;
        }
    }
    memcpy(d + len, s, n);
    d[(u32)(len + n)] = 0;
    b->buffer.size = cap;
    b->buffer.len += n;
    b->buffer.buffer = d;
    return 0;
}

void gpiAppendStringToBuffer(s32 p0, s32 p1, s32 p2) {
    s32 t0 = strlen((const char *)p2);
    gpiAppendStringToBufferLen((void *)p0, (GPIMessage *)p1, (const char *)p2, t0);
}

void gpiAppendIntToBuffer(void *p, void *buf, u32 v) {
    char tmp[16];
    OS_SPrintf(tmp, data_02110348, v);
    gpiAppendStringToBuffer((s32)p, (s32)buf, (s32)tmp);
}

#pragma thumb reset

