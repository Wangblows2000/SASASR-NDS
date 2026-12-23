// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Sub_02015484 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02015484 {
    u8 pad0[8];
    Sub_02015484 *f8;
    u8 padc[0x1410 - 0xc];
    u8 f1410;
    u8 f1411;
    u8 f1412;
};

struct Ent_02015484 {
    u8 name[10];
    u8 fa;
    u8 padb[0x14 - 0xb];
};

struct Save_02015484 {
    u8 pad0[0x368];
    Ent_02015484 ents[8];
};

extern "C" {
extern G_02015484 *gGameData;
bool FriendRoster_SetFriendName(Save_02015484 *o, s32 slot, const u16 *name, BOOL force);
}

static inline BOOL StrDiff_02015484(const u8 *a, const u8 *b)
{
    do {
        if (*a++ != *b++) {
            return TRUE;
        }
    } while (*a != 0);
    return (*a != *b) ? TRUE : FALSE;
}

static inline void Dirty_02015484(void)
{
    if (!gGameData->f1410) {
        gGameData->f8->Refresh();
    }
    if (!gGameData->f1410) {
        gGameData->f1412 = 1;
    }
}
#pragma thumb on

bool FriendRoster_SetFriendName(Save_02015484 *o, s32 slot, const u16 *name, BOOL force)
{
    bool ret = false;

    if (name != 0) {
        u8 buf[12] = {0};
        for (u8 i = 0; i < 11; i++) {
            buf[i] = name[i];
        }
        if (o->ents[slot].name[0] == 0 || force || StrDiff_02015484(buf, o->ents[slot].name)) {
            ret = true;
            for (u8 i = 0; i < 10; i++) {
                if ((o->ents[slot].name[i] = buf[i]) == 0) {
                    break;
                }
            }
            Dirty_02015484();
        }
    } else if (force) {
        o->ents[slot].name[0] = 0;
        Dirty_02015484();
    }
    o->ents[slot].fa = 0;
    return ret;
}

#pragma thumb reset
