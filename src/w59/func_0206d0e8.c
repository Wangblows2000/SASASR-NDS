// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkStr_0206d0e8;
struct UnkVal_0206d0e8 {
    u32 v;
    u32 type;
};
struct UnkPair_0206d0e8 {
    UnkVal_0206d0e8 key;
    UnkVal_0206d0e8 val;
};
struct UnkNode_0206d0e8 {
    u8 pad0[0x10];
    UnkVal_0206d0e8 key;
    UnkVal_0206d0e8 val;
};
struct UnkTable_0206d0e8 {
    s32 count;
    u8 f4[4];
    UnkPair_0206d0e8 *arr;
    u16 fc;
};
struct UnkHandle_0206d0e8 {
    UnkTable_0206d0e8 *t;
};
struct UnkHandler_0206d0e8 {
    void ToString(UnkStr_0206d0e8 *out, UnkHandle_0206d0e8 h);
};
extern char data_0210c01c[];
extern char data_0210c010[];
extern char data_0210c024[];
extern char data_0210c014[];
extern "C" void func_0206ca10(UnkStr_0206d0e8 *out, const char *s);
extern "C" void func_0206a738(UnkStr_0206d0e8 *out, UnkVal_0206d0e8 *v);
extern "C" UnkNode_0206d0e8 *func_0206d7b4(void *p);
extern "C" UnkNode_0206d0e8 *func_0206d7c8(UnkNode_0206d0e8 *n);
#pragma thumb on
extern "C" void func_0206d0e8(UnkHandler_0206d0e8 *self, UnkStr_0206d0e8 *out, UnkHandle_0206d0e8 h) {
    UnkTable_0206d0e8 *volatile t = h.t;
    func_0206ca10(out, data_0210c01c);
    if (t->fc != 0xffff) {
        UnkNode_0206d0e8 *n = func_0206d7b4(t->f4);
        if (n != 0) {
            do {
                func_0206a738(out, &n->key);
                func_0206ca10(out, data_0210c024);
                func_0206a738(out, &n->val);
                n = func_0206d7c8(n);
                if (n != 0) {
                    func_0206ca10(out, data_0210c010);
                }
            } while (n != 0);
        }
    } else {
        UnkTable_0206d0e8 *tt = t;
        UnkPair_0206d0e8 *arr = tt->arr;
        s32 i = 0;
        if (tt->count > 0) {
            do {
                if (i != 0) {
                    func_0206ca10(out, data_0210c010);
                }
                func_0206a738(out, &arr[i].key);
                func_0206ca10(out, data_0210c024);
                func_0206a738(out, &arr[i].val);
                i++;
            } while (i < t->count);
        }
    }
    func_0206ca10(out, data_0210c014);
}
#pragma thumb reset
