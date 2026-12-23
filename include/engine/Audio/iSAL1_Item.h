#ifndef ENGINE_AUDIO_ISAL1_ITEM_H
#define ENGINE_AUDIO_ISAL1_ITEM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Statics_020ebf04 Statics_020ebf04;
typedef struct UnkObj_02058efc UnkObj_02058efc;
typedef struct iSAL1_Item iSAL1_Item;
typedef struct iSAL1_ItemRecord iSAL1_ItemRecord;

struct iSAL1_Item {
    /* 000 */ void **vtable;
    /* 004 */ char name [0x20];
    /* 024 */ u32 id;
    /* 028 */ u32 typeId;  /* hash of the class name */
    /* 02c */ u32 elapsedMs;  /* seg20 */
};

struct iSAL1_ItemRecord {
    /* 000 */ char name [0x20];
    /* 020 */ u8 id[4];  /* copied byte by byte */
    /* 024 */ u8 typeId[4];
};

struct Statics_020ebf04 {
    fx32 degToRad, full, two, pi;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebf04 sAngleConstants_iSAL1_Item;
extern u8 iSAL1_Item_vtable[];
extern u8 data_0210970c[];

UnkObj_02058efc *iSAL1_Item_ctorName(UnkObj_02058efc *o, s32 a);
void iSAL1_Item_ctorId(u8 *o, s32 a);
void iSAL1_Item_dtor(u8 *p0);
s32 iSAL1_Item_deletingDtor(u8 *p0);
void iSAL1_Item_dtorBase(u8 *p0);
s32 iSAL1_Item_SetName(u8 *p0, s32 p1);
s32 iSAL1_Item_SetId(u8 *p0, s32 p1);
s32 iSAL1_Item_GetId(u8 *p0);
s32 iSAL1_Item_GetName(s32 p0);
s32 iSAL1_Item_GetTypeId(u8 *p0);
s32 iSAL1_Item_Update(u8 *p0, s32 p1);
s32 iSAL1_Item_Serialise(iSAL1_Item *o, void **out, s32 *size);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL1_ITEM_H */
