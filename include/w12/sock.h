#ifndef W12_SOCK_H
#define W12_SOCK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct UnkStruct_02117860 UnkStruct_02117860;
struct UnkStruct_02117860 {
    u32 unk0;
    void (*cb)(u32);
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 rest : 26;
    UnkStruct_02117860 *self;
    u8 *(*alloc)(UnkStruct_02117860 *, u32, u32);
    void (*free)(UnkStruct_02117860 *, void *);
    void *(*heapAlloc)(u32, u32, u32);
    u32 heapArg;
    void (*fn20)(void *, u32, void *);
    void *unk24;
    void *unk28;
    void *unk2c;
    u8 pad30[0x3c - 0x30];
    u32 unk3c;
    u8 pad40[0x5c8 - 0x40];
    u16 unk5c8;
};

extern UnkStruct_02117860 sWFSiWork;
extern u8 gWfsPacketReceived;

#ifdef __cplusplus
}
#endif
#endif
