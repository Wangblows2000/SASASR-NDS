#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02006570 {
    u8 unk0[0x20c];
    u8 ready;
    volatile u8 pending;
    u8 error;
    u8 unk20F;
    u8 buf[0x114];
    u32 ids[3];
    u32 count;
} UnkStruct_02006570;

extern u8 data_021145d0;

BOOL func_0200626c(UnkStruct_02006570 *s, void *buf, u32 a, u32 size);
BOOL func_02006150(UnkStruct_02006570 *s, void *buf, u32 id, u32 size);

static inline BOOL Start_02006570(UnkStruct_02006570 *s) {
    u8 tmp[4];
    if (s->ready == 0 || s->pending != 0) {
        return FALSE;
    }
    if (!func_0200626c(s, tmp, 0, 4)) {
        return FALSE;
    }
    while (s->pending != 0) {
    }
    return TRUE;
}

static inline u8 HasError_02006570(UnkStruct_02006570 *s) {
    if (data_021145d0 != 0) {
        return TRUE;
    }
    return s->error;
}

BOOL func_02006570(UnkStruct_02006570 *s) {
    u32 i;
    if (!Start_02006570(s)) {
        return FALSE;
    }
    for (i = 0; i < s->count; i++) {
        if (!func_02006150(s, s->buf, s->ids[i], 0x10)) {
            return FALSE;
        }
        while (s->pending != 0) {
        }
        if (HasError_02006570(s)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
