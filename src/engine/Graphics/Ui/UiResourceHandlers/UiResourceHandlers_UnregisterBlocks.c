// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkRec_020651f4 {
    u32 key;
    u32 size;
    u32 f8;
    u32 magic;
    u8 data[1];
};

struct UnkBuf_020651f4 {
    u8 *data;
    u32 size;
    u8 *Begin() const { return data; }
    u8 *End() const { return data + size; }
};

struct UnkVal_020651f4 {
    W20_VTABLE
};

struct UnkNode_020651f4 {
    u8 pad0[0x10];
    UnkVal_020651f4 *val;
};

struct UnkIter_020651f4 {
    UnkNode_020651f4 *node;
};

extern "C" void UiResourceHandlerMap_Find(UnkIter_020651f4 *, void *, UnkRec_020651f4 *);
extern "C" void UiResourceHandlerMap_End(UnkIter_020651f4 *, void *);
extern "C" void OS_Sleep(s32);

extern "C" void UiResourceHandlers_UnregisterBlocks(void *p, UnkBuf_020651f4 buf) {
    UnkRec_020651f4 *cur = (UnkRec_020651f4 *)buf.Begin();
    while (cur != (UnkRec_020651f4 *)buf.End()) {
        UnkIter_020651f4 it;
        UnkIter_020651f4 e;
        if (cur->magic != 0x44332211) {
            break;
        }
        UiResourceHandlerMap_Find(&it, p, cur);
        UiResourceHandlerMap_End(&e, p);
        if (it.node != e.node) {
            it.node->val->v04(cur->data, cur->f8);
        }
        cur = (UnkRec_020651f4 *)((u8 *)cur + cur->size);
        OS_Sleep(10);
    }
}

#pragma thumb reset
