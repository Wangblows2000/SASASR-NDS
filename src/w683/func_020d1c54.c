/* func_020d48a0 takes the send buffer (data_02129600->pad0) as 2nd arg and func_020d29a4 as 3rd arg:
   r1/r2 still hold the freshly loaded base pointer at those calls. */
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkSlot_020d1c54 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
} UnkSlot_020d1c54;

typedef struct UnkQ_020d1c54 {
    u32 count;    /* 0x00 */
    u8 pad4[0x2c];
    UnkSlot_020d1c54 slot[4]; /* 0x30 */
} UnkQ_020d1c54;

typedef struct UnkBlk_020d1c54 {
    u8 pad0[0x5a4];
    u32 arr[7];   /* 0x5a4 */
    u16 f5c0;
    u16 f5c2;
    u16 f5c4;     /* 0x5c4 */
    u16 f5c6;
    u16 f5c8;
    u8 f5ca;      /* 0x5ca */
    u8 pad5cb;
    UnkQ_020d1c54 *q;   /* 0x5cc */
    u32 *tbl;     /* 0x5d0 */
} UnkBlk_020d1c54;

typedef struct UnkAlarm_020d1c54 {
    u8 pad0[0x10];
    UnkSlot_020d1c54 *slot; /* 0x10 */
    UnkQ_020d1c54 *q;       /* 0x14 */
} UnkAlarm_020d1c54;

typedef struct UnkWm_020d1c54 {
    u8 pad0[0x1524];
    u8 active;     /* 0x1524 */
    u8 cur;        /* 0x1525 */
    u8 pad1526[0x1788 - 0x1526];
    UnkBlk_020d1c54 blk[16];  /* 0x1788 */
    u8 pad[0x7ce0 - 0x1788 - 16 * 0x5d4];
    UnkAlarm_020d1c54 alarm;  /* 0x7ce0 */
} UnkWm_020d1c54;

typedef struct UnkHdr_020d1c54 {
    u8 type;
    u8 pad1;
    u16 cur;
    u16 f4;
    u16 pad6;
} UnkHdr_020d1c54;

typedef struct UnkOut_020d1c54 {
    u32 f0;
    u32 f4;
    u32 f8;
    u8 fc;
    u8 padd[3];
} UnkOut_020d1c54;

extern UnkWm_020d1c54 *data_02129600;

void func_020d1f10(u32 idx);
BOOL func_020d2820(UnkOut_020d1c54 *out, u32 *arr, u16 v, UnkBlk_020d1c54 *blk);
u32 func_020d48a0(UnkHdr_020d1c54 *hdr, void *buf);
BOOL func_020d4574(UnkQ_020d1c54 *q, u32 addr, u32 v, u32 p);
int func_020d29a4(u32 p, u16 v, void *buf);
BOOL func_020d4714(UnkAlarm_020d1c54 *a);
void func_020d86f4(void);
void func_020d4724(UnkAlarm_020d1c54 *a, void (*fn)(void *), u32 x, u32 y);
void func_020d1bf0(void *arg);

#define CUR_BLK() (data_02129600->blk[data_02129600->cur])
/* The cached-segment lookup only matches as byte offsets from the work base, not as blk[cur].field. */
#define CUR_ADDR() ((u32)data_02129600 + data_02129600->cur * sizeof(UnkBlk_020d1c54))
#define BLK_OFS(field) (0x1788 + (field))

int func_020d1c54(void) {
    UnkOut_020d1c54 out;
    UnkHdr_020d1c54 hdr;
    u8 i;
    u32 dst;
    u32 src;
    UnkQ_020d1c54 *q;

    if (data_02129600->active == 0) {
        return 0x15;
    }
    for (i = 0; i < 16; i++) {
        data_02129600->cur = (data_02129600->cur + 1) % 16;
        if (CUR_BLK().f5ca != 0 && CUR_BLK().f5c4 != 0) {
            break;
        }
    }
    if (i == 16) {
        return 0x15;
    }
    func_020d1f10(data_02129600->cur);
    if (!func_020d2820(&out, CUR_BLK().arr, CUR_BLK().f5c0, &CUR_BLK())) {
        return 0x15;
    }
    hdr.type = 4;
    hdr.cur = data_02129600->cur;
    hdr.f4 = CUR_BLK().f5c0;
    dst = func_020d48a0(&hdr, data_02129600->pad0);
    src = out.f8 - *(u32 *)(CUR_ADDR() + out.fc * 4 + BLK_OFS(0x5a4))
        + *(u32 *)(*(u32 *)(CUR_ADDR() + BLK_OFS(0x5d0)) + out.fc * 4);
    q = *(UnkQ_020d1c54 **)(CUR_ADDR() + BLK_OFS(0x5cc));
    if (!func_020d4574(q, src, dst, out.f4)) {
        UnkAlarm_020d1c54 *alarm = &data_02129600->alarm;
        if (!func_020d4714(alarm)) {
            if (q->count != 0) {
                q->count--;
            } else {
                UnkSlot_020d1c54 *list = q->slot;
                UnkSlot_020d1c54 *slot = 0;
                int j;
                for (j = 0; j < 4; j++) {
                    if (list[j].fc == 2 && (slot == 0 || slot->f0 > list[j].f0)) {
                        slot = &list[j];
                    }
                }
                if (slot == 0) {
                    func_020d86f4();
                }
                q->count = 2;
                slot->fc = 1;
                slot->f0 = src & ~0x1f;
                alarm->slot = slot;
                alarm->q = q;
                func_020d4724(alarm, func_020d1bf0, 0, 4);
            }
        }
        return 0x15;
    }
    return func_020d29a4(out.f4 + 6, CUR_BLK().f5c4, data_02129600->pad0);
}

#pragma thumb reset
