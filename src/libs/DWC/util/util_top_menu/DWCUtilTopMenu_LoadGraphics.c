#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char name[0x16];
} UnkName_020fd904;

typedef struct {
    u16 priority : 2;
    u16 rest : 14;
} UnkBgCnt_0207f900;

typedef struct {
    u8 f0;
    u8 pad[3];
    void *data;
} UnkStruct_021202bc;

extern UnkName_020fd904 data_020fd904;
extern u8 data_0210dc2c[];
extern u8 data_0210dc44[];
extern u8 data_0210dc5c[];
extern UnkStruct_021202bc sWork_util_top_menu;
void DWCUtil_LoadGraphic(void *a, void (*cb)(void));
void *DWCUtil_LocalizePath(char *name);
void *DWCUtilFile_Load(void *p, u32 *out, u32 n);
void GX_LoadBG2Char(void);
void GX_LoadBGPltt(void);
void GX_LoadBG2Scr(void);

void DWCUtilTopMenu_LoadGraphics(void) {
    UnkName_020fd904 name = data_020fd904;
    DWCUtil_LoadGraphic(data_0210dc2c, GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210dc44, GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210dc5c, GX_LoadBG2Scr);
    sWork_util_top_menu.data = DWCUtilFile_Load(DWCUtil_LocalizePath(name.name), 0, 4);
    ((UnkBgCnt_0207f900 *)0x04001008)[0].priority = 3;
    ((UnkBgCnt_0207f900 *)0x04001008)[1].priority = 3;
    ((UnkBgCnt_0207f900 *)0x0400000a)[0].priority = 3;
    ((UnkBgCnt_0207f900 *)0x0400000a)[1].priority = 3;
}

#pragma thumb reset
