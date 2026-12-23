#include <nitro/types.h>
typedef struct {
    s32 result;
    u8 pad4[0x1410 - 4];
    u8 flag;
    u8 pad1411[3];
    u32 arg;
} UnkStruct_02015b10;
extern void *gSaveCard;
BOOL SaveCard_IsReady(void *p);
BOOL SaveCard_Probe(void *p);
BOOL SaveCard_CheckSignatures(void *p);
int SaveCard_VerifyBlock(void *p, u32 a);
BOOL SaveCard_BeginLoad(void *p, u32 a);
BOOL SaveCard_UpdateLoad(void *p);

#pragma thumb on
BOOL GameData_CheckSave(UnkStruct_02015b10 *p) {
    s32 r = 0;
    int err;
    if (!SaveCard_IsReady(gSaveCard) || !SaveCard_Probe(gSaveCard)) {
        r = -1;
    }
    if (r >= 0) {
        if (!SaveCard_CheckSignatures(gSaveCard)) {
            r = -4;
        } else {
            err = SaveCard_VerifyBlock(gSaveCard, p->arg);
            if (err == 0 && p->flag == 0 && SaveCard_BeginLoad(gSaveCard, p->arg)) {
                while (SaveCard_UpdateLoad(gSaveCard)) {}
            }
            if (err != 0) r = -3;
        }
    }
    p->result = r;
    return r >= 0;
}
#pragma thumb reset
