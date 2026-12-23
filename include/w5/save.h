#ifndef W5_SAVE_H
#define W5_SAVE_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    s32 result;
    u32 pad4;
    void *obj;         /* 0x08 */
    u32 padc;
    u8 data10[0x48];
    u8 pad58[0x1410 - 0x58];
    u8 flag;           /* 0x1410 */
    u8 pad1411;
    u8 dirty;          /* 0x1412 */
    u8 pad1413;
    u32 arg;           /* 0x1414 */
    u32 slots[3];      /* 0x1418 */
    u32 slots2[0x18];  /* 0x1424 */
    u8 cur;            /* 0x1484 */
    u8 cur2;           /* 0x1485 */
} UnkStruct_Save;
extern void *gSaveCard;
BOOL SaveCard_IsReady(void *p);
BOOL SaveCard_HasError(void *p);
BOOL SaveCard_Probe(void *p);
BOOL SaveCard_CheckSignatures(void *p);
BOOL SaveCard_WriteSignatures(void *p);
int SaveCard_VerifyBlock(void *p, u32 a);
BOOL SaveCard_BeginLoad(void *p, u32 a);
BOOL SaveCard_UpdateLoad(void *p);
BOOL SaveCard_BeginSave(void *p, u32 a);
BOOL SaveCard_UpdateSave(void *p);
void MI_CpuFill8(void *p, int v, u32 n);
#ifdef __cplusplus
}
#endif
#endif
