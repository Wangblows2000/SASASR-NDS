#ifndef W44_RESDICT_H
#define W44_RESDICT_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* G3D-style resource dictionary: header at +0, entry table at ofsEntry */
typedef struct {
    u8 revision;
    u8 numEntry;
    u16 sizeDictBlk;
    u16 dummy;
    u16 ofsEntry;
} W44ResDict;

typedef struct {
    u16 sizeUnit;
    u16 sizeHeader;
    u8 data[4];
} W44ResDictEntry;

static inline void *W44_DictByIdx(const W44ResDict *dict, u32 idx) {
    if (dict != NULL && idx < dict->numEntry) {
        const W44ResDictEntry *e = (const W44ResDictEntry *)((const u8 *)dict + dict->ofsEntry);
        return (void *)((u8 *)e + 4 + e->sizeUnit * idx);
    }
    return NULL;
}

static inline void *W44_DictNameByIdx(const W44ResDict *dict, u32 idx) {
    if (dict != NULL && idx < dict->numEntry) {
        const W44ResDictEntry *e = (const W44ResDictEntry *)((const u8 *)dict + dict->ofsEntry);
        return (void *)((u8 *)e + e->sizeHeader + idx * 16);
    }
    return NULL;
}

#ifdef __cplusplus
}
#endif

#endif
