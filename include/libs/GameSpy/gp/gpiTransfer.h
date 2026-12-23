#ifndef LIBS_GAMESPY_GP_GPITRANSFER_H
#define LIBS_GAMESPY_GP_GPITRANSFER_H

#include <nitro/types.h>
#include "base.h"

typedef struct GPITransferID GPITransferID;

struct GPITransferID {
    /* 000 */ int profileid;
    /* 004 */ u32 count;
    /* 008 */ u32 time;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02111470[];
extern char data_02111474[];
extern char data_0211148c[];
extern char data_02111494[];

int gpiSendTransferReply(void *p, void *v, void *c, s32 n, const char *data);
void gpiHandleTransferMessage(void *p, void *c, u32 unused, const char *src);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPITRANSFER_H */
