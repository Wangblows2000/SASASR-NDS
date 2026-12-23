#ifndef LIBS_NITROSDK_WFS_WFS_FORMAT_H
#define LIBS_NITROSDK_WFS_WFS_FORMAT_H

#include <nitro/types.h>
#include "base.h"

typedef struct Alloc_020dca88 Alloc_020dca88;
typedef struct Reader_020dca88 Reader_020dca88;
typedef struct WFSTable WFSTable;

struct Reader_020dca88 {
    void *ctx;
    void (*read)(void *ctx, void *buf, u32 off, u32 size);
};

struct Alloc_020dca88 {
    void *ctx;
    u8 *(*alloc)(void *ctx, u32 size, u32 align);
};

#ifdef __cplusplus
extern "C" {
#endif

BOOL WFSi_BuildTable(WFSTable *s, Alloc_020dca88 *al, Reader_020dca88 *rd, u32 base, u32 off2);
void WFSi_ParseTable(WFSTable *s);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WFS_WFS_FORMAT_H */
