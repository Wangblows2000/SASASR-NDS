#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } Hash_0202fdf4;
extern void *data_027e0060;
extern char data_02106c70[];
extern char data_02106c78[];
extern char data_02106c68[];
extern char data_02106cb4[];
extern char data_02106c80[];
extern char data_02106c90[];
extern char data_02106cf4[];
extern char data_02106cc0[];
extern char data_02106d48[];
extern char data_02106c88[];
extern char data_02106d14[];
extern char data_02106d04[];
extern char data_02106c60[];
extern char data_02106c58[];
extern char data_02106ce4[];
extern char data_02106ccc[];
extern char data_02106cd8[];
extern char data_02106d34[];
extern char data_02106ca8[];
extern char data_02106c9c[];
void Track_Create(void);
void Racer_Create(void);
void Prop_Create(void);
void Projectile_Create(void);
void Pickup_Create(void);
void BoostPad_Create(void);
void ReplayCamera_Create(void);
void PointLight_Create(void);
void DirectionalLight_Create(void);
void Debris_Create(void);
void LevelProperties_Create(void);
void TriggerLocator_Create(void);
void Gate_Create(void);
void Trap_Create(void);
void JumpLauncher_Create(void);
void JumpTarget_Create(void);
void Collectible_Create(void);
void MissionEndMarker_Create(void);
void Firework_Create(void);
void ASFXProp_Create(void);
u32 NameHash_FromString(Hash_0202fdf4 *h, const char *s);
void EntityManager_RegisterType(void *, Hash_0202fdf4, void (*)(void), BOOL);

static inline void Reg_0202fdf4(const char *s, void (*fn)(void), BOOL flag) {
    Hash_0202fdf4 h;
    h.v = NameHash_FromString(&h, s);
    EntityManager_RegisterType(data_027e0060, h, fn, flag);
}

void Race_RegisterEntityTypes(void) {
    Reg_0202fdf4(data_02106c70, Track_Create, FALSE);
    Reg_0202fdf4(data_02106c78, Racer_Create, FALSE);
    Reg_0202fdf4(data_02106c68, Prop_Create, FALSE);
    Reg_0202fdf4(data_02106cb4, Projectile_Create, FALSE);
    Reg_0202fdf4(data_02106c80, Pickup_Create, FALSE);
    Reg_0202fdf4(data_02106c90, BoostPad_Create, FALSE);
    Reg_0202fdf4(data_02106cf4, ReplayCamera_Create, TRUE);
    Reg_0202fdf4(data_02106cc0, PointLight_Create, TRUE);
    Reg_0202fdf4(data_02106d48, DirectionalLight_Create, TRUE);
    Reg_0202fdf4(data_02106c88, Debris_Create, FALSE);
    Reg_0202fdf4(data_02106d14, LevelProperties_Create, TRUE);
    Reg_0202fdf4(data_02106d04, TriggerLocator_Create, TRUE);
    Reg_0202fdf4(data_02106c60, Gate_Create, FALSE);
    Reg_0202fdf4(data_02106c58, Trap_Create, FALSE);
    Reg_0202fdf4(data_02106ce4, JumpLauncher_Create, TRUE);
    Reg_0202fdf4(data_02106ccc, JumpTarget_Create, TRUE);
    Reg_0202fdf4(data_02106cd8, Collectible_Create, FALSE);
    Reg_0202fdf4(data_02106d34, MissionEndMarker_Create, FALSE);
    Reg_0202fdf4(data_02106ca8, Firework_Create, FALSE);
    Reg_0202fdf4(data_02106c9c, ASFXProp_Create, FALSE);
}
#pragma thumb reset
