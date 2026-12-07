// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02103768[];
void func_0203f118(void *);
void func_02038344(void *);

typedef struct {
    void *vt;
    u8 pad[0x28];
    void *items[4];
} UnkStruct_0200b194;

UnkStruct_0200b194 *func_0200b194(UnkStruct_0200b194 *p) {
    s32 i;
    p->vt = data_02103768;
    for (i = 0; i < 4; i++) {
        if (p->items[i] != NULL) {
            func_0203f118(p->items[i]);
        }
    }
    *(vu16 *)0x04000050 = 0;
    func_02038344(p);
    return p;
}

#pragma thumb reset
