#ifndef LIBS_DWC_RANKING_DWC_GAMESTATS2_H
#define LIBS_DWC_RANKING_DWC_GAMESTATS2_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/friend/dwc_friend.h"

typedef struct DWCGamestats2HashInput DWCGamestats2HashInput;
typedef struct DWCGamestats2Work DWCGamestats2Work;
typedef struct UnkHex_0208e52c UnkHex_0208e52c;
typedef struct UnkStr20_0208e52c UnkStr20_0208e52c;

#define DWC_GP_STATUS_SEPARATOR '/'   /* 2f, "/SCM/3/SCN/1/VER/90/LCK/0" */

struct DWCGamestats2HashInput {
    /* 000 */ char key [0x14];
    /* 014 */ u8 challenge[0x20];
};

struct UnkHex_0208e52c { char s[17]; };

struct UnkStr20_0208e52c { char s[20]; };

#ifdef __cplusplus
extern "C" {
#endif

extern UnkHex_0208e52c data_020fdef4;
extern UnkHex_0208e52c data_020fdf08;
extern char *sServerUrl_dwc_gamestats2;
extern DWCGamestats2Work sWork_dwc_gamestats2;
extern char data_0210e9f4[];
extern UnkStr20_0208e52c data_0210ea14;
extern char sHash_dwc_gamestats2[];
extern char data_0210ea84[];
extern char data_0210ea8c[];
extern char data_0210ea94[];
extern char data_0210eabc[];
extern char data_0210eae0[];
extern char data_0210eb08[];
extern char data_0210eb10[];
extern char data_0210eb14[];
extern char data_0210eb1c[];
extern char data_0210eb38[];
extern char data_0210eb64[];
extern u8 sRandValue_dwc_gamestats2[];

u32 DWCi_Gamestats2GetEncodedLength(u32 x);
void DWCi_Gamestats2SeedRand(s32 p0);
u8 DWCi_Gamestats2GetRandByte(void);
BOOL DWCi_Gamestats2SetKey(const char *name, const char *key, u32 a2, u32 a3, u32 mask, u32 a5);
BOOL DWCi_Gamestats2CheckResponse(u8 *buf, s32 len);
void DWCi_Gamestats2ProgressCallback(void);
void DWCi_Gamestats2CompletedCallback(u8 *buf, s32 len, s32 err);
s32 DWCi_Gamestats2EncodeData(char *out, u8 *a, s32 alen, u8 *b, u32 blen);
void DWCi_Gamestats2Initialize(s32 mode, u8 *cfg);
void DWCi_Gamestats2SetError(void);
s32 DWCi_Gamestats2Process(void);
void DWCi_Gamestats2Cancel(void);
void DWCi_Gamestats2Shutdown(void);
s32 DWCi_Gamestats2GetResponse(u8 *p0);
s32 DWCi_Gamestats2StartRequest(char *host, char *path, u8 *data, s32 len, BOOL (*cb)(void *, s32), BOOL flag);
s32 DWCi_Gamestats2RequestAsync(s32 a, s32 b, s32 c, s32 d, s32 e);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_RANKING_DWC_GAMESTATS2_H */
