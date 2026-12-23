// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

extern u8 HudTimeLimit_vtable[];
extern u8 UiTextSource_vtable[];
extern u8 gUiSceneManager[];

typedef struct {
    void *vt;
    void *owner;
} UnkSub_0200bb58;

typedef struct {
    void *vt;
    u8 pad4[4];
    s32 f8;
    UnkSub_0200bb58 sub;
    u8 pad14[8];
    void *f1c;
    u8 f20;
} UnkStruct_0200bb58;

void *UiSceneManager_FindObject(void *mgr, u32 id);
void UiSceneManager_SetTextSource(void *mgr, u32 id, void *listener);
void UiSceneManager_JumpToLabel(void *mgr, u32 id, u32 id2, s32 n);
void UiSceneManager_HideObject(void *mgr, u32 id, s32 n);

static inline u32 GetId(void) { return 0xc60fe87a; }

UnkStruct_0200bb58 *HudTimeLimit_ctor(UnkStruct_0200bb58 *p) {
    UnkSub_0200bb58 *sub;
    void *mgr;
    u32 id;
    s32 zero;
    p->vt = HudTimeLimit_vtable;
    sub = &p->sub;
    sub->vt = UiTextSource_vtable;
    sub->owner = (u8 *)p + 0x14;
    id = GetId();
    mgr = gUiSceneManager;
    zero = 0;
    p->f20 = zero;
    p->f1c = UiSceneManager_FindObject(mgr, id);
    p->f8 = zero - 1;
    UiSceneManager_SetTextSource(mgr, 0x522b6cb5, &p->sub);
    UiSceneManager_JumpToLabel(mgr, id, 0x76dbcf18, 1);
    UiSceneManager_HideObject(mgr, id, 1);
    return p;
}

#pragma thumb reset
