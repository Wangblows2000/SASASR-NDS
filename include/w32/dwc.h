#ifndef W32_DWC_H
#define W32_DWC_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*W32ConnCb)(s32, s32, s32, s32, s32, u32);

typedef struct W32Bytes4 {
    u8 b[4];
} W32Bytes4;

typedef struct W32Peer {
    u32 unk0;
    u32 unk4;           /* 0x04 */
    u8 pad8[4];
    u16 unkC;           /* 0x0c */
    u8 padE[8];
    u8 unk16;           /* 0x16 */
    u8 pad17[1];
} W32Peer;

/* object returned by DWCi_GetMatchCnt */
typedef struct W32Obj {
    u8 pad0[4];
    u32 *unk4;          /* 0x04 */
    u8 pad8[5];
    u8 unkD;            /* 0x0d */
    u8 padE[2];
    void *unk10;        /* 0x10 */
    u8 unk14;           /* 0x14 */
    u8 unk15;           /* 0x15 */
    u8 unk16;           /* 0x16 */
    u8 unk17;           /* 0x17 */
    u8 unk18;           /* 0x18 */
    u8 pad19[3];
    u32 unk1C;          /* 0x1c */
    u32 unk20;          /* 0x20 */
    u32 unk24;          /* 0x24 */
    s32 unk28;          /* 0x28 */
    u32 unk2C;          /* 0x2c */
    u8 unk30;           /* 0x30 */
    u8 pad31[3];
    u32 unk34;          /* 0x34 */
    u32 unk38;          /* 0x38 */
    u32 unk3C[2];       /* 0x3c (u64) */
    u32 unk44;          /* 0x44 */
    u32 unk48;          /* 0x48 */
    u8 unk4C;           /* 0x4c */
    u8 pad4D[0x554 - 0x4d];
    u32 unk554;         /* 0x554 */
    u32 unk558;         /* 0x558 */
    u8 pad55C[4];
    u16 unk560;         /* 0x560 */
    u8 pad562[0x56a - 0x562];
    u8 unk56A;          /* 0x56a */
    u8 pad56B[0x57c - 0x56b];
    W32Peer unk57C;     /* 0x57c */
    u8 pad594[0x5d4 - 0x594];
    u16 unk5D4;         /* 0x5d4 */
    u8 pad5D6[2];
    u32 unk5D8;         /* 0x5d8 */
    u32 unk5DC;         /* 0x5dc */
    void *unk5E0;       /* 0x5e0 */
    u8 pad5E4[0x5f8 - 0x5e4];
    u8 unk5F8;          /* 0x5f8 */
    u8 unk5F9;          /* 0x5f9 */
    u8 pad5FA[2];
    u32 unk5FC;         /* 0x5fc */
    u32 unk600;         /* 0x600 */
    u32 unk604;         /* 0x604 */
    u8 pad608[0x61c - 0x608];
    s32 unk61C;         /* 0x61c */
    u8 pad620[0x629 - 0x620];
    u8 unk629;          /* 0x629 */
    u8 unk62A;          /* 0x62a */
    u8 pad62B[3];
    u8 unk62E;          /* 0x62e */
    u8 pad62F[0x634 - 0x62f];
    u32 unk634;         /* 0x634 */
    u8 pad638[0x650 - 0x638];
    u32 unk650;         /* 0x650 */
    u8 pad654[4];
    u64 unk658;         /* 0x658 */
    u64 unk660;         /* 0x660 */
    u8 pad668[8];
    u64 unk670;         /* 0x670 */
    u32 unk678;         /* 0x678 */
    u32 unk67C;         /* 0x67c */
    void *unk680;       /* 0x680 */
    u32 unk684;         /* 0x684 */
    u32 unk688;         /* 0x688 */
    u32 unk68C;         /* 0x68c */
    u8 pad690[4];
    u8 unk694[0x40];    /* 0x694 */
    s32 unk6D4;         /* 0x6d4 */
    u8 unk6D8;          /* 0x6d8 */
    u8 pad6D9[0x770 - 0x6d9];
    W32ConnCb cb;       /* 0x770 */
    u32 cbArg;          /* 0x774 */
    u8 pad778[0x788 - 0x778];
    u32 unk788;         /* 0x788 */
    u8 pad78C[4];
    u32 unk790;         /* 0x790 */
    u8 pad794[4];
    u32 unk798;         /* 0x798 */
    u8 pad79C[0x7a8 - 0x79c];
    u8 unk7A8;          /* 0x7a8 */
    u8 pad7A9[3];
    u32 unk7AC;         /* 0x7ac */
    u8 pad7B0[0x7b8 - 0x7b0];
    u32 unk7B8;         /* 0x7b8 */
    W32Bytes4 unk7BC;   /* 0x7bc */
    u32 unk7C0;         /* 0x7c0 */
    u32 unk7C4;         /* 0x7c4 */
    u8 pad7C8[4];
    u32 unk7CC;         /* 0x7cc */
    u32 unk7D0;         /* 0x7d0 */
} W32Obj;

W32Obj *DWCi_GetMatchCnt(void);

#ifdef __cplusplus
}
#endif
#endif
