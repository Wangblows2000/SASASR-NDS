// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkRec_02065180 {
    u32 key;
    u32 size;
    u32 f8;
    u32 magic;
    u8 data[1];
};

struct UnkBuf_02065180 {
    u8 *data;
    u32 size;
    u8 *Begin() const { return data; }
    u8 *End() const { return data + size; }
};

struct UnkOut_02065180 {
    UnkRec_02065180 *rec;
};

struct UnkVal_02065180 {
    W20_VTABLE
};

struct UnkNode_02065180 {
    u8 pad0[0x10];
    UnkVal_02065180 *val;
};

struct UnkIter_02065180 {
    UnkNode_02065180 *node;
};

extern "C" void UiResourceHandlerMap_Find(UnkIter_02065180 *, void *, UnkRec_02065180 *);
extern "C" void UiResourceHandlerMap_End(UnkIter_02065180 *, void *);
extern "C" void OS_Sleep(s32);

extern "C" void UiResourceHandlers_RegisterBlocks(void *p, UnkBuf_02065180 buf, UnkOut_02065180 o) {
    UnkRec_02065180 *cur = (UnkRec_02065180 *)buf.Begin();
    UnkRec_02065180 *out = o.rec;
    while (cur != (UnkRec_02065180 *)buf.End()) {
        UnkIter_02065180 it;
        UnkIter_02065180 e;
        u8 *od;
        if (cur->magic != 0x44332211) {
            break;
        }
        od = out->data;
        UiResourceHandlerMap_Find(&it, p, cur);
        UiResourceHandlerMap_End(&e, p);
        if (it.node != e.node) {
            it.node->val->v02(cur->data, od + 4);
            it.node->val->v03(cur->data, cur->f8);
        }
        cur = (UnkRec_02065180 *)((u8 *)cur + cur->size);
        out = (UnkRec_02065180 *)((u8 *)out + out->size);
        OS_Sleep(10);
    }
}

#pragma thumb reset
