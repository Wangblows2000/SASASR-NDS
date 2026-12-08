#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x66]; u16 seq; } UnkStruct_020adbec;

BOOL func_020ad91c(UnkStruct_020adbec *, const u8 *, s32);
BOOL func_020ad97c(UnkStruct_020adbec *, const u8 *, s32);
BOOL func_020ad9ec(UnkStruct_020adbec *, const u8 *, s32);
BOOL func_020ada84(UnkStruct_020adbec *, const u8 *, s32);
BOOL func_020adb40(UnkStruct_020adbec *);
BOOL func_020adb74(UnkStruct_020adbec *, const u8 *, s32);
BOOL func_020adbbc(UnkStruct_020adbec *);

BOOL func_020adbec(UnkStruct_020adbec *o, s32 type, const u8 *data, s32 len) {
    o->seq++;
    if (type == 0) {
        if (!func_020ad91c(o, data, len)) return FALSE;
    } else if (type == 1) {
        if (!func_020ad97c(o, data, len)) return FALSE;
    } else if (type == 2) {
        if (!func_020ad9ec(o, data, len)) return FALSE;
    } else if (type == 3) {
        if (!func_020ada84(o, data, len)) return FALSE;
    } else if (type == 4) {
        if (!func_020adb40(o)) return FALSE;
    } else if (type == 5) {
        if (!func_020adb74(o, data, len)) return FALSE;
    } else if (type == 6) {
        if (!func_020adbbc(o)) return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
