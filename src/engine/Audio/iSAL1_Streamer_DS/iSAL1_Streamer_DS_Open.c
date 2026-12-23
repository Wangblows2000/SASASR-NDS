#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x50];
    u32 f50;
} UnkStruct_0205a6a0_sub;

typedef struct {
    u8 pad0[0x34];
    UnkStruct_0205a6a0_sub *f34;
    u8 pad38[0x7c - 0x38];
    s32 f7c;
    u8 pad80[0x165 - 0x80];
    u8 f165[0x8168 - 0x165];
    void *f8168;
    u8 f816c[0x820c - 0x816c];
    u8 f820c[4];
} UnkStruct_0205a6a0;

extern char data_02109de8[];

void *NNS_SndHeapCreate(void *p, u32 size);
void sprintf(char *buf, const char *fmt, ...);
void NNS_SndArcInit(void *p, char *name, void *h, u32 x);
void NNS_SndArcPlayerSetup(void *h);
void NNS_SndArcStrmInit(u32 a, void *h);
void NNS_SndStrmHandleInit(void *p);

s32 iSAL1_Streamer_DS_Open(UnkStruct_0205a6a0 *p, UnkStruct_0205a6a0_sub *s) {
    char buf[0x100];
    p->f34 = s;
    p->f8168 = NNS_SndHeapCreate(p->f165, 0x8000);
    sprintf(buf, data_02109de8, p->f34->f50);
    NNS_SndArcInit(p->f816c, buf, p->f8168, 0);
    NNS_SndArcPlayerSetup(p->f8168);
    NNS_SndArcStrmInit(0xf, p->f8168);
    NNS_SndStrmHandleInit(p->f820c);
    p->f7c = 8;
    return 0;
}

#pragma thumb reset
