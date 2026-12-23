// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w18/vobj.h>

#pragma thumb on

/* slot index: octal-ish name vAB = slot A*8+B */
struct UnkStruct_0205a5c0 {
    W18_VTABLE
    u8 pad4[0x94 - 4];
    u8 f94[0x164 - 0x94];
    u8 f164;
};

extern "C" {

extern u8 iSAL1_Streamer_DS_vtable[];

void iSAL1_Streamer_ctor(UnkStruct_0205a5c0 *p, u32 a, u32 b);
void AudioFile_ctor(void *p);

UnkStruct_0205a5c0 *iSAL1_Streamer_DS_ctor(UnkStruct_0205a5c0 *p, u32 a, u32 b, u8 c) {
    iSAL1_Streamer_ctor(p, a, b);
    *(void **)p = iSAL1_Streamer_DS_vtable;
    AudioFile_ctor(p->f94);
    p->v26();
    p->f164 = c;
    return p;
}

}

#pragma thumb reset
