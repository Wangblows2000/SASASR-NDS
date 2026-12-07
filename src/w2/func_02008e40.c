// cc: dsi/1.1 (does not match 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

extern "C" {
extern u8 data_021031d8[];
extern u32 data_02115168;
void func_0203b214(u32 a);
}

struct UnkSub_02008e40 {
    void *f0;
    void *f4;
    void Init(void *p) {
        f0 = data_021031d8;
        f4 = p;
    }
};

struct UnkStruct_02008e40 {
    u32 f0;
    u8 f4;
    u8 f5;
    u32 f8;
    u32 fc;
    u8 f10;
    UnkSub_02008e40 sub;
    u8 buf[4];
};

#pragma thumb on
extern "C" UnkStruct_02008e40 *func_02008e40(UnkStruct_02008e40 *s) {
    UnkSub_02008e40 *sub;
    s->f0 = 0;
    sub = &s->sub;
    s->f4 = 0;
    s->f5 = 0;
    s->f8 = 0;
    s->fc = 0;
    s->f10 = 0;
    sub->Init(s->buf);
    func_0203b214(data_02115168);
    return s;
}
#pragma thumb reset
