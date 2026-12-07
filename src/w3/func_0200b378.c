// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

void func_0203d2ec(void *);

typedef struct {
    u8 pad0[7];
    u8 active;
    u8 pad8[0x24];
    void *items[4];
} UnkStruct_0200b378;

void func_0200b378(UnkStruct_0200b378 *p) {
    s32 i;
    if (p->active) {
        for (i = 0; i < 4; i++) {
            if (p->items[i] != NULL) {
                func_0203d2ec(p->items[i]);
            }
        }
    }
}

#pragma thumb reset
