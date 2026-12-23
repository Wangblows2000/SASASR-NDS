// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

#define SWAP16(x) ((u16)((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00)))

typedef struct {
    u32 w[8];
} UnkStruct_0211f044;

typedef struct {
    u32 w[0x12];
} UnkStruct_0211f140;

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad8[0x28];
    u32 f30;
} UnkStruct_0211f070;

typedef struct {
    u8 pad0[0x15c];
    struct {
        u32 f0;
        u32 f4;
        u8 key[0x20];
    } e[4];
} UnkStruct_0211ef44;

extern UnkStruct_0211f044 data_0211f044;
extern UnkStruct_0211f070 data_0211f070;
extern UnkStruct_0211ef44 sRakuRakuReceived;
extern u8 data_0211f0a8[];
extern UnkStruct_0211f140 data_0211f140;

u8 *RakuRaku_NextRecord(u8 **pp, u8 *limit, u32 *a, s32 *n);
void memcpy(void *dst, const void *src, u32 n);
void memset(void *dst, int v, u32 n);
int RakuRaku_ByteToHex(char *buf, int val);

BOOL RakuRaku_ParseSettings(u16 *msg) {
    u8 *cur;
    u32 type;
    s32 len;
    u32 total;
    u8 *base;
    BOOL ret;
    u8 *val;
    s32 k;
    u16 v;
    char *p;
    s8 *src;

    base = (u8 *)msg;
    base += 8;
    cur = base;
    ret = FALSE;
    total = SWAP16(*msg);
    for (val = RakuRaku_NextRecord(&cur, base + total, &type, &len); val != NULL;
         val = RakuRaku_NextRecord(&cur, base + total, &type, &len)) {
        switch (type) {
        case 0x201:
            __builtin__clear(&data_0211f044, sizeof(data_0211f044));
            memcpy(&data_0211f044, val, len);
            ret = TRUE;
            break;
        case 0x202:
            data_0211f070.f0 = SWAP16(*(u16 *)val);
            break;
        case 0x203:
            v = SWAP16(*(u16 *)val);
            for (k = 0; k < 4; k++) {
                sRakuRakuReceived.e[k].f0 = v;
            }
            break;
        case 0x204:
            v = SWAP16(*(u16 *)val);
            for (k = 0; k < 4; k++) {
                sRakuRakuReceived.e[k].f4 = v;
            }
            break;
        case 0x205:
            data_0211f070.f4 = SWAP16(*(u16 *)val);
            break;
        case 0x206:
        case 0x207:
        case 0x208:
        case 0x209:
            memset(data_0211f0a8 + (type - 0x206) * 0x28, 0, 0x20);
            if (data_0211f070.f30 == 1) {
                p = (char *)(data_0211f0a8 + (type - 0x206) * 0x28);
                src = (s8 *)val;
                for (k = 0; k < len; k++) {
                    p += RakuRaku_ByteToHex(p, *src++);
                }
            } else {
                memcpy(data_0211f0a8 + (type - 0x206) * 0x28, val, len);
            }
            break;
        case 0x20a:
            __builtin__clear(&data_0211f140, sizeof(data_0211f140));
            memcpy(&data_0211f140, val, len);
            break;
        }
    }
    return ret;
}

#pragma thumb reset
