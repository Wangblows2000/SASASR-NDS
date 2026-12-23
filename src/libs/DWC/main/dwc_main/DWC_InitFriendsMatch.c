#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
    void *f8;
    void *fc;
    void *f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    void *f20;
    u32 f24;
    u32 f28;
    u8 pad2c;
    u8 f2d;
    u8 pad2e[2];
    u8 f30[0x34];
    u32 f64;
    char *f68;
    char *f6c;
    u32 f70;
    u32 f74;
    u32 f78;
    u32 f7c;
    u32 f80;
    u32 f84;
    u32 f88;
    u32 f8c;
    u8 f90[0x2f0 - 0x90];
    u8 f2f0[0x350 - 0x2f0];
    u8 f350[0xb28 - 0x350];
    u8 fb28[0x1250 - 0xb28];
} UnkWork_02090e44;

typedef struct {
    UnkWork_02090e44 *dummy;
    UnkWork_02090e44 *w;
} UnkStruct_02120454;

typedef struct {
    u8 pad[0x24];
    u32 f24;
} UnkObj_02090e44;

extern UnkStruct_02120454 sWork_dwc_main;
extern char gcd_gamename[];
extern char gcd_secret_key[];

void *DWC_Alloc(u32 heap, u32 size);
void MI_CpuFill8(void *p, u32 v, u32 size);
void DWC_ClearError(void);
void DWCi_GT2ConnectedCallback(void);
void DWCi_GT2ReceivedCallback_dwc_main(void);
void DWCi_GT2ClosedCallback(void);
void DWCi_GT2PingCallback_dwc_main(void);
void DWCi_InitConnectionList(void);
void DWCi_LoginInit(void *a, UnkObj_02090e44 *obj, void *b, u32 c, u32 d, void *e, void *fn, u32 f);
void DWCi_FriendInit(void *a, void *b, void *c, u32 d, u32 e);
void DWCi_MatchInit(void *a, void *b, void *c, void *d, char *e, char *f, u32 g, u32 h);
void DWCi_InitTransport(void *p);
void DWCi_LoginCallback(void);
u32 strlen(const char *s);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

void DWC_InitFriendsMatch(UnkObj_02090e44 *obj, u32 a1, char *name, u32 sz1, u32 sz2, u32 a5, u32 a6) {
    u32 n;

    sWork_dwc_main.w = DWC_Alloc(4, 0x1250);
    MI_CpuFill8(sWork_dwc_main.w, 0, 0x1250);
    DWC_ClearError();
    sWork_dwc_main.w->f0 = 0;
    sWork_dwc_main.w->f4 = DWCi_GT2ConnectedCallback;
    sWork_dwc_main.w->f8 = DWCi_GT2ReceivedCallback_dwc_main;
    sWork_dwc_main.w->fc = DWCi_GT2ClosedCallback;
    sWork_dwc_main.w->f10 = DWCi_GT2PingCallback_dwc_main;
    if (sz1 == 0) {
        sz1 = 4;
        sz1 <<= 11;
    }
    sWork_dwc_main.w->f14 = sz1;
    if (sz2 == 0) {
        sz2 = 0x2000;
    }
    sWork_dwc_main.w->f18 = sz2;
    sWork_dwc_main.w->f1c = 0;
    sWork_dwc_main.w->f20 = obj;
    sWork_dwc_main.w->f24 = 0;
    sWork_dwc_main.w->f28 = 0;
    sWork_dwc_main.w->f2d = 0;
    sWork_dwc_main.w->f64 = 0;
    sWork_dwc_main.w->f68 = gcd_gamename;
    sWork_dwc_main.w->f6c = gcd_secret_key;
    sWork_dwc_main.w->f70 = 0;
    sWork_dwc_main.w->f74 = 0;
    sWork_dwc_main.w->f78 = 0;
    sWork_dwc_main.w->f7c = 0;
    sWork_dwc_main.w->f80 = 0;
    sWork_dwc_main.w->f84 = 0;
    sWork_dwc_main.w->f88 = 0;
    sWork_dwc_main.w->f8c = 0;
    DWCi_InitConnectionList();
    DWCi_LoginInit(sWork_dwc_main.w->f90, obj, &sWork_dwc_main.w->f1c, a1, obj->f24, sWork_dwc_main.w->f30, DWCi_LoginCallback, 0);
    DWCi_FriendInit(sWork_dwc_main.w->f2f0, &sWork_dwc_main.w->f1c, sWork_dwc_main.w->f30, a5, a6);
    DWCi_MatchInit(sWork_dwc_main.w->f350, &sWork_dwc_main.w->f1c, sWork_dwc_main.w, &sWork_dwc_main.w->f4, gcd_gamename, gcd_secret_key, a5, a6);
    DWCi_InitTransport(sWork_dwc_main.w->fb28);
    if (strlen(name) < 0x100) {
        n = strlen(name);
    } else {
        n = 0xff;
    }
    MI_CpuCopy8(name, gcd_secret_key, n);
    gcd_secret_key[n] = 0;
}

#pragma thumb reset
