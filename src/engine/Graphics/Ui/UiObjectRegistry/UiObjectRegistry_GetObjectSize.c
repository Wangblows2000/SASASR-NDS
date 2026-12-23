// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkSub_02063fe8 {
    u8 pad0[0x1c];
    u32 f1c;
    u32 *f20;
};

struct UnkDef_02063fe8 {
    u32 f0;
    u32 type;
    UnkSub_02063fe8 *f8;
};

extern "C" UnkDef_02063fe8 *UiObjectDefList_FindDef(u8 *tbl, u32 key);

extern "C" u32 UiObjectRegistry_GetObjectSize(void *a, u32 key, u8 *res) {
    u32 total;
    u32 i;
    UnkDef_02063fe8 *d;
    i = 0;
    total = 0;
    d = UiObjectDefList_FindDef(res + 0x2b4, key);
    if (d != NULL) {
        if (d->type == 0x504f5247) {
            UnkSub_02063fe8 *s;
            total += 0x158;
            s = d->f8;
            for (; i < s->f1c; i++) {
                total += UiObjectRegistry_GetObjectSize(a, s->f20[i], res);
            }
        }
        if (d->type == 0x52545854) {
            total += 0x194;
        }
        if (d->type == 0x54584554) {
            total += 0x3cc;
        }
        if (d->type == 0x53494353) {
            total += 0x120;
        }
        if (d->type == 0x4247534d) {
            total += 0x120;
        }
        if (d->type == 0x54524150) {
            total += 0x18c;
        }
        if (d->type == 0x44524f47) {
            total += 0x158;
        }
        if (d->type == 0x504c4548) {
            total += 0x120;
        }
        if (d->type == 0x52544e50) {
            total += 0x160;
        }
    }
    return total;
}

#pragma thumb reset
