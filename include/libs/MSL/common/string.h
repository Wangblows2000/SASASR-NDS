#ifndef LIBS_MSL_COMMON_STRING_H
#define LIBS_MSL_COMMON_STRING_H

#include <nitro/types.h>
#include "base.h"

#define STRING_KEY_SEED          0x04c11db7     /* start value of Hash_Lookup2 in ScriptOp_ToHash */

#ifdef __cplusplus
extern "C" {
#endif

u32 strlen(const char *s);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, u32 n);
char *strcat(char *dst, const char *src);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, u32 n);
char *strchr(const char *s, int c);
char *strrchr(const char *s, int c);
u32 strcspn(const char *s, const char *set);
char *strstr(const char *s, const char *pat);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MSL_COMMON_STRING_H */
