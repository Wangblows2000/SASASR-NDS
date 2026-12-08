// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkList_02065cc8 {
    void *head;
    void *tail;
    u32 count;
};

struct UnkStruct_02065cc8 {
    u8 pad0[0x14];
    UnkList_02065cc8 lists[2];
};

extern "C" void func_02065ce8(UnkStruct_02065cc8 *);
extern "C" void func_02065cf4(UnkList_02065cc8 *);

extern "C" UnkStruct_02065cc8 *func_02065cc8(UnkStruct_02065cc8 *p) {
    UnkList_02065cc8 *l;
    func_02065ce8(p);
    l = p->lists;
    do {
        func_02065cf4(l);
        l++;
    } while (l < p->lists + 2);
    return p;
}

#pragma thumb reset
