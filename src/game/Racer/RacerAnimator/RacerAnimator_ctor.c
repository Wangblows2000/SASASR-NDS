// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

typedef struct {
    UnkStruct_Handle4 key;
    u32 val;
} UnkEnt_0202df30;

typedef struct {
    u8 pad0[0x40];
    struct { u8 pad[0x10]; void *f10; } *f40;
    u8 pad44[0x834 - 0x44];
    s32 f834;
    u8 pad838[4];
    s32 f83c;
    u8 pad840[0xc51 - 0x840];
    u8 bc51;
} UnkParam_0202df30;

typedef struct {
    UnkEnt_0202df30 ents[32];
    UnkParam_0202df30 *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
    u8 b118;
    u8 b119;
    u8 b11a;
    u8 b11b;
} UnkObj_0202df30;

typedef struct {
    s32 f0;
    void **f4;
} UnkGlob_0202df30;

typedef struct { const char *name; u8 pad[0x14]; } UnkTab_0202df30;
typedef struct { u8 pad[0xbcd]; u8 bbcd; } UnkG64_0202df30;

extern UnkGlob_0202df30 sSharedAnimBuffers;
extern u8 sSharedAnimBufferUsed[];
extern u32 kSharedAnimBufferSizes[];
extern UnkTab_0202df30 kCharacters[];
extern u8 sRacerAnimKeys[];
extern UnkG64_0202df30 *gGameData;
extern s32 kRacerAnimPriority[];
extern char data_021068e8[];
extern char data_021068f8[];
extern char data_0210690c[];
extern char data_02106920[];
extern char data_0210692c[];
extern char data_02106940[];
extern char data_02106950[];
extern char data_02106960[];
extern char data_02106974[];
extern char data_02106984[];
extern char data_0210699c[];
extern char data_021069ac[];
extern char data_021069bc[];
extern char data_021069cc[];
extern char data_021069d8[];

extern "C" void *_Znam(u32 size);
extern "C" u32 NameHash_FromString(void *h, const char *s);
static inline UnkStruct_Handle4 Hash_0202df30(const char *s)
{
    UnkStruct_Handle4 r;
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, s);
    r = h;
    return r;
}
extern "C" void MI_CpuCopy8(const void *src, void *dst, u32 size);
extern "C" u32 ModelAnim_LoadIfPresent(UnkStruct_Handle4 a, UnkStruct_Handle4 b, u32 c, u32 d);
extern "C" void Model_CreateAnimPlayer(void *);
extern "C" void AnimPlayer_SetDefault(void *, u32, s32, s32);

#pragma thumb on
static inline UnkStruct_Handle4 Hash1_0202df30(const char *s)
{
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, s);
    return h;
}
static inline UnkStruct_Handle4 NoHash_0202df30(void)
{
    UnkStruct_Handle4 k;
    k.v = -1;
    return k;
}

static inline void LoadEnt_0202df30(UnkEnt_0202df30 *e, UnkStruct_Handle4 bank, BOOL flag)
{
    e->val = ModelAnim_LoadIfPresent(bank, e->key, NoHash_0202df30().v, flag);
}

