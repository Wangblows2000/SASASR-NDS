#ifndef LIBS_DWC_UTIL_MOV_PARENT_H
#define LIBS_DWC_UTIL_MOV_PARENT_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkParam_0208b8c8 UnkParam_0208b8c8;
typedef struct UnkWork_02120388_DWCi_MOV_ParentInit UnkWork_02120388_DWCi_MOV_ParentInit;
typedef struct UnkWork_02120388_DWCi_MOV_ParentUpdateDataSharing UnkWork_02120388_DWCi_MOV_ParentUpdateDataSharing;

struct UnkWork_02120388_DWCi_MOV_ParentInit {
    u8 pad0[0x648];
    u16 f648;           /* 0x648 */
    u16 f64a;           /* 0x64a */
    u8 f64c[0xa90 - 0x64c];
    u8 fa90;            /* 0xa90 */
    u8 fa91;            /* 0xa91 */
    u8 fa92;            /* 0xa92 */
    u8 pada93[0xa9c - 0xa93];
    u32 fa9c;           /* 0xa9c */
    u8 padaa0[4];
    u32 faa4;           /* 0xaa4 */
    u8 padaa8[0xab4 - 0xaa8];
    u32 fab4[6];        /* 0xab4 */
    u8 facc;            /* 0xacc */
    u8 padacd[0xb00 - 0xacd];
    u8 fb00[1];         /* 0xb00 */
};

struct UnkParam_0208b8c8 {
    u32 v[6];
    u8 b18;
};

struct UnkWork_02120388_DWCi_MOV_ParentUpdateDataSharing {
    u8 pad0[0x204];
    u32 f204;           /* 0x204 */
    u8 pad208[0x648 - 0x208];
    u16 f648;           /* 0x648 */
    u16 f64a;           /* 0x64a */
    u8 f64c[0xa50 - 0x64c];
    u8 fa50[0x40];      /* 0xa50 */
    u8 fa90;            /* 0xa90 */
    u8 fa91;            /* 0xa91 */
    u8 fa92;            /* 0xa92 */
    u8 fa93;            /* 0xa93 */
    u8 pada94[4];
    u32 fa98;           /* 0xa98 */
    u32 fa9c;           /* 0xa9c */
    u8 padaa0[4];
    void *faa4;         /* 0xaa4 */
    u8 padaa8[4];
    u8 faac;            /* 0xaac */
    u8 padaad[0xab4 - 0xaad];
    u32 fab4[5];        /* 0xab4 */
    u32 fac8;           /* 0xac8 */
    u8 facc;            /* 0xacc */
    u8 padacd[0xb00 - 0xacd];
    u8 fb00[1];         /* 0xb00 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkWork_02120388_DWCi_MOV_ParentUpdateDataSharing *sWork_mov_parent;

void DWCi_MOV_ParentInit(UnkWork_02120388_DWCi_MOV_ParentInit *work, const UnkParam_0208b8c8 *param);
BOOL DWCi_MOV_ParentRequestEnd(void);
void DWCi_MOV_ParentResetSession(void);
BOOL DWCi_MOV_ParentStart(void);
s32 DWCi_MOV_ParentAcceptChild(void);
void DWCi_MOV_ParentUpdate(void);
void DWCi_MOV_ParentGetState(u8 *p0, u8 *p1);
void DWCi_MOV_ParentGetChildUser(void);
void DWCi_MOV_ParentUpdateMeasureChannel(void);
void DWCi_MOV_ParentStartMultiboot(void);
void DWCi_MOV_ParentUpdateMultiboot(void);
void DWCi_MOV_ParentPrepareDataSharing(void);
void DWCi_MOV_ParentUpdateDataSharing(void);
void DWCi_MOV_ParentSetCompleted(void);
s32 DWCi_MOV_ParentEndWireless(void);
s32 DWCi_MOV_ParentJudgeAcceptChild(s32 p0);
void DWCi_MOV_ParentClearBuffers(void);
void DWCi_MOV_ParentExchangeData(u16 a, u16 b, void *src);
void DWCi_MOV_ParentProcessReceivedData(void);
s32 DWCi_MOV_ParentGetChildCommand(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_MOV_PARENT_H */
