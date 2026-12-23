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

extern u8 sSaveCardForceError;

BOOL SaveCard_ReadAsync(UnkStruct_02006570 *s, void *buf, u32 a, u32 size);
BOOL SaveCard_WriteAsync(UnkStruct_02006570 *s, void *buf, u32 id, u32 size);

static inline BOOL Start_02006570(UnkStruct_02006570 *s) {
    u8 tmp[4];
    if (s->ready == 0 || s->pending != 0) {
        return FALSE;
    }
    if (!SaveCard_ReadAsync(s, tmp, 0, 4)) {
        return FALSE;
    }
    while (s->pending != 0) {
    }
    return TRUE;
}

static inline u8 HasError_02006570(UnkStruct_02006570 *s) {
    if (sSaveCardForceError != 0) {
        return TRUE;
    }
    return s->error;
}

BOOL SaveCard_WriteSignatures(UnkStruct_02006570 *s) {
    u32 i;
    if (!Start_02006570(s)) {
        return FALSE;
    }
    for (i = 0; i < s->count; i++) {
        if (!SaveCard_WriteAsync(s, s->buf, s->ids[i], 0x10)) {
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
