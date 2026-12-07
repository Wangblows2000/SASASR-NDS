// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021037a4[];
void func_0203f118(void *);
void func_02038344(void *);

typedef struct {
    void *vt;
    u8 pad4[0x10];
    void *obj;
    void *items[20];
} UnkStruct_0200b4a8;

UnkStruct_0200b4a8 *func_0200b4a8(UnkStruct_0200b4a8 *p) {
    s32 i;
    p->vt = data_021037a4;
    if (p->obj != NULL) {
        func_0203f118(p->obj);
    }
    for (i = 0; i < 20; i++) {
        if (p->items[i] != NULL) {
            func_0203f118(p->items[i]);
        }
    }
    func_02038344(p);
    return p;
}

#pragma thumb reset
