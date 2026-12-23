#include <nitro/types.h>

typedef struct {
    s32 f0;
    u16 f4;
    s32 f8;
    u8 fc[0x20c - 0xc];
    u8 f20c;
    u8 f20d;
    u8 f20e;
    u8 f20f;
    u8 f210[0x10];
    u8 pad220[0x324 - 0x220];
    s32 f324[3];
    u32 f330;
} Obj_0200640c;

extern u8 sSaveCardForceError;
extern u8 sSignatureBuffer[];

BOOL SaveCard_ReadAsync(Obj_0200640c *, void *, s32, s32);
BOOL SaveCard_WriteAsync(Obj_0200640c *, void *, s32, s32);

#pragma thumb on

static inline BOOL Sync_0200640c(Obj_0200640c *o)
{
    u32 buf;

    if (o->f20c == 0 || o->f20d != 0) {
        return FALSE;
    }
    if (!SaveCard_ReadAsync(o, &buf, 0, 4)) {
        return FALSE;
    }
    while (*(volatile u8 *)&o->f20d != 0) {
    }
    return TRUE;
}

static inline BOOL Check_0200640c(Obj_0200640c *o)
{
    if (sSaveCardForceError) {
        return TRUE;
    }
    return o->f20e;
}

BOOL SaveCard_CheckSignatures(Obj_0200640c *o)
{
    u32 match = 0;
    u32 miss = 0;
    u32 i;
    u8 j;
    u32 pct;

    if (!Sync_0200640c(o)) {
        return FALSE;
    }
    for (i = 0; i < o->f330; i++) {
        if (!SaveCard_ReadAsync(o, sSignatureBuffer, o->f324[i], 0x10)) {
            return FALSE;
        }
        while (*(volatile u8 *)&o->f20d != 0) {
        }
        if (Check_0200640c(o)) {
            return FALSE;
        }
        for (j = 0; j < 0x10; j++) {
            if (sSignatureBuffer[j] == o->f210[j]) {
                match++;
            } else {
                miss++;
            }
        }
    }
    pct = (match * 100) / (o->f330 * 16);
    if (miss != 0) {
        for (i = 0; i < o->f330; i++) {
            if (!SaveCard_WriteAsync(o, o->f210, o->f324[i], 0x10)) {
                return FALSE;
            }
            while (*(volatile u8 *)&o->f20d != 0) {
            }
            if (Check_0200640c(o)) {
                return FALSE;
            }
        }
    }
    if (pct > 50) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
