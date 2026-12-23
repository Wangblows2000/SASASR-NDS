#ifndef LIBS_GAMESPY_GP_GPIUNIQUE_H
#define LIBS_GAMESPY_GP_GPIUNIQUE_H

#include <nitro/types.h>
#include "base.h"

typedef struct GPIOperation GPIOperation;


#ifdef __cplusplus
extern "C" {
#endif

extern char data_021114a0[];
extern char data_021114a8[];
extern char data_021114d8[];
extern char data_021114e8[];

int gpiProcessRegisterUniqueNick(u8 **p, GPIOperation *r, const char *s);
int gpiProcessRegisterCdKey(u8 **p, GPIOperation *r, const char *s);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPIUNIQUE_H */
