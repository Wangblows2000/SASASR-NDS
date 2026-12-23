#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; void *f8; } UnkEnt_0204a2fc;
typedef struct {
    u8 pad[0x79c];
    u8 arr0[0x10][0xc];
    u8 arr1[0x10][0xc];
    u8 pad91c[4];
    UnkEnt_0204a2fc ents[4];
} UnkStruct_0204a2fc;
extern void *data_027e018c;
void _ZdaPv(void *);
void *NetManager_GetSession(void *);
void NetSession_ReplacePlayerDataCallback(void *, UnkEnt_0204a2fc *, s32, s32);
void FrontEndEvent_dtor(void *);
void __cxa_vec_cleanup(void *, u32, u32, void (*)(void *));
UnkStruct_0204a2fc *FrontEnd_dtor(UnkStruct_0204a2fc *o) {
    u32 i;
    for (i = 0; i < 4; i++) {
        _ZdaPv(o->ents[i].f8);
        NetSession_ReplacePlayerDataCallback(NetManager_GetSession(data_027e018c), &o->ents[i], 0, 0);
    }
    __cxa_vec_cleanup(o->arr1, 0x10, 0xc, FrontEndEvent_dtor);
    __cxa_vec_cleanup(o->arr0, 0x10, 0xc, FrontEndEvent_dtor);
    return o;
}
#pragma thumb reset
