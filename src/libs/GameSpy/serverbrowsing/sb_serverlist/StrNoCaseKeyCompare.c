#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x498];
    char key[0x208];
    s32 ascending;
} UnkCtx_020b352c;

typedef struct {
    u32 f0;
    UnkCtx_020b352c *ctx;
} UnkGlobal_020b352c;

extern UnkGlobal_020b352c SBOverrideMasterServer;
extern char data_021136a4[];
char *SBServerGetStringValue(void *c, const char *key, char *def);
s32 stricmp(const char *a, const char *b);
s32 PrevSortKeyCompare(void *a, void *b);

s32 StrNoCaseKeyCompare(void **pa, void **pb) {
    UnkCtx_020b352c *ctx;
    void *a;
    void *b;
    char *sa;
    s32 d;
    a = *pa;
    b = *pb;
    ctx = SBOverrideMasterServer.ctx;
    sa = SBServerGetStringValue(a, ctx->key, data_021136a4);
    d = stricmp(sa, SBServerGetStringValue(b, ctx->key, data_021136a4));
    if (d == 0) {
        return PrevSortKeyCompare(a, b);
    }
    if (SBOverrideMasterServer.ctx->ascending == 0) {
        d = -d;
    }
    return d;
}

#pragma thumb reset
