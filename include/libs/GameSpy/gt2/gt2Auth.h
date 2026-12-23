#ifndef LIBS_GAMESPY_GT2_GT2AUTH_H
#define LIBS_GAMESPY_GT2_GT2AUTH_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern char data_021116f4[];

BOOL gti2VerifyChallenge(const u8 *p);
u8 *gti2GetChallenge(u8 *p);
u8 *gti2GetResponse(u8 *out, const u8 *key);
BOOL gti2CheckResponse(const u8 *a, const u8 *b);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GT2_GT2AUTH_H */
