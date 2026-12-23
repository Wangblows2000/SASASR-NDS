// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct UnkRec_020651f4 UnkRec_020651f4;

struct UnkRec_020651f4 {
    u32 key;
    u32 size;
    u32 f8;
    u32 magic;
    u8 data[1];
};

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#define W20_V8(a) virtual s32 v##a##0(...); virtual s32 v##a##1(...); virtual s32 v##a##2(...); virtual s32 v##a##3(...); \
    virtual s32 v##a##4(...); virtual s32 v##a##5(...); virtual s32 v##a##6(...); virtual s32 v##a##7(...);
#define W20_VTABLE \
    W20_V8(0) W20_V8(1) W20_V8(2) W20_V8(3) W20_V8(4) W20_V8(5) W20_V8(6) W20_V8(7)

struct W20Obj {
    W20_VTABLE
    u8 pad4[0x20];
    W20Node node;      /* +0x24 */
    u8 f30[0xb];       /* +0x30 */
    u8 f3b;
    s32 f3c;
    s32 f40;
    u8 pad44[0xa];
    u16 f4e;
    u8 pad50[8];
    u32 f58;
    s32 f5c;
    s32 f60;
    s32 f64;
    s32 f68;
    u8 pad6c[0xc2 - 0x6c];
    u16 fc2;
    u8 padc4[4];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;         /* +0xce */
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 fcf : 8;        /* +0xcf */
    u8 padd0[4];
    void *fd4;
    struct W20Obj *fd8;
    u8 paddc[4];
    struct W20Obj *fe0;
    u8 pade4[4];
    u8 *fe8;
    u8 padec[0xc];
    u8 ff8[4];
    u8 padfc[0x148 - 0xfc];
    s32 f148;
    s32 f14c;
};

#pragma thumb on

struct UnkBuf_020651f4 {
    u8 *data;
    u32 size;
    u8 *Begin() const { return data; }
    u8 *End() const { return data + size; }
};

struct UnkVal_020651f4 {
    W20_VTABLE
};

struct UnkNode_020651f4_UiResourceHandlers_UnregisterBlocks {
    u8 pad0[0x10];
    UnkVal_020651f4 *val;
};

struct UnkIter_020651f4_UiResourceHandlers_UnregisterBlocks {
    UnkNode_020651f4_UiResourceHandlers_UnregisterBlocks *node;
};

extern "C" void UiResourceHandlers_UnregisterBlocks(void *p, UnkBuf_020651f4 buf) {
    UnkRec_020651f4 *cur = (UnkRec_020651f4 *)buf.Begin();
    while (cur != (UnkRec_020651f4 *)buf.End()) {
        UnkIter_020651f4_UiResourceHandlers_UnregisterBlocks it;
        UnkIter_020651f4_UiResourceHandlers_UnregisterBlocks e;
        if (cur->magic != 0x44332211) {
            break;
        }
        UiResourceHandlerMap_Find((UnkIter_02065168 *)&it, p, (const u32 *)cur);
        ((void (*)(UnkIter_020651f4_UiResourceHandlers_UnregisterBlocks *, void *))UiResourceHandlerMap_End)(&e, p);
        if (it.node != e.node) {
            it.node->val->v04(cur->data, cur->f8);
        }
        cur = (UnkRec_020651f4 *)((u8 *)cur + cur->size);
        OS_Sleep(10);
    }
}

#pragma thumb reset
