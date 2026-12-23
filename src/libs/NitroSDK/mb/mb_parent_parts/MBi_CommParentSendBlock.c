#include <nitro/types.h>
#include "base.h"

typedef struct MBBlockInfo MBBlockInfo;
typedef struct MBiCacheInfo MBiCacheInfo;
typedef struct MBiCacheList MBiCacheList;
typedef struct MBiTaskInfo MBiTaskInfo;
typedef struct UnkBlk_020d1c54 UnkBlk_020d1c54;
typedef struct UnkHdr_020d1c54 UnkHdr_020d1c54;
typedef struct UnkWm_020d1c54 UnkWm_020d1c54;

struct MBBlockInfo {
    /* 000 */ u32 childAddress;  /* receive address of the block */
    /* 004 */ u32 size;
    /* 008 */ u32 offset;  /* from the start of the first segment */
    /* 00c */ u8 segmentNo;
};

struct MBiTaskInfo {
    /* 000 */ struct MBiTaskInfo *next;
    /* 004 */ u32 busy : 1;
    /* 004 */ u32 priority : 31;
    /* 008 */ void (*task)(struct MBiTaskInfo *);
    /* 00c */ void (*callback)(struct MBiTaskInfo *);
    /* 010 */ u32 param[4];  /* reload task: MBiCacheInfo *, MBiCacheList */
};

struct MBiCacheInfo {
    /* 000 */ u32 src;  /* ROM address */
    /* 004 */ u32 len;
    /* 008 */ u8 *ptr;
    /* 00c */ u32 state;
};

struct MBiCacheList {
    /* 000 */ u32 lifetime;  /* misses to wait before a slot is replaced; 2 after a reload, 0 after a hit */
    /* 004 */ u8 unk_4[0xc];
    /* 010 */ char archiveName [4];  /* "rom" */
    /* 014 */ u32 archiveNameLength;
    /* 018 */ void *archive;  /* used when the name is not found */
    /* 01c */ u8 unk_1c[0x14];
    /* 030 */ MBiCacheInfo slots[4];  /* slot 0 ROM header, slot 1 start of the ARM9 code (ptr +48); slot 3 in use (+6c) = code held in pieces */
};

struct UnkBlk_020d1c54 {
    u8 pad0[0x5a4];
    u32 arr[7];   /* 0x5a4 */
    u16 f5c0;
    u16 f5c2;
    u16 f5c4;     /* 0x5c4 */
    u16 f5c6;
    u16 f5c8;
    u8 f5ca;      /* 0x5ca */
    u8 pad5cb;
    MBiCacheList *q;   /* 0x5cc */
    u32 *tbl;     /* 0x5d0 */
};

struct UnkWm_020d1c54 {
    u8 pad0[0x1524];
    u8 active;     /* 0x1524 */
    u8 cur;        /* 0x1525 */
    u8 pad1526[0x1788 - 0x1526];
    UnkBlk_020d1c54 blk[16];  /* 0x1788 */
    u8 pad[0x7ce0 - 0x1788 - 16 * 0x5d4];
    MBiTaskInfo alarm;  /* 0x7ce0 */
};

struct UnkHdr_020d1c54 {
    u8 type;
    u8 pad1;
    u16 cur;
    u16 f4;
    u16 pad6;
};

/* MBi_MakeParentSendBuffer takes the send buffer (gMBParentWork->pad0) as 2nd arg and MBi_FlushAndSendMP as 3rd arg:
   r1/r2 still hold the freshly loaded base pointer at those calls. */

#pragma thumb on

extern UnkWm_020d1c54 *gMBParentWork;

void MBi_calc_sendblock(u32 idx);
BOOL MBi_get_blockinfo(MBBlockInfo *out, u32 *arr, u16 v, UnkBlk_020d1c54 *blk);
u32 MBi_MakeParentSendBuffer(UnkHdr_020d1c54 *hdr, void *buf);
BOOL MBi_ReadFromCache(MBiCacheList *q, u32 addr, u32 v, u32 p);
int MBi_FlushAndSendMP(u32 p, u16 v, void *buf);
BOOL MBi_IsTaskBusy(MBiTaskInfo *a);
void OS_Terminate(void);
void MBi_SetTask(MBiTaskInfo *a, void (*fn)(void *), u32 x, u32 y);
void MBi_ReloadCache(void *arg);

#define CUR_BLK() (gMBParentWork->blk[gMBParentWork->cur])
/* The cached-segment lookup only matches as byte offsets from the work base, not as blk[cur].field. */
#define CUR_ADDR() ((u32)gMBParentWork + gMBParentWork->cur * sizeof(UnkBlk_020d1c54))
#define BLK_OFS(field) (0x1788 + (field))

int MBi_CommParentSendBlock(void) {
    MBBlockInfo out;
    UnkHdr_020d1c54 hdr;
    u8 i;
    u32 dst;
    u32 src;
    MBiCacheList *q;

    if (gMBParentWork->active == 0) {
        return 0x15;
    }
    for (i = 0; i < 16; i++) {
        gMBParentWork->cur = (gMBParentWork->cur + 1) % 16;
        if (CUR_BLK().f5ca != 0 && CUR_BLK().f5c4 != 0) {
            break;
        }
    }
    if (i == 16) {
        return 0x15;
    }
    MBi_calc_sendblock(gMBParentWork->cur);
    if (!MBi_get_blockinfo(&out, CUR_BLK().arr, CUR_BLK().f5c0, &CUR_BLK())) {
        return 0x15;
    }
    hdr.type = 4;
    hdr.cur = gMBParentWork->cur;
    hdr.f4 = CUR_BLK().f5c0;
    dst = MBi_MakeParentSendBuffer(&hdr, gMBParentWork->pad0);
    src = out.offset - *(u32 *)(CUR_ADDR() + out.segmentNo * 4 + BLK_OFS(0x5a4))
        + *(u32 *)(*(u32 *)(CUR_ADDR() + BLK_OFS(0x5d0)) + out.segmentNo * 4);
    q = *(MBiCacheList **)(CUR_ADDR() + BLK_OFS(0x5cc));
    if (!MBi_ReadFromCache(q, src, dst, out.size)) {
        MBiTaskInfo *alarm = &gMBParentWork->alarm;
        if (!MBi_IsTaskBusy(alarm)) {
            if (q->lifetime != 0) {
                q->lifetime--;
            } else {
                MBiCacheInfo *list = q->slots;
                MBiCacheInfo *slot = 0;
                int j;
                for (j = 0; j < 4; j++) {
                    if (list[j].state == 2 && (slot == 0 || slot->src > list[j].src)) {
                        slot = &list[j];
                    }
                }
                if (slot == 0) {
                    OS_Terminate();
                }
                q->lifetime = 2;
                slot->state = 1;
                slot->src = src & ~0x1f;
                alarm->param[0] = (u32)slot;
                alarm->param[1] = (u32)q;
                MBi_SetTask(alarm, MBi_ReloadCache, 0, 4);
            }
        }
        return 0x15;
    }
    return MBi_FlushAndSendMP(out.size + 6, CUR_BLK().f5c4, gMBParentWork->pad0);
}

#pragma thumb reset
