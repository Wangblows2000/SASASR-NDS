/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiObjectMapNode_ctor();
extern u8 UiObject_vtable[];
s32 UiDrawListNode_ctor();
s32 UiUpdateListNode_ctor();
s32 UiObject_InitState();

s32 UiObject_ctor(u8 *p0) {
    UiObjectMapNode_ctor(((u8 *)p0 + 0x4));
    *(u32 *)p0 = (u32)UiObject_vtable;
    UiDrawListNode_ctor(((u8 *)p0 + 0x18));
    UiUpdateListNode_ctor(((u8 *)p0 + 0x24));
    UiObject_InitState(p0, 0);
    return (s32)p0;
}

#pragma thumb reset
