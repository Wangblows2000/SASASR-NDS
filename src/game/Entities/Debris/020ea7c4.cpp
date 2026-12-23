// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02103e60-0x02103eec
#include <sinit/hash.hpp>

#pragma thumb on

/* Type name string, then the two header words of the vtable that follows it. */
template <int N> struct NameAndVtHeader {
    char name[N];
    s32 offsetToTop;
    u32 rtti;
};

extern "C" {
void Debris_dtor(void);
void Debris_deletingDtor(void);
void Debris_Update(void);
void Debris_Init(void);
void Debris_GetTypeHash(void);
void Entity_Draw(void);
void Entity_SetIntProperty(void);
void Entity_SetFixedProperty(void);
void Entity_SetVectorProperty(void);
void Entity_SetColourProperty(void);
void Debris_SetEnumProperty(void);
void Debris_SetBoolProperty(void);
void Entity_SetStringProperty(void);
void Debris_PostInit(void);
void Entity_SetVisible(void);

extern const Hash kDebrisPropCone;
extern const Hash kDebrisPropClampToGround;
extern const Hash kDebrisPropDestructible;
extern const Hash kDebrisPropType;

NameAndVtHeader<8> data_02103e70 = { "Debris", 0, 0 };
const Hash kDebrisPropType("Type");
const Hash kDebrisPropDestructible("Destructible");
const Hash kDebrisPropClampToGround("ClampToGround");
const Hash kDebrisPropCone("Cone");
VFunc Debris_vtable[] = { /* vtable */
    Debris_dtor,
    Debris_deletingDtor,
    Debris_Update,
    Debris_Init,
    Debris_GetTypeHash,
    Entity_Draw,
    Entity_SetIntProperty,
    Entity_SetFixedProperty,
    Entity_SetVectorProperty,
    Entity_SetColourProperty,
    Debris_SetEnumProperty,
    Debris_SetBoolProperty,
    Entity_SetStringProperty,
    Debris_PostInit,
    Entity_SetVisible,
};
}
