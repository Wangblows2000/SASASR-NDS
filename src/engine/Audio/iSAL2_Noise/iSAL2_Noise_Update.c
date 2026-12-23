// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w18/vobj.h>

#pragma thumb on

struct UnkStruct_0205b90c {
    W18_VTABLE
    u8 pad4[0x7c - 4];
    s32 f7c;
    u32 f80;
    u32 f84;
    u8 pad88[0xa9 - 0x88];
    u8 fa9;
};

extern "C" {

void iSAL1_PlaybackItem_Update(UnkStruct_0205b90c *p, u32 dt);

s32 iSAL2_Noise_Update(UnkStruct_0205b90c *p, u32 dt) {
    iSAL1_PlaybackItem_Update(p, dt);
    if (p->f7c == 1 && p->fa9) {
        p->f84 += dt;
        if (p->f84 >= p->f80) {
            p->v26();
            p->f84 = 0;
        }
    }
    return 1;
}

}

#pragma thumb reset
