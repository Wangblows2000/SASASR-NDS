// flags: -O2,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    s32 initialized;
    u8 pad4[4];
    void *buf;
} UnkStrmMgr_020c8150;

typedef struct {
    u8 pad0[0x64];
    u8 file[0xb4];
    u32 active : 1;
    u8 pad11c[0xc];
    u32 f128;
    u8 f12c;
    u8 pad12d[7];
    u32 f134;
    u32 f138;
    u8 pad13c[0x14];
    s32 id;
    u8 pad154[0x28];
} UnkStrm_020c8150;

extern UnkStrmMgr_020c8150 data_02126e34;
extern u8 data_02126e40[];
extern u8 data_02126e4c[];
extern u8 data_02126e64[8][0x30];
extern u8 data_02127000[];
extern UnkStrm_020c8150 data_02127200[4];
extern u8 data_021277f0[];

void func_020c8254(s32 a);
void func_020c01fc(void *list, u32 ofs);
void func_020c0224(void *list, void *obj);
void func_020d72a0(void *mutex);
void func_020cb280(void *file);
void func_020c6cbc(UnkStrm_020c8150 *s);
void func_020c8900(void *a, s32 b);

#pragma thumb on
void func_020c8150(s32 a0, s32 a1)
{
    s32 j;
    s32 i;

    if (data_02126e34.initialized) {
        func_020c8254(a1);
        return;
    }
    data_02126e34.initialized = 1;
    func_020c01fc(data_02126e40, 0);
    for (j = 0; j < 8; j++) {
        func_020c0224(data_02126e40, data_02126e64[j]);
    }
    func_020d72a0(data_02126e4c);
    data_02126e34.buf = data_02127000;
    for (i = 0; i < 4; i++) {
        UnkStrm_020c8150 *s = &data_02127200[i];
        s->active = 0;
        func_020cb280(s->file);
        func_020c6cbc(s);
        s->id = i;
        s->f12c = 0;
        s->f134 = 0;
        s->f138 = 0;
        s->f128 = 0;
    }
    func_020c8254(a1);
    func_020c8900(data_021277f0, a0);
}
#pragma thumb reset
