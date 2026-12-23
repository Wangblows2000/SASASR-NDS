#ifndef LIBS_DWC_RANKING_DWC_RANKSESSION_H
#define LIBS_DWC_RANKING_DWC_RANKSESSION_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCRankingRequestHeader DWCRankingRequestHeader;
typedef struct UnkMsg_0208f4dc UnkMsg_0208f4dc;

struct DWCRankingRequestHeader {
    /* 000 */ u32 region;
    /* 004 */ u32 category;
    /* 008 */ u32 scoreOrMode;  /* put: score, get: DWCRnkGetMode */
    /* 00c */ u32 size;  /* bytes that follow */
};

struct UnkMsg_0208f4dc {
    u32 len;
    u8 data[0x10c];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210eb68[];
extern u8 data_0210eb80[];

void DWCi_RankingSessionInitialize(BOOL v, u8 *cfg);
void DWCi_RankingSessionProcess(void);
void DWCi_RankingSessionCancel(void);
void DWCi_RankingSessionShutdown(void);
void DWCi_RankingSessionGetResponse(void);
s32 DWCi_RankingSessionPutAsync(u32 a0, u32 a1, u32 a2, u32 a3, const void *src, u32 len);
s32 DWCi_RankingSessionGetAsync(u32 a0, u32 a1, u32 a2, u32 a3, const UnkMsg_0208f4dc *pmsg);
s32 DWCi_RankingSessionCheckGetResponse(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_RANKING_DWC_RANKSESSION_H */
