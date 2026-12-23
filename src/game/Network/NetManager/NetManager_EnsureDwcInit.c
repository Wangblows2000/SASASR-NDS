#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x2c];
    u8 ok;
    u8 done;
} UnkStruct_02042bb4;

extern u8 data_02108134;
void NetManager_DwcAlloc(void);
void NetManager_DwcFree(void);
s32 DWC_InitForProduction(void *a, u32 tag, void (*f0)(void), void (*f1)(void));
void NetManager_InitDwc(UnkStruct_02042bb4 *p);

static inline void Try(UnkStruct_02042bb4 *p) {
    if (!p->done) {
        if (DWC_InitForProduction(&data_02108134, 0x43533350, NetManager_DwcAlloc, NetManager_DwcFree) == 3) {
            p->ok = 1;
        }
        p->done = 1;
    }
}

u8 NetManager_EnsureDwcInit(UnkStruct_02042bb4 *p) {
    Try(p);
    if (!p->done) {
        Try(p);
        if (!p->done) {
            Try(p);
            if (!p->done) {
                Try(p);
                NetManager_InitDwc(p);
            }
        }
    }
    return p->ok;
}

#pragma thumb reset
