// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 *data_021151c4;
extern u8 *data_02114d7c;
extern u8 data_027e006c[];
extern s32 data_02114998;
extern s32 data_021149ac;

typedef struct UnkObj_0200c7a4 {
    void (**vt)();
} UnkObj_0200c7a4;

typedef struct {
    u32 f0;
    u32 timer;
} UnkStruct_0200c7a4;

void func_0203c2a8(void *, s32, s32, s32);
void func_0201fecc(void *, s32);
void func_020078fc(void *, s32);
UnkObj_0200c7a4 *func_0205e478(void);
void func_02016cdc(s32);

void func_0200c7a4(UnkStruct_0200c7a4 *p, s32 flag) {
    if (flag == 0) {
        if (p->timer == 60) {
            func_0203c2a8(data_021151c4, 0x7fff, 0x1f, 0x119a);
            data_021151c4[0x12] = 1;
        } else if (p->timer < 60) {
            UnkObj_0200c7a4 *o = (UnkObj_0200c7a4 *)data_021151c4;
            o->vt[2](o, 1, 0);
        }
        if (--p->timer == 0) {
            UnkObj_0200c7a4 *o;
            func_0201fecc(data_02114d7c, 0);
            func_020078fc(*(void **)(*(u8 **)data_027e006c + 0x4c), 1);
            o = func_0205e478();
            o->vt[0x64 / 4](o, 2);
            func_02016cdc(2);
            data_02114998 = 6;
            data_021149ac = 0;
        }
    }
}

#pragma thumb reset
