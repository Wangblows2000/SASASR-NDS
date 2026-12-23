#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
typedef struct { u8 pad0[0x44]; u32 f44; } UnkStruct_02018300_m;
typedef struct {
    u8 pad0[0x40];
    UnkStruct_02018300_m *f40;
    u8 pad44[0xc];
    u8 f50[0x14];
    u16 h64;
} UnkStruct_02018300;
extern char data_02104750[];
extern char data_0210475c[];
extern void *gScreenManager;
extern void *gRenderList;
void Entity_Init(UnkStruct_02018300 *p);
char *STD_CopyString(char *d, const char *s);
char *STD_ConcatenateString(char *d, const char *s);
const char *ScreenManager_GetLanguageSuffix(void *p);
u32 NameHash_FromString(UnkHash *h, const char *s);
void Entity_LoadModel(UnkStruct_02018300 *p, UnkHash h, const char *s, int n);
void RenderList_Add(void *a, UnkStruct_02018300_m *m, int n);
void MinimapItem_Init(void *a, int n, UnkStruct_02018300 *p, const char *s);

#pragma thumb on
BOOL MissionEndMarker_Init(UnkStruct_02018300 *p) {
    UnkHash h;
    char buf[0x40];
    Entity_Init(p);
    STD_CopyString(buf, data_02104750);
    STD_ConcatenateString(buf, ScreenManager_GetLanguageSuffix(gScreenManager));
    h.v = NameHash_FromString(&h, data_0210475c);
    Entity_LoadModel(p, h, buf, 1);
    RenderList_Add(gRenderList, p->f40, 1);
    p->f40->f44 = 0x800;
    p->h64 = 0;
    MinimapItem_Init(p->f50, 5, p, data_02104750);
    return TRUE;
}
#pragma thumb reset
