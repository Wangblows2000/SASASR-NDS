#ifndef LIBS_DWC_RANKING_DWC_RANKING_H
#define LIBS_DWC_RANKING_DWC_RANKING_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCRnkData DWCRnkData;
typedef struct DWCRnkResponse DWCRnkResponse;
typedef struct DWCRnkWork DWCRnkWork;
typedef struct UnkCfg_0208f0d4 UnkCfg_0208f0d4;
typedef struct UnkStruct_0208efd8 UnkStruct_0208efd8;

struct DWCRnkData {
    /* 000 */ u32 order;
    /* 004 */ u32 pid;
    /* 008 */ s32 score;
    /* 00c */ u32 region;  /* public API order; not read by the game */
    /* 010 */ u32 lastUpdate;  /* public API order; not read by the game */
    /* 014 */ u32 size;
    /* 018 */ void *userData;  /* points into the reply */
};

struct DWCRnkResponse {
    /* 000 */ u32 size;
    /* 004 */ u32 mode;  /* DWCRnkGetMode; first word of the reply */
    /* 008 */ u32 *data;  /* mode 0: {order}; else {rowCount, total, rows[]} */
};

struct DWCRnkWork {
    /* 000 */ s32 state;  /* DWCRnkState */
    /* 004 */ s32 profileId;  /* DWCUserData.gsProfileId */
    /* 008 */ u64 startTick;  /* set by DWCi_RnkCheckTimeout(-1) */
};

struct UnkCfg_0208f0d4 {
    u32 f0;
    u32 f4;
    u32 f8;
};

struct UnkStruct_0208efd8 {
    u8 pad[0x1c];
    u32 unk1C;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 sWork_dwc_ranking;

s32 DWCi_RnkGetResponse(DWCRnkResponse *out);
s32 DWC_RnkInitialize(u32 a0, UnkStruct_0208efd8 *a1);
s32 DWC_RnkShutdown(void);
s32 DWC_RnkPutScoreAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);
s32 DWC_RnkGetScoreAsync(s32 mode, u32 size, void *p, UnkCfg_0208f0d4 *cfg);
s32 DWC_RnkProcess(void);
s32 DWC_RnkResGetRow(DWCRnkData *out, u32 idx);
s32 DWC_RnkResGetRowCount(u32 *out);
s32 DWC_RnkResGetOrder(u32 *out);
s32 DWC_RnkResGetTotal(u32 *out);
BOOL DWCi_RnkCheckTimeout(u32 ms);

#ifdef __cplusplus
}
#endif

#ifdef PLATFORM_DC
/* No network on the Dreamcast, see dwc_account.h. Every request ends with DWC_RNK_IN_ERROR. */
static inline s32 DcNoWfc_DWC_RnkPutScoreAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) { return 1; }
static inline s32 DcNoWfc_DWC_RnkGetScoreAsync(s32 mode, u32 size, void *p, UnkCfg_0208f0d4 *cfg) { return 1; }
static inline s32 DcNoWfc_DWC_RnkProcess(void) { return 1; }
static inline s32 DcNoWfc_DWC_RnkResGetRow(DWCRnkData *out, u32 idx) { return 1; }
static inline s32 DcNoWfc_DWC_RnkResGetRowCount(u32 *out) { return 1; }
static inline s32 DcNoWfc_DWC_RnkResGetOrder(u32 *out) { return 1; }
static inline s32 DcNoWfc_DWC_RnkResGetTotal(u32 *out) { return 1; }
#define DWC_RnkPutScoreAsync DcNoWfc_DWC_RnkPutScoreAsync
#define DWC_RnkGetScoreAsync DcNoWfc_DWC_RnkGetScoreAsync
#define DWC_RnkProcess DcNoWfc_DWC_RnkProcess
#define DWC_RnkResGetRow DcNoWfc_DWC_RnkResGetRow
#define DWC_RnkResGetRowCount DcNoWfc_DWC_RnkResGetRowCount
#define DWC_RnkResGetOrder DcNoWfc_DWC_RnkResGetOrder
#define DWC_RnkResGetTotal DcNoWfc_DWC_RnkResGetTotal
#endif

#endif /* LIBS_DWC_RANKING_DWC_RANKING_H */
