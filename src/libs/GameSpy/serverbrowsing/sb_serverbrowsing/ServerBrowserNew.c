#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x4c];
    u8 f4c[0x7e0];
    u32 f82c;
    u32 pad830[2];
    u32 f838;
    u32 f83c;
} UnkStruct_020b300c;

extern s32 __GSIACResult;
void *gsimalloc(u32 size);
void SBServerListInit(void *p, u32 a, u32 b, u32 c, u32 d, s32 flag, void *cb, void *arg);
void SBQueryEngineInit(void *c, u32 a, u32 b, s32 flag, void *cb, void *arg);
void ListCallback(void);
void EngineCallback(void);

UnkStruct_020b300c *ServerBrowserNew(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 flag, u32 g, u32 h) {
    UnkStruct_020b300c *p;
    if (flag == 0 && __GSIACResult != 1) {
        return 0;
    }
    p = gsimalloc(sizeof(UnkStruct_020b300c));
    if (p == 0) {
        return 0;
    }
    p->f838 = g;
    p->f83c = h;
    p->f82c = 0;
    SBServerListInit(p->f4c, a, b, c, d, flag, ListCallback, p);
    SBQueryEngineInit(p, e, f, flag, EngineCallback, p);
    return p;
}

#pragma thumb reset
