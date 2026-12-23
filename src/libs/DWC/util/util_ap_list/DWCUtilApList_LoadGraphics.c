#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char name[0x19];
} UnkName_020fd9f8;

typedef struct {
    char name[0x16];
} UnkName_020fd9e0;

typedef struct {
    u16 priority : 2;
    u16 rest : 14;
} UnkBgCnt_02081e14;

typedef struct {
    u8 pad0[4];
    void *f4;
    void *f8;
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkName_020fd9f8 data_020fd9f8;
extern UnkName_020fd9e0 data_020fd9e0;
extern u8 data_0210ddf4[];
extern UnkStruct_021202f8 sState_util_ap_list;
void DWCUtil_LoadGraphic(void *a, void (*cb)(void));
void *DWCUtil_LocalizePath(char *name);
void *DWCUtilFile_Load(void *p, u32 *out, u32 n);
void DWCUtilBg_CreateScreenBuffer(void *p);
void DWCUtilBg_RequestScreenUpload(void);
void GX_LoadBG3Scr(void);

void DWCUtilApList_LoadGraphics(void) {
    UnkName_020fd9f8 name1 = data_020fd9f8;
    UnkName_020fd9e0 name2 = data_020fd9e0;
    DWCUtil_LoadGraphic(data_0210ddf4, GX_LoadBG3Scr);
    sState_util_ap_list.obj->f4 = DWCUtilFile_Load(DWCUtil_LocalizePath(name1.name), 0, 4);
    DWCUtilBg_CreateScreenBuffer(sState_util_ap_list.obj->f4);
    DWCUtilBg_RequestScreenUpload();
    sState_util_ap_list.obj->f8 = DWCUtilFile_Load(DWCUtil_LocalizePath(name2.name), 0, 4);
    ((UnkBgCnt_02081e14 *)0x04001008)[0].priority = 3;
    ((UnkBgCnt_02081e14 *)0x04001008)[1].priority = 3;
    ((UnkBgCnt_02081e14 *)0x04000008)[0].priority = 3;
    ((UnkBgCnt_02081e14 *)0x04000008)[1].priority = 2;
    ((UnkBgCnt_02081e14 *)0x04000008)[2].priority = 3;
    ((UnkBgCnt_02081e14 *)0x04000008)[3].priority = 2;
}

#pragma thumb reset
