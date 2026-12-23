#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
} UnkCtx_0209023c;

/* Declared as bytes (not as the struct of w31/ctx43c.h): with the struct the
 * compiler schedules the zero store of idx ahead of the ctx load. */
extern u8 data_0212043c[];
#define CTX (*(UnkCtx_0209023c **)(data_0212043c + 0xc))

BOOL func_02090e28(void);
u32 func_020909ac(void);
s32 func_0207534c(u32, s32);
BOOL func_020a3588(u32, s32, s32 *);
s32 func_020a3480(u32, s32, void *);

BOOL func_0209023c(s32 id, void *out) {
    BOOL ret = FALSE;
    s32 idx = 0;
    if (CTX == 0 || !func_02090e28()) {
        return FALSE;
    }
    id = func_0207534c(func_020909ac(), id);
    if (id <= 0 || !func_020a3588(CTX->unk4, id, &idx)) {
        if (id <= 0 || idx == -1) {
            ret = FALSE;
        } else {
            s32 r = func_020a3480(CTX->unk4, idx, out);
            ret = FALSE;
            if (r == 0) {
                ret = TRUE;
            }
        }
    }
    return ret;
}

#pragma thumb reset
