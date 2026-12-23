#include <nitro/types.h>

#pragma thumb on

typedef struct { u16 x0; u16 x2; } UnkStruct_020fd4d4;
extern const UnkStruct_020fd4d4 kNamePositions_util_common[];
extern const UnkStruct_020fd4d4 data_020fd4d6[];
extern void *gDWCUtilMessages;
void *DWCUtilText_CreateBgCanvas(int a, int b);
void *DWCUtil_GetMessage(void *a, void *b);
void *DWCUtil_GetMessageTextFlags(void);
void DWCUtilText_DrawTextRect(void *w, int x, int y, int wd, int ht, int pal, void *font, void *text);
int DWCUtil_GetLanguage(void);
void DWCUtilText_DrawText(void *w, int a, int b, int c, int d, const void *e);
void DWCUtilText_RequestUpload(void *w);

void DWCUtil_DrawMessageWithName(const void *a, void *b) {
    void *w = DWCUtilText_CreateBgCanvas(0, 0);
    void *text = DWCUtil_GetMessage(gDWCUtilMessages, b);
    DWCUtilText_DrawTextRect(w, 0xd, 0x3c, 0xe6, 0x5e, 2, DWCUtil_GetMessageTextFlags(), text);
    {
        int i = DWCUtil_GetLanguage();
        int j = DWCUtil_GetLanguage();
        DWCUtilText_DrawText(w, kNamePositions_util_common[i].x0, data_020fd4d6[j].x0, 2, 0x209, a);
    }
    DWCUtilText_RequestUpload(w);
}

#pragma thumb reset
