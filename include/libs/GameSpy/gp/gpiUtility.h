#ifndef LIBS_GAMESPY_GP_GPIUTILITY_H
#define LIBS_GAMESPY_GP_GPIUTILITY_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern char data_021114f0[];
extern char data_021114f8[];
extern char data_02111500[];
extern char data_0211150c[];
extern char data_02111514[];
extern char data_02111528[];
extern char data_02111560[];
extern char data_02111578[];
extern char data_02111590[];

void strzcpy(s32 p0, s32 p1, s32 p2);
BOOL gpiCheckForError(u8 **p, const char *s, s32 flag);
BOOL gpiValueForKey(const char *src, const char *key, char *dst, int n);
int gpiCheckSocketConnect(void *p, s32 sock, s32 *out);
int gpiReadKeyAndValue(u8 **p, const char *s, s32 *pos, char *key, char *val);
void gpiSetError(u8 *p0, s32 p1, s32 p2);
void gpiSetErrorString(u8 *p0, s32 p1);
void gpiEncodeString(const char *s, char *out);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPIUTILITY_H */
