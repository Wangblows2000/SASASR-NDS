#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x59c];
    char key[0x100];
    s32 mode;
    s32 ascending;
} UnkCtx_020b32c0;

typedef struct {
    u32 f0;
    UnkCtx_020b32c0 *ctx;
} UnkGlobal_020b32c0;

extern UnkGlobal_020b32c0 SBOverrideMasterServer;
extern char data_021136a4[];

s32 SBServerGetIntValue(void *c, const char *key, s32 def);
double SBServerGetFloatValue(void *c, const char *key, double def);
char *SBServerGetStringValue(void *c, const char *key, char *def);
s32 strcmp(const char *a, const char *b);
s32 stricmp(const char *a, const char *b);

s32 PrevSortKeyCompare(void *a, void *b) {
    UnkCtx_020b32c0 *ctx;
    s32 d;
    double f;
    char *key;

    ctx = SBOverrideMasterServer.ctx;
    key = ctx->key;
    switch (ctx->mode) {
    case 0:
        d = SBServerGetIntValue(a, key, 0) - SBServerGetIntValue(b, key, 0);
        break;
    case 1:
        f = SBServerGetFloatValue(a, key, 0.0) - SBServerGetFloatValue(b, key, 0.0);
        if (SBOverrideMasterServer.ctx->ascending == 0) {
            f = 0.0 - f;
        }
        if ((float)f > 0.0f) {
            return 1;
        }
        return -((float)f < 0.0f);
    case 2:
        d = strcmp(SBServerGetStringValue(a, key, data_021136a4), SBServerGetStringValue(b, key, data_021136a4));
        break;
    case 3:
        d = stricmp(SBServerGetStringValue(a, key, data_021136a4), SBServerGetStringValue(b, key, data_021136a4));
        break;
    default:
        return 0;
    }
    if (SBOverrideMasterServer.ctx->ascending == 0) {
        d = -d;
    }
    return d;
}

#pragma thumb reset
