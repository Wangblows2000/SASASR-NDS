#ifndef LIBS_NITROSDK_WFS_WFS_PARENT_ROM_H
#define LIBS_NITROSDK_WFS_WFS_PARENT_ROM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/mi/mi_cache.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct FSFile FSFile;
typedef struct MICache MICache;
typedef struct MIDevice MIDevice;
typedef struct OSMessageQueue OSMessageQueue;
typedef struct OSThread OSThread;
typedef struct WFSParentContext WFSParentContext;
typedef struct WFSRomReader WFSRomReader;

struct MIDevice {
    /* 000 */ void *userdata;
    /* 004 */ void (*Read)(void *userdata, void *buffer, u32 offset, u32 length);
    /* 008 */ void (*Write)(void *userdata, const void *buffer, u32 offset, u32 length);  /* not called here; 020dde40 fills it */
};

struct WFSRomReader {
    /* 000 */ u32 unk_0;
    /* 004 */ MIDevice device;  /* userData = the reader itself */
    /* 010 */ FSFile file;  /* whole ROM, 48 bytes */
    /* 058 */ MICache cache;  /* 1c bytes, pages of 400 */
    /* 074 */ u8 cachePages[0x2060];  /* 8 pages and their nodes */
    /* 20d4 */ OSMessageQueue queue;  /* 20 bytes */
    /* 20f4 */ OSMessage message[1];  /* 1 = load pages, 0 = end */
    /* 20f8 */ OSThread thread;  /* c0 bytes, priority 15 */
    /* 21b8 */ u8 stack[0x1000];
};

#ifdef __cplusplus
extern "C" {
#endif

u32 WFSi_ReadRomDevice(u8 *p, void *dst, u32 off, u32 n);
s32 WFSi_WriteRomDevice(void);
void WFSi_RomCacheThread(u8 *p);
void WFSi_RomCacheHook(s32 p0, u8 *p1);
BOOL WFS_AttachParentTable(WFSParentContext *o, const char *path, BOOL flag);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WFS_WFS_PARENT_ROM_H */
