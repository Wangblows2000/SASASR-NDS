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

extern u8 data_02109d7c[];

void func_020598a0(UnkStruct_0205a5c0 *p, u32 a, u32 b);
void func_02056e54(void *p);

UnkStruct_0205a5c0 *func_0205a5c0(UnkStruct_0205a5c0 *p, u32 a, u32 b, u8 c) {
    func_020598a0(p, a, b);
    *(void **)p = data_02109d7c;
    func_02056e54(p->f94);
    p->v26();
    p->f164 = c;
    return p;
}

}

#pragma thumb reset
