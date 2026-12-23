#ifndef W195_CW_EXCEPT_H
#define W195_CW_EXCEPT_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Unwinder context of the CodeWarrior ARM C++ exception runtime
 * (filled by __rethrow, walked by Exception_HandleThrow). */
typedef struct ExcContext {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 retAddr;   /* 0x10 */
    u32 sp;        /* 0x14 */
    u32 frame;     /* 0x18 */
    u32 regs[16];  /* 0x1c */
    u32 savedSp;   /* 0x5c */
    u32 frameSize; /* 0x60 */
    u32 argSize;   /* 0x64 */
    u16 regMask;   /* 0x68 */
    u8 hasFrame;   /* 0x6a */
    u8 hasArgs;    /* 0x6b */
    u8 useR7;      /* 0x6c */
} ExcContext;

/* Exception-table lookup result (see Exception_FindRecord). */
typedef struct ExcInfo {
    u32 start;
    u32 info;
    u32 action;
    u32 tabStart;
    u32 tabEnd;
    u32 unk14;
} ExcInfo;

#ifdef __cplusplus
}
#endif

#endif
