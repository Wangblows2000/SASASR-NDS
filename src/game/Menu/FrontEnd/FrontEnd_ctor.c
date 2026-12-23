#include <nitro/types.h>

typedef struct {
    s32 f0;
    u8 cb[8];
} UnkSlot_0204a19c;

typedef struct {
    u8 id;
    u8 pad1[3];
    void *bufs[2];
} UnkChan_0204a19c;

typedef struct {
    s32 f0;
    u8 pad4[0x784 - 4];
    u8 f784;
    u8 pad785[3];
    u32 f788;
    u8 pad78c;
    u8 f78d;
    u8 pad78e[7];
    u8 f795;
    u8 pad796[2];
    s32 f798;
    UnkSlot_0204a19c a[16];
    UnkSlot_0204a19c b[16];
    s32 f91c;
    UnkChan_0204a19c ch[4];
} UnkStruct_0204a19c;

extern void *data_027e018c;
extern u8 kScriptNil[];

void __cxa_vec_ctor(void *arr, s32 n, s32 size, void (*ctor)(void *), void (*dtor)(void *));
void FrontEndEvent_ctor(void *);
void FrontEndEvent_dtor(void *);
void *_Znam(u32 size);
void MI_CpuFill8(void *dst, u8 val, u32 n);
void *NetManager_GetSession(void *);
void NetSession_SetPlayerDataCallback(void *, u32 ch, void *arg, void (*cb)(void));
void NetSession_SetMessageCallback(void *, s32 arg, void (*cb)(void));
void FrontEnd_OnPlayerDataReceived(void);
void FrontEnd_OnNetMessage(void);
void ScriptVariant_Assign(void *dst, void *src);

#pragma thumb on

UnkStruct_0204a19c *FrontEnd_ctor(UnkStruct_0204a19c *o) {
    u32 i;
    s32 j;
    s32 k;

    __cxa_vec_ctor(o->a, 16, sizeof(UnkSlot_0204a19c), FrontEndEvent_ctor, FrontEndEvent_dtor);
    __cxa_vec_ctor(o->b, 16, sizeof(UnkSlot_0204a19c), FrontEndEvent_ctor, FrontEndEvent_dtor);
    o->f91c = 1;
    for (i = 0; i < 4; i++) {
        o->ch[i].id = i;
        o->ch[i].bufs[0] = NULL;
        for (k = 1; k < 2; k++) {
            o->ch[i].bufs[k] = _Znam(0x18);
            MI_CpuFill8(o->ch[i].bufs[k], 0, 4);
        }
        NetSession_SetPlayerDataCallback(NetManager_GetSession(data_027e018c), i, &o->ch[i], FrontEnd_OnPlayerDataReceived);
    }
    o->f0 = 0;
    o->f784 = 1;
    o->f78d = 0;
    o->f798 = 0;
    for (j = 0; j < 16; j++) {
        /* the u32 cast keeps the two slot addresses from being shared */
        o->a[(u32)j].f0 = 0;
        ScriptVariant_Assign(o->a[j].cb, kScriptNil);
        o->b[j].f0 = 0;
        ScriptVariant_Assign(o->b[j].cb, kScriptNil);
    }
    NetSession_SetMessageCallback(NetManager_GetSession(data_027e018c), 0, FrontEnd_OnNetMessage);
    o->f788 = *(u32 *)0x02fffc3c;
    o->f795 = 1;
    return o;
}

#pragma thumb reset
