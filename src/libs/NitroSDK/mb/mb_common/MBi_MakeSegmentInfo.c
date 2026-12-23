#include <nitro/types.h>
typedef struct { u32 addr; u32 size; } UnkStruct_020d2690_Rgn;
typedef struct { u32 a; u32 b; u32 size; u32 flags; } UnkStruct_020d2690_Out;
void OS_Terminate(void);
#pragma thumb on
static inline void Check(const UnkStruct_020d2690_Rgn *r, BOOL *err, BOOL *flag) {
    u32 size = r->size;
    u32 a = r->addr;
    u32 end = a + size;
    if (a >= 0x2000000 && a < 0x23fe800) {
        if (end > 0x2300000) {
            if (end < 0x23fe800 && size <= 0x40000)
                *flag = TRUE;
            else
                *err = TRUE;
        }
    } else if (a >= 0x37f8000 && a < 0x380f000) {
        if (end <= 0x380f000)
            *flag = TRUE;
        else
            *err = TRUE;
    } else {
        *err = TRUE;
    }
}
void MBi_MakeSegmentInfo(const u8 *obj, const u32 *type, UnkStruct_020d2690_Out *out, u32 *pos) {
    switch (*type) {
    case 0: {
        const UnkStruct_020d2690_Rgn *r = (const UnkStruct_020d2690_Rgn *)(obj + 0x28);
        u32 a = r->addr;
        if (a >= 0x2000000 && a < 0x22c0000 && a + r->size <= 0x22c0000) {
            out->size = r->size;
            out->b = a;
            out->a = a;
            out->flags &= ~1;
        } else {
            OS_Terminate();
        }
        break;
    }
    case 1: {
        const UnkStruct_020d2690_Rgn *r = (const UnkStruct_020d2690_Rgn *)(obj + 0x38);
        BOOL err = FALSE;
        BOOL flag = FALSE;
        Check(r, &err, &flag);
        if (err == TRUE)
            OS_Terminate();
        {
            u32 size = r->size;
            u32 a = r->addr;
            out->size = size;
            out->b = a;
            if (!flag) {
                out->a = a;
            } else {
                out->a = *pos;
                *pos += size;
            }
        }
        out->flags = (out->flags & ~1) | 1;
        break;
    }
    case 2:
        out->size = 0x160;
        out->b = 0x27ffe00;
        out->a = 0x27ffe00;
        out->flags &= ~1;
        break;
    }
}
#pragma thumb reset
