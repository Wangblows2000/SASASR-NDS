#ifndef LIBS_NITROSDK_INIT_CRT0_H
#define LIBS_NITROSDK_INIT_CRT0_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 BuildInfo[];

void Entry(void);
void INITi_CpuClear32(u32 val, void *dst, u32 size);
void MIi_UncompressBackward(void);
void do_autoload(void);
void AutoloadCallback(void);
void init_cp15(void);
void NitroStartUp_crt0(void);
void OSi_ReferSymbol(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_INIT_CRT0_H */
