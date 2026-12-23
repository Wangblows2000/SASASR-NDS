#ifndef ENGINE_GRAPHICS_UI_UIPACKAGEMANAGER_H
#define ENGINE_GRAPHICS_UI_UIPACKAGEMANAGER_H

#include <nitro/types.h>
#include "base.h"

typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UiPackageLists UiPackageLists;
typedef struct UiPackageManager UiPackageManager;
typedef struct UiResourceHandlerMap UiResourceHandlerMap;
typedef struct UnkMap_02065a40 UnkMap_02065a40;
typedef struct UnkMap_02065a78 UnkMap_02065a78;
typedef struct UnkNode_02065a40 UnkNode_02065a40;
typedef struct UnkObj_02065490 UnkObj_02065490;
typedef struct UnkRes_020655c8 UnkRes_020655c8;
typedef struct UnkRes_02065740 UnkRes_02065740;
typedef struct UnkTri_020655c8 UnkTri_020655c8;
typedef struct UnkTri_02065740 UnkTri_02065740;

struct UiPackageLists {
    /* 000 */ u8 pad_0[0x2a4];
    /* 2a4 */ void *stringTables[2];  /* TEXT blocks: head, tail; search 020661f4 */
    /* 2ac */ u32 animTrackCount;  /* KFRM block; search 02062eec */
    /* 2b0 */ UiKeyframeTrack *animTracks;
    /* 2b4 */ void *objectTables[2];  /* OBJS blocks: head, tail; search 020631d4 */
};

struct UiPackageManager {
    /* 000 */ u8 handlersRegistered;
};

struct UnkTri_020655c8 {
    void *ptr;
    u32 size;
    void *h;
};

struct UnkRes_020655c8 {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    UnkTri_020655c8 a;
    UnkTri_020655c8 b;
    u8 pad1c[0x28 - 0x1c];
    UnkTri_020655c8 c;
    UnkTri_020655c8 d;
};

struct UnkObj_02065490 {
    u8 pad0[4];
    void *f4;
    u32 f8;
    u8 padc[4];
    void *f10;
    u32 f14;
    u8 pad18[0x28 - 0x18];
    void *f28;
    u32 f2c;
    u8 pad30[4];
    void *f34;
    u32 f38;
    u8 pad3c[0x4c - 0x3c];
    char f4c[0x178 - 0x4c];
    char f178[0x2bc - 0x178];
};

struct UnkTri_02065740 {
    void *ptr;
    u32 size;
    void *h;
};

struct UnkRes_02065740 {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    UnkTri_02065740 t[6];
    u8 pad4c[0x2a4 - 0x4c];
    u8 f2a4[8];
    u8 f2ac[8];
    u8 f2b4[4];
};

struct UnkNode_02065a40 {
    UnkNode_02065a40 *left;
    UnkNode_02065a40 *right;
    UnkNode_02065a40 *parent;
    u32 key;
};

struct UnkMap_02065a40 {
    u32 f0;
    UnkNode_02065a40 header;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 UiFontHandler_vtable[];
extern u8 UiKeyframeHandler_vtable[];
extern u8 UiObjectDefHandler_vtable[];
extern u8 UiSceneHandler_vtable[];
extern u8 UiStringHandler_vtable[];
extern void *kNullUiResourceHandler;
extern char data_0210acb0[];
extern char data_0210accc[];
extern char data_0210acd4[];
extern char data_0210acdc[];
extern char data_0210ace4[];
extern u8 UiTextureHandler_vtable[];
extern u8 gUiResourceHandlers[];
extern u8 gUiCurrentPackage[];

void UiFontHandler_Register(s32 p0, s32 p1);
void UiFontHandler_Unregister(s32 p0, s32 p1);
void UiFontHandler_dtor(void);
s32 UiFontHandler_deletingDtor(s32 p0);
void UiKeyframeHandler_Register(s32 p0, s32 p1);
void UiKeyframeHandler_Unregister(s32 p0, s32 p1);
void UiKeyframeHandler_dtor(void);
s32 UiKeyframeHandler_deletingDtor(s32 p0);
void UiObjectDefHandler_Register(s32 p0, s32 p1);
void UiObjectDefHandler_Unregister(s32 p0, s32 p1);
void UiObjectDefHandler_dtor(void);
s32 UiObjectDefHandler_deletingDtor(s32 p0);
void UiSceneHandler_Register(s32 p0, s32 p1);
void UiSceneHandler_Unregister(s32 p0, s32 p1);
void UiSceneHandler_dtor(void);
s32 UiSceneHandler_deletingDtor(s32 p0);
void UiStringHandler_Register(s32 p0, s32 p1);
void UiStringHandler_Unregister(s32 p0, s32 p1);
void UiStringHandler_dtor(void);
s32 UiStringHandler_deletingDtor(s32 p0);
UnkObj_02065490 *UiPackageManager_Load(const char *a, const char *dir, const char *sub);
s32 UiPackage_ctor(u8 *p0);
BOOL UiPackageManager_FinishLoad(void *unused, UnkRes_020655c8 *r);
void UiPackageManager_Unload(void *unused, UnkRes_02065740 **pp);
void UiPackageManager_RegisterHandlers(u8 *done);
void UiResourceHandlerMap_FindForRegister(UiResourceHandlerMap *out, UnkMap_02065a40 *m, const u32 *key);
void UiResourceHandlerMap_EndForRegister(u8 *p0, s32 p1);
void **UiResourceHandlerMap_GetOrInsert(UnkMap_02065a78 *m, const u32 *key);
s32 UiResourceHandlerMap_NodeHolder_dtor(u8 *p0);
void UiPackageManager_ctor(u8 *p0);
void __sinit_UiPackageManager_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIPACKAGEMANAGER_H */
