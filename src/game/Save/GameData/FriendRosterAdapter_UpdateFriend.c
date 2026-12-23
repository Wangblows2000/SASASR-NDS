// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w5/savecls.h>
typedef struct { u64 v; u8 pad[0xc]; } UnkStruct_0201657c_e;
typedef struct {
    u8 pad0[0x40];
    u8 ents[0x40][0xc];
    u8 pad340[0x360 - 0x340];
    UnkStruct_0201657c_e tab[1];
} UnkStruct_0201657c_o;
typedef struct { u32 pad0; UnkStruct_0201657c_o *obj; } UnkStruct_0201657c;
extern "C" void FriendRoster_SetFriendName(UnkStruct_0201657c_o *o, u32 idx, BOOL f, int z);
extern "C" u64 DWC_GetFriendKey(void *e);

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
