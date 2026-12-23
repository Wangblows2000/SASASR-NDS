#ifndef GAME_NETWORK_SIGNALSTRENGTHICON_H
#define GAME_NETWORK_SIGNALSTRENGTHICON_H

#include <nitro/types.h>
#include "base.h"

typedef struct AnimatedSprite AnimatedSprite;
typedef struct SignalStrengthIcon SignalStrengthIcon;
typedef struct UnkObj_0200e1c4 UnkObj_0200e1c4;
typedef struct UnkObj_0200e20c UnkObj_0200e20c;
typedef struct UnkObj_0200e258 UnkObj_0200e258;
typedef struct UnkObj_0200e290 UnkObj_0200e290;
typedef struct UnkStruct_0200e114_SignalStrengthIcon_ctor UnkStruct_0200e114_SignalStrengthIcon_ctor;
typedef struct UnkStruct_0200e1c4 UnkStruct_0200e1c4;
typedef struct UnkStruct_0200e20c UnkStruct_0200e20c;
typedef struct UnkStruct_0200e258 UnkStruct_0200e258;
typedef struct UnkStruct_0200e290 UnkStruct_0200e290;

struct SignalStrengthIcon {
    /* 000 */ void *unk_0;
    /* 004 */ u8 pad_4[0xc];
    /* 010 */ AnimatedSprite *sprite;  /* frame = signal level, NetManager_GetLinkLevel */
};

struct UnkObj_0200e258 {
    void (**vt)();
};

struct UnkStruct_0200e258 {
    void *vt;
    u8 pad4[0xc];
    UnkObj_0200e258 *f10;
};

struct UnkObj_0200e290 {
    void (**vt)();
};

struct UnkStruct_0200e290 {
    void *vt;
    u8 pad4[0xc];
    UnkObj_0200e290 *f10;
};

struct UnkObj_0200e20c {
    void (**vt)(struct UnkObj_0200e20c *);
    u8 pad4[0x24];
    u8 f28;
};

struct UnkStruct_0200e20c {
    void *vt;
    u8 pad4[0xc];
    UnkObj_0200e20c *f10;
};

struct UnkObj_0200e1c4 {
    void (**vt)(struct UnkObj_0200e1c4 *);
    u8 pad4[0x24];
    u8 f28;
};

struct UnkStruct_0200e1c4 {
    void *vt;
    u8 pad4[0xc];
    UnkObj_0200e1c4 *f10;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 SignalStrengthIcon_vtable[];
extern char data_02103c9c[];
extern char data_02103cbc[];
extern char data_02103cec[];
extern char data_02103d08[];

UnkStruct_0200e114_SignalStrengthIcon_ctor *SignalStrengthIcon_ctor(UnkStruct_0200e114_SignalStrengthIcon_ctor *self);
UnkStruct_0200e1c4 *SignalStrengthIcon_dtor(UnkStruct_0200e1c4 *p);
UnkStruct_0200e20c *SignalStrengthIcon_deletingDtor(UnkStruct_0200e20c *p);
void SignalStrengthIcon_Draw(UnkStruct_0200e258 *p);
void SignalStrengthIcon_DrawOnLoadingScreen(UnkStruct_0200e290 *p);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_SIGNALSTRENGTHICON_H */
