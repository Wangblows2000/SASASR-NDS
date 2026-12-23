#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    u32 fc;
    u8 pad10[0x31b8 - 0x10];
    u32 f31b8;
    volatile s32 f31bc;
    u32 f31c0;
} UnkStruct_02044088;

u32 DWC_GetLastErrorEx(u32 *a, u32 *b);
void DWC_ClearError(void);
void NetEventQueue_PushSimple(u32 q, s32 type);
u8 *NetEventQueue_New(u32 q, s32 type, s32 size);
void NetEventQueue_Push(u32 q, u8 *m);

BOOL WfcLink_PollError(UnkStruct_02044088 *o)
{
    u32 a;
    u32 b;
    u32 r = DWC_GetLastErrorEx(&a, &b);
    if (b != 0 && (o->f31bc == 0 || o->f31bc == 1)) {
        if (b == 1) {
            NetEventQueue_PushSimple(o->fc, 5);
        } else {
            u8 *m = NetEventQueue_New(o->fc, 13, 8);
            *(u32 *)(m + 0xc) = a;
            *(u32 *)(m + 0x10) = b;
            NetEventQueue_Push(o->fc, m);
        }
        o->f31b8 = r;
        o->f31bc = b;
        o->f31c0 = b;
    }
    DWC_ClearError();
    if (o->f31bc != 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
