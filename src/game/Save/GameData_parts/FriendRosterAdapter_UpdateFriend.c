// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
extern "C" {
typedef struct {
    s32 result;
    u32 pad4;
    void *obj;         /* 0x08 */
    u32 padc;
    u8 data10[0x48];
    u8 pad58[0x1410 - 0x58];
    u8 flag;           /* 0x1410 */
    u8 pad1411;
    u8 dirty;          /* 0x1412 */
    u8 pad1413;
    u32 arg;           /* 0x1414 */
    u32 slots[3];      /* 0x1418 */
    u32 slots2[0x18];  /* 0x1424 */
    u8 cur;            /* 0x1484 */
    u8 cur2;           /* 0x1485 */
} UnkStruct_Save;
}
extern "C" {
struct UnkClass_SaveObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BOOL v4();
    virtual void v5();
    virtual void v6();
};
extern UnkStruct_Save *gGameData;
static inline void SaveObj_Flush(void) {
    UnkStruct_Save *s = gGameData;
    if (s->flag == 0) {
        ((UnkClass_SaveObj *)s->obj)->v6();
    }
}
static inline void SetBit(u8 *bits, int i, int n) {
    if (i < n) {
        bits[(u32)i >> 3] |= (u8)(1 << (i & 7));
    }
    SaveObj_Flush();
}
}
typedef struct { u64 v; u8 pad[0xc]; } UnkStruct_0201657c_e;
typedef struct {
    u8 pad0[0x40];
    u8 ents[0x40][0xc];
    u8 pad340[0x360 - 0x340];
    UnkStruct_0201657c_e tab[1];
} UnkStruct_0201657c_o;
typedef struct { u32 pad0; UnkStruct_0201657c_o *obj; } UnkStruct_0201657c;
extern "C" void FriendRoster_SetFriendName(UnkStruct_0201657c_o *o, u32 idx, BOOL f, int z);
#ifdef PLATFORM_DC
static inline u64 DWC_GetFriendKey(void *e) { return 0; } /* no WFC library, no friend keys */
#else
extern "C" u64 DWC_GetFriendKey(void *e);
#endif

#pragma thumb on
extern "C" void FriendRosterAdapter_UpdateFriend(UnkStruct_0201657c *p, u32 idx, BOOL f) {
    UnkStruct_0201657c_o *o = p->obj;
    UnkStruct_0201657c_e *e;
    if (f) FriendRoster_SetFriendName(o, idx, f, 0);
    if (o->tab[idx].v == 0) {
        o->tab[idx].v = DWC_GetFriendKey(o->ents[idx]);
        if (o->tab[idx].v != 0) {
            SaveObj_Flush();
            if (gGameData->flag == 0) gGameData->dirty = 1;
        }
    }
}
#pragma thumb reset
