#ifndef W48_MB_H
#define W48_MB_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 addr;
    u32 load;
    u32 size;
    u32 flags;
} MbSeg_w48;

typedef struct {
    u32 entry9;
    u32 entry7;
    u32 pad8;
    MbSeg_w48 seg[3];
} MbFileHdr_w48;

typedef struct {
    u32 ofs[3];
    u16 blk[4];
} MbBlkInfo_w48;

typedef struct {
    u32 addr;
    u32 size;
    u32 ofs;
    u8 seg;
} MbBlk_w48;

extern u8 *data_02129600;

typedef struct {
    u8 pad0[0x14];
    u32 f14;
    u8 *list;
    u8 *cur;
} MbParent_w48;
extern MbParent_w48 data_0212954c;

typedef struct {
    u8 pad0[4];
    u8 state;
    u8 pad5;
    u8 f6;
} MbState_w48;
extern MbState_w48 data_0212956c;
extern u32 data_02102858[3];

typedef struct {
    u16 h0;
    u16 pad2;
    void *p4;
    u32 pad8;
    u8 *work;
    u8 *p10;
} MbCtx_w48;
extern MbCtx_w48 data_021295f0;

#ifdef __cplusplus
}
#endif
#endif
