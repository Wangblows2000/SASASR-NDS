#ifndef LIBS_DWC_GHTTP_DWC_GHTTP_H
#define LIBS_DWC_GHTTP_DWC_GHTTP_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkHdr_0208eeb0_DWCi_AddGHTTPRequest UnkHdr_0208eeb0_DWCi_AddGHTTPRequest;
typedef struct UnkStruct_0208ec38 UnkStruct_0208ec38;
typedef struct UnkStruct_0208ec8c UnkStruct_0208ec8c;
typedef struct UnkStruct_0208eeb0_DWCi_AddGHTTPRequest UnkStruct_0208eeb0_DWCi_AddGHTTPRequest;
typedef struct UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest;
typedef struct UnkStruct_0208ef38 UnkStruct_0208ef38;
typedef struct UnkStruct_0212040c UnkStruct_0212040c;

struct UnkStruct_0212040c { void *head; s32 count; };

struct UnkHdr_0208eeb0_DWCi_AddGHTTPRequest { u32 w[4]; };

struct UnkStruct_0208eeb0_DWCi_AddGHTTPRequest {
    UnkHdr_0208eeb0_DWCi_AddGHTTPRequest hdr;
    u32 unk10;
    u32 unk14;
    struct UnkStruct_0208eeb0_DWCi_AddGHTTPRequest *next;
};

struct UnkStruct_0208ef38 { u8 pad0[0x14]; s32 id; struct UnkStruct_0208ef38 *next; };

struct UnkStruct_0208ec38 {
    u32 unk0;
    void (*cb)(u32, u32, u32, u32);
    u32 unk8;
    s32 unkC;
    u32 unk10;
};

struct UnkStruct_0208ec8c {
    u32 unk0;
    u32 unk4;
    void (*cb)(u32, u32, u32, u32, u32, u32);
};

typedef void (*Cb_0208ecb0)(s32 a, s32 b, s32 err, void *arg);

struct UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest {
    u32 w[4];
    u32 unk10;
    u32 unk14;
    struct UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest *next;
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkStruct_0212040c sWork_dwc_ghttp;

BOOL DWC_InitGHTTP(void);
s32 DWC_ShutdownGHTTP(void);
s32 DWC_ProcessGHTTP(void);
BOOL DWCi_GHTTPCompletedCallback(u32 a0, u32 err, u32 a2, u32 a3, UnkStruct_0208ec38 *ctx);
void DWCi_GHTTPProgressCallback(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, UnkStruct_0208ec8c *ctx);
s32 DWCi_GetGHTTPDataEx(s32 a, s32 len, s32 c, u32 *d, s32 e, Cb_0208ecb0 cb, void *arg);
s32 DWC_GetGHTTPDataEx(s32 a, s32 b, s32 c, s32 e, s32 f, s32 g);
void DWC_CancelGHTTPRequest(s32 p0);
s32 DWCi_HandleGHTTPError(s32 err);
UnkStruct_0208eeb0_DWCi_AddGHTTPRequest *DWCi_AddGHTTPRequest(UnkHdr_0208eeb0_DWCi_AddGHTTPRequest *src);
void DWCi_RemoveGHTTPRequest(UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest *node);
UnkStruct_0208ef38 *DWCi_FindGHTTPRequest(s32 id);
void DWCi_RemoveAllGHTTPRequests(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_GHTTP_DWC_GHTTP_H */
