#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_0200e2c0_Sub {
    u8 unk0[0x44];
    u32 unk44;
    u8 unk48[0x30];
    void *unk78;
} UnkStruct_0200e2c0_Sub;

typedef struct UnkStruct_0200e2c0 {
    u8 unk0[0x40];
    UnkStruct_0200e2c0_Sub *unk40;
    u8 unk44[0xc];
    u32 unk50;
    u8 unk54[4];
    u8 unk58;
} UnkStruct_0200e2c0;

typedef struct UnkStruct_0200e2c0_Glob {
    void *unk0;
    u32 unk4;
    void *unk8;
} UnkStruct_0200e2c0_Glob;

extern char data_02103d8c[];
extern char data_02103d94[];
extern char data_02103da0[];
extern u32 gRace;
extern u32 gRenderList;
extern UnkStruct_0200e2c0_Glob sBoostPadTexAnim;
extern u8 sBoostPadTexAnimState[];

void Entity_Init(UnkStruct_0200e2c0 *s);
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *str);
void Entity_LoadModel(UnkStruct_0200e2c0 *s, UnkStruct_Handle4 h, const char *str, s32 c);
void Race_AddBoostPad(u32 a, UnkStruct_0200e2c0 *s);
void *TexAnim_Load(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c);
void RenderList_Add(u32 a, void *p, u32 b);

static inline UnkStruct_Handle4 Hash_0200e2c0(const char *str) {
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, str);
    return h;
}

static inline UnkStruct_Handle4 Make_0200e2c0(u32 v) {
    UnkStruct_Handle4 h;
    h.v = v;
    return h;
}

BOOL BoostPad_Init(UnkStruct_0200e2c0 *s) {
    s->unk50 = 0;
    Entity_Init(s);
    Entity_LoadModel(s, Hash_0200e2c0(data_02103d8c), data_02103d94, 1);
    Race_AddBoostPad(gRace, s);
    if (sBoostPadTexAnim.unk0 == NULL) {
        void *p = TexAnim_Load(Hash_0200e2c0(data_02103d8c), Hash_0200e2c0(data_02103da0), Make_0200e2c0(-1));
        sBoostPadTexAnim.unk0 = p;
        sBoostPadTexAnim.unk4 = 0;
        sBoostPadTexAnim.unk8 = p;
        s->unk40->unk78 = sBoostPadTexAnimState;
        s->unk58 = 1;
    } else {
        s->unk58 = 0;
    }
    RenderList_Add(gRenderList, s->unk40, 1);
    s->unk40->unk44 = 0x133;
    return TRUE;
}

#pragma thumb reset
