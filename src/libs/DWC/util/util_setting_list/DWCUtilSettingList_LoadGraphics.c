#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct { char s[0x17]; } UnkName_020fdb74;
typedef struct { char s[0x15]; } UnkName_020fdb44;
typedef struct { char s[0x16]; } UnkName_020fdb5c;

typedef struct {
    u8 pad0[0x8];
    void *f8;
    void *fc;
    void *f10;
} UnkSub_02083fcc;

typedef struct {
    u8 pad0[0x8];
    UnkSub_02083fcc *f8;
} UnkObj_02083fcc;

extern UnkObj_02083fcc sState_util_setting_list;
extern const UnkName_020fdb74 data_020fdb74;
extern const UnkName_020fdb44 data_020fdb44;
extern const UnkName_020fdb5c data_020fdb5c;
extern u8 data_0210df3c[];
extern u8 data_0210df50[];
extern u8 data_0210df68[];
extern u8 data_0210df80[];

void GX_LoadOBJPltt(void);
void GX_LoadBG3Char(void);
void GX_LoadBG2Char(void);
void GX_LoadBGPltt(void);
void GX_LoadBG3Scr(void);
void DWCUtil_LoadGraphic(void *p, void (*cb)(void));
void *DWCUtil_LocalizePath(void *name);
void *DWCUtilFile_Load(void *p, s32 a, s32 b);
void DWCUtilBg_CreateScreenBuffer(void *p);
void DWCUtilBg_RequestScreenUpload(void);

#define REG16(a) (*(vu16 *)(a))

void DWCUtilSettingList_LoadGraphics(void) {
    UnkName_020fdb74 n1 = data_020fdb74;
    UnkName_020fdb44 n2 = data_020fdb44;
    UnkName_020fdb5c n3 = data_020fdb5c;

    REG16(0x0400000c) = (REG16(0x0400000c) & 0x43) | 0xe18;
    DWCUtil_LoadGraphic(data_0210df3c, GX_LoadOBJPltt);
    DWCUtil_LoadGraphic(data_0210df50, GX_LoadBG3Char);
    DWCUtil_LoadGraphic(data_0210df68, GX_LoadBG2Char);
    DWCUtil_LoadGraphic(&n2, GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210df80, GX_LoadBG3Scr);
    sState_util_setting_list.f8->f8 = DWCUtilFile_Load(DWCUtil_LocalizePath(&n1), 0, 4);
    DWCUtilBg_CreateScreenBuffer(sState_util_setting_list.f8->f8);
    DWCUtilBg_RequestScreenUpload();
    sState_util_setting_list.f8->fc = DWCUtilFile_Load(DWCUtil_LocalizePath(&n2), 0, 4);
    sState_util_setting_list.f8->f10 = DWCUtilFile_Load(DWCUtil_LocalizePath(&n3), 0, 4);
    REG16(0x04001008) = (REG16(0x04001008) & ~3) | 3;
    REG16(0x0400100a) = (REG16(0x0400100a) & ~3) | 3;
    REG16(0x04000008) = (REG16(0x04000008) & ~3) | 3;
    REG16(0x0400000a) = (REG16(0x0400000a) & ~3) | 2;
    REG16(0x0400000c) = (REG16(0x0400000c) & ~3) | 3;
    REG16(0x0400000e) = (REG16(0x0400000e) & ~3) | 2;
}

#pragma thumb reset
