// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkHandler_02065868 {
    void *vt;
};

struct UnkIter_02065868 {
    void *node;
};

struct UnkMap_02065868 {
    u32 f0;
};

extern UnkMap_02065868 data_02118c50;
extern u8 data_0210ac44[];
extern u8 data_0210ac7c[];
extern u8 data_0210ac60[];
extern u8 data_0210ac28[];
extern u8 data_0210ac98[];
extern u8 data_0210af68[];

extern "C" void func_02037fe0(s32);
extern "C" void func_02037ff8(void);
extern "C" void *func_02038328(u32 size);
extern "C" void func_02065a40(UnkIter_02065868 *out, UnkMap_02065868 *m, const u32 *key);
extern "C" void func_02065a70(UnkIter_02065868 *out, UnkMap_02065868 *m);
extern "C" UnkHandler_02065868 **func_02065a78(UnkMap_02065868 *m, const u32 *key);

#pragma always_inline on
static inline void Reg_02065868(UnkMap_02065868 *m, u32 key, void *vt) {
    UnkIter_02065868 it;
    UnkIter_02065868 end;
    u32 k = key;
    func_02037fe0(0);
    func_02065a40(&it, m, &k);
    func_02065a70(&end, m);
    if (it.node == end.node) {
        UnkHandler_02065868 *h = (UnkHandler_02065868 *)func_02038328(4);
        if (h != 0) {
            h->vt = vt;
        }
        *func_02065a78(&data_02118c50, &k) = h;
    }
    func_02037ff8();
}

extern "C" void func_02065868(u8 *done) {
    UnkMap_02065868 *m = &data_02118c50;
    if (*done != 0) {
        return;
    }
    func_02037fe0(0);
    Reg_02065868(m, 0x4d52464b, data_0210ac44);
    Reg_02065868(m, 0x454e4353, data_0210ac7c);
    Reg_02065868(m, 0x534a424f, data_0210ac60);
    Reg_02065868(m, 0x544e4f46, data_0210ac28);
    Reg_02065868(m, 0x54584554, data_0210ac98);
    Reg_02065868(m, 0x58455450, data_0210af68);
    func_02037ff8();
    *done = 1;
}

#pragma thumb reset
