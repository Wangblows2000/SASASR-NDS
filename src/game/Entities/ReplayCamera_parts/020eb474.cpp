// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02106d80-0x02106de4
#include <sinit/hash.hpp>

#pragma thumb on

/* Type name string, then the two header words of the vtable that follows it. */
template <int N> struct NameAndVtHeader {
    char name[N];
    s32 offsetToTop;
    u32 rtti;
};

extern "C" {
void ReplayCamera_dtor(void);
void ReplayCamera_deletingDtor(void);
void ReplayCamera_Update(void);
void ReplayCamera_Init(void);
void ReplayCamera_GetTypeHash(void);
void Entity_Draw(void);
void Entity_SetIntProperty(void);
void Entity_SetFixedProperty(void);
void Entity_SetVectorProperty(void);
void Entity_SetColourProperty(void);
void Entity_SetEnumProperty(void);
void ReplayCamera_SetBoolProperty(void);
void Entity_SetStringProperty(void);
void ReplayCamera_PostInit(void);
void Entity_SetVisible(void);

extern const Hash kIntroCamHash;

NameAndVtHeader<16> data_02106d84 = { "ReplayCamera", 0, 0 };
const Hash kIntroCamHash("IntroCam");
VFunc ReplayCamera_vtable[] = { /* vtable */
    ReplayCamera_dtor,
    ReplayCamera_deletingDtor,
    ReplayCamera_Update,
    ReplayCamera_Init,
    ReplayCamera_GetTypeHash,
    Entity_Draw,
    Entity_SetIntProperty,
    Entity_SetFixedProperty,
    Entity_SetVectorProperty,
    Entity_SetColourProperty,
    Entity_SetEnumProperty,
    ReplayCamera_SetBoolProperty,
    Entity_SetStringProperty,
    ReplayCamera_PostInit,
    Entity_SetVisible,
};
}
