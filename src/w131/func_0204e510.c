#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1300];
    s32 f1300;
    u32 f1304;
    u8 f1308;
    u8 pad1309[0xb];
    s32 f1314;
    u8 f1318[0xc];
    u8 f1324;
    u8 pad1325[7];
    s32 f132c;
    s32 f1330;
    u8 pad1334[4];
    s32 arr[1];
} UnkStruct_0204e510;

typedef struct {
    u8 pad0[0x3c];
    void *f3c;
} UnkMgr_0204e510;

extern u8 *data_027e0064;
extern UnkMgr_0204e510 *data_027e018c;
s32 func_0208f1e8(UnkStruct_0204e510 *);
void func_02015088(void *, u8, void *);
void func_02015dd8(void *);
void func_0204ea74(UnkStruct_0204e510 *, u8, s32);
void func_0208f368(void *);
BOOL func_02043784(void *);
void func_0204e688(UnkStruct_0204e510 *, u8, s32, s32, s32);
s32 func_0204ec54(UnkStruct_0204e510 *);

#pragma thumb on
void func_0204e510(UnkStruct_0204e510 *o) {
    if (o->f1324 != 0) {
        switch (func_0208f1e8(o)) {
        case 0:
            break;
        case 1:
        case 0xf:
            o->f1324 = 0;
            break;
        case 0xe:
            if (o->f1330 == 3 && o->f1308 < 0x18) {
                u8 *g = data_027e0064;
                u8 *p = g + 0x126;
                if (p != 0) {
                    func_02015088(g + 0x174, o->f1308, p + 0x48);
                    func_02015dd8(data_027e0064);
                }
            }
            o->f1324 = 0;
            break;
        }
    } else {
        switch (o->f1330) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            func_0204ea74(o, o->f1308, o->f1314);
            break;
        case 4:
            func_0208f368(o->f1318);
            if (func_02043784(data_027e018c->f3c)) {
                func_0204e688(o, o->f1308, o->f1314, o->arr[o->f1300], 6);
            }
            break;
        case 5:
            o->f132c = func_0204ec54(o);
            o->f1330 = 0;
            { u32 *pm = &o->f1304; s32 *pi = &o->f1300; *pm |= 1 << *pi; (*pi)++; }
            break;
        }
    }
}
#pragma thumb reset
