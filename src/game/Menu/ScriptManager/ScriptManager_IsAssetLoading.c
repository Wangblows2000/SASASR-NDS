#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; } UnkEnt_0204b7f8;
extern UnkEnt_0204b7f8 sScriptAsset[];
u32 strlen(const char *);
u32 Hash_Lookup2(const char *, u32, u32);
BOOL ScriptManager_IsAssetLoading(const char *s) {
    u32 crc;
    s32 i;
    crc = Hash_Lookup2(s, strlen(s), 0x04c11db7);
    for (i = 0; i < 1; i++) {
        if (crc == sScriptAsset[i].f0 && sScriptAsset[i].f4 == 1) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset
