#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u8 *f8; } UnkEnt_0204a638;
typedef struct {
    u8 pad[0x920];
    UnkEnt_0204a638 ents[4];
} UnkStruct_0204a638;
extern void *data_027e018c;
void *func_02043154(void *);
u32 func_02041f94(void *);
BOOL func_02041f6c(void *, u32);
static inline u8 *GetBuf_0204a638(UnkStruct_0204a638 *o, u32 i) {
    return i < 4 ? o->ents[i].f8 : NULL;
}
static inline s32 GetVal_0204a638(UnkStruct_0204a638 *o, u32 i) {
    if (func_02041f6c(func_02043154(data_027e018c), i)) {
        u8 *p = GetBuf_0204a638(o, i); return p[i] & 0x7f;
    }
    return 0;
}
BOOL func_0204a638(UnkStruct_0204a638 *o) {
    u32 me;
    s32 mine;
    s32 cnt;
    u32 i;
    me = func_02041f94(func_02043154(data_027e018c));
    mine = GetVal_0204a638(o, me);
    cnt = 0;
    for (i = 0; i < 4; i++) {
        if (i != me && func_02041f6c(func_02043154(data_027e018c), i)) {
            if (GetVal_0204a638(o, i) < mine) {
                return FALSE;
            }
            cnt++;
        }
    }
    return cnt > 0;
}
#pragma thumb reset
