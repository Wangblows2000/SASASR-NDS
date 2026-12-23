#ifndef W16_RES_H
#define W16_RES_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* named resource entry (ctor iSAudioHeap_ctor; name at +0x10, hash at +0x30) */
typedef struct UnkRes_w16 {
    void *vtbl;    /* 0x00 */
    s32 f4;        /* 0x04 */
    s32 f8;        /* 0x08 */
    s32 fc;        /* 0x0c */
    char name[0x20]; /* 0x10 */
    s32 hash;      /* 0x30 */
    u8 loaded;     /* 0x34 */
} UnkRes_w16;

/* resource manager at gAudioHeapMan */
typedef struct UnkResMgr_w16 {
    u8 pad0[4];
    UnkRes_w16 *f4;      /* 0x04 */
    u32 count;           /* 0x08 */
    u8 padc[4];
    UnkRes_w16 **items;  /* 0x10 */
    UnkRes_w16 *f14;     /* 0x14 */
} UnkResMgr_w16;

extern UnkResMgr_w16 gAudioHeapMan;

#ifdef __cplusplus
}
#endif
#endif
