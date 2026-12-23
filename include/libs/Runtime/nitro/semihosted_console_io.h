#ifndef LIBS_RUNTIME_NITRO_SEMIHOSTED_CONSOLE_IO_H
#define LIBS_RUNTIME_NITRO_SEMIHOSTED_CONSOLE_IO_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void sys_writec(void);
void sys_write0(void);
s32 sys_readc(void);
void sys_exit(void);
int __read_console(void *unused, u8 *buf, u32 *len);
int __write_console(void *unused, u8 *buf, u32 *len);
s32 __close_console(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_RUNTIME_NITRO_SEMIHOSTED_CONSOLE_IO_H */
