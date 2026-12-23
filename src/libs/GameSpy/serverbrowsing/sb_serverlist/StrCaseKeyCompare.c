#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x498];
    char key[0x208];
    s32 ascending;
} UnkCtx_020b34d4;

typedef struct {
    u32 f0;
    UnkCtx_020b34d4 *ctx;
} UnkGlobal_020b34d4;

extern UnkGlobal_020b34d4 SBOverrideMasterServer;
extern char data_021136a4[];
char *SBServerGetStringValue(void *c, const char *key, char *def);
s32 strcmp(const char *a, const char *b);
s32 PrevSortKeyCompare(void *a, void *b);

s32 StrCaseKeyCompare(void **pa, void **pb) {
    UnkCtx_020b34d4 *ctx;
    void *a;
    void *b;
    char *sa;
    s32 d;
    a = *pa;
    b = *pb;
    ctx = SBOverrideMasterServer.ctx;
    sa = SBServerGetStringValue(a, ctx->key, data_021136a4);
    d = strcmp(sa, SBServerGetStringValue(b, ctx->key, data_021136a4));
    if (d == 0) {
        return PrevSortKeyCompare(a, b);
    }
    if (SBOverrideMasterServer.ctx->ascending == 0) {
        d = -d;
    }
    return d;
}

#pragma thumb reset
