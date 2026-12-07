// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

void func_0203d2ec(void *);

typedef struct {
    u8 pad0[7];
    u8 active;
    u8 pad8[0x10];
    void *obj;
    void *items[8];
} UnkStruct_0200bad0;

void func_0200bad0(UnkStruct_0200bad0 *p) {
    s32 i;
    if (p->active) {
        if (p->obj != NULL) {
            func_0203d2ec(p->obj);
        }
        for (i = 0; i < 8; i++) {
            func_0203d2ec(p->items[i]);
        }
    }
}

#pragma thumb reset
