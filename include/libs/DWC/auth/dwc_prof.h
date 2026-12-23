#ifndef LIBS_DWC_AUTH_DWC_PROF_H
#define LIBS_DWC_AUTH_DWC_PROF_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkCtx_02073870 UnkCtx_02073870;
typedef struct UnkKeys_02073c1c UnkKeys_02073c1c;

#define DWC_PROF_WORD_MAX   50
#define DWC_PROF_TEXT_MAX   500   /* UTF-16 units with separators */
#define DWC_PROF_REGION_ALL 0x80

struct UnkCtx_02073870 {
    u8 pad0[0x1be0];
    s32 f1be0;
    u8 pad1be4[0x6c];
    s32 f1c50;
    char url[0x101];
    u8 pad1d55[3];
    void *results;
    u32 f1d5c;
    s32 count;
};

struct UnkKeys_02073c1c {
    const char *k[8];
};

#ifdef __cplusplus
extern "C" {
#endif

extern const UnkKeys_02073c1c kResultKeys_dwc_prof;
extern char data_0210c590[];
extern char data_0210c598[];
extern char data_0210c59c[];
extern char data_0210c5a4[];
extern char data_0210c5ac[];
extern char data_0210c5b8[];
extern char data_0210c5c0[];
extern char data_0210c5c8[];
extern char data_0210c5d0[];
extern char data_0210c5d8[];
extern char data_0210c5e4[];
extern char data_0210c5f0[];
extern UnkCtx_02073870 *sProf_dwc_prof;

BOOL DWCi_CheckProfanityAsync(u16 **strs, s32 count, char *type, s32 timeout, void *results, u32 a5, char *region);
void DWC_CheckProfanityExAsync(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 mode);
s32 DWC_CheckProfanityProcess(void);
BOOL DWCi_Prof_ParseResult(void);
void DWCi_Prof_Alloc(void);
void DWCi_Prof_Free(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AUTH_DWC_PROF_H */
