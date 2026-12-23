#ifndef LIBS_GAMESPY_QR2_QR2REGKEYS_H
#define LIBS_GAMESPY_QR2_QR2REGKEYS_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern char *qr2_registered_key_list[];
extern char *data_021131c0;
extern char data_02113538[];
extern char data_02113550[];
extern char data_0211357c[];

BOOL qr2_internal_is_master_only_key(const char *s);
void qr2_register_keyA(s32 idx, char *s);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_QR2_QR2REGKEYS_H */