extern "C" UnkObj_0202df30 *RacerAnimator_ctor(UnkObj_0202df30 *o, UnkParam_0202df30 *p)
{
    UnkStruct_Handle4 bank;
    UnkEnt_0202df30 *e;
    s32 n;
    s32 i;
    BOOL flag;
    s32 t;
    UnkEnt_0202df30 *it;

    it = o->ents;
    do {
        it->key.v = -1;
    } while (++it < &o->ents[32]);
    o->f100 = p;
    o->f114 = 0;
    o->b11a = 0;
    o->b118 = 0;
    o->b11b = 0;
    if (sSharedAnimBuffers.f4 == NULL) {
        sSharedAnimBuffers.f4 = (void **)_Znam(0x20);
        for (i = 0; i < 8; i++) {
            sSharedAnimBuffers.f4[i] = _Znam(kSharedAnimBufferSizes[i]);
            sSharedAnimBufferUsed[i] = 0;
        }
        o->b119 = 1;
    } else {
        o->b119 = 0;
    }
    bank.v = NameHash_FromString(&bank, kCharacters[p->f83c].name);
    MI_CpuCopy8(sRacerAnimKeys, o, 0x100);
    n = gGameData->bbcd ? 0x14 : 0x1f;
    for (i = 0; i <= n; i++) {
        flag = TRUE;
        if (i >= 0x19) {
            flag = FALSE;
        }
        if (o->f100->bc51 && (u32)(i - 0x16) <= 1) {
            flag = FALSE;
        } else if (!o->f100->bc51 && i == 0x17) {
            flag = FALSE;
        }
        t = kRacerAnimPriority[i];
        if (t != 7 && t != 6) {
            if (t == 1 && o->f100->f834 != 0) {
                o->ents[i].val = 0;
            } else {
                e = &o->ents[i];
                e->val = ModelAnim_LoadIfPresent(bank, e->key, -1, flag);
            }
        } else {
            o->ents[i].val = 0;
            switch (o->f100->f83c) {
            case 10:
                switch (i) {
                case 0x15:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_021068e8), -1, flag);
                    break;
                case 0x16:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_021068f8), -1, flag);
                    break;
                case 0x17:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_0210690c), -1, flag);
                    break;
                case 0x18:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_02106920), -1, flag);
                    break;
                case 0x1e:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_0210692c), -1, flag);
                    break;
                }
                break;
            case 0:
                if (i == 0x1d) {
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_02106940), -1, flag);
                }
                break;
            case 16:
                switch (i) {
                case 0x1e:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_02106950), -1, flag);
                    break;
                case 0x1f:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_02106960), -1, flag);
                    break;
                }
                break;
            case 3:
                switch (i) {
                case 0x1e:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_02106950), -1, flag);
                    break;
                case 0x1f:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_02106960), -1, flag);
                    break;
                }
                break;
            case 17:
                if (i == 0x1e) {
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_02106974), -1, flag);
                }
                break;
            case 7:
                switch (i) {
                case 0x1e:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_02106984), -1, flag);
                    break;
                case 0x1f:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_0210699c), -1, flag);
                    break;
                case 0x1d:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_021069ac), -1, flag);
                    break;
                }
                break;
            case 8:
                switch (i) {
                case 0x1e:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_02106974), -1, flag);
                    break;
                case 0x1f:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_021069bc), -1, flag);
                    break;
                }
                break;
            case 15:
                switch (i) {
                case 0x15:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_021068e8), -1, flag);
                    break;
                case 0x17:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash1_0202df30(data_02106920), Hash1_0202df30(data_021069cc).v, flag);
                    break;
                case 0x19:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_021068f8), -1, flag);
                    break;
                }
                break;
            case 5:
                switch (i) {
                case 0x1e:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_02106984), -1, flag);
                    break;
                case 0x1a:
                    o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_021069d8), -1, flag);
                    break;
                }
                break;
            }
            if (o->ents[i].val == 0) {
                LoadEnt_0202df30(&((UnkEnt_0202df30 *)o)[(u32)i], bank, flag);
            }
            if (o->ents[i].val == 0 && i == 0x15) {
                o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_021068f8), -1, flag);
            }
            if (o->ents[i].val == 0 && i == 0x17) {
                o->ents[i].val = ModelAnim_LoadIfPresent(bank, Hash_0202df30(data_0210690c), -1, flag);
            }
        }
    }
    for (i = n + 1; i < 32; i++) {
        o->ents[i].val = 0;
    }
    o->f104 = 0;
    o->f108 = 0xf;
    o->f10c = 0xf;
    if (o->ents[15].val != 0) {
        Model_CreateAnimPlayer(o->f100->f40);
        AnimPlayer_SetDefault(o->f100->f40->f10, o->ents[15].val, 0x1000, 0);
        o->f110 = 1;
    } else {
        o->f110 = 0;
    }
    return o;
}
#pragma thumb reset
