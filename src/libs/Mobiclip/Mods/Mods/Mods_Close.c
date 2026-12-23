#include <nitro/types.h>

void ModsDecoder_dtor(void *p);
void ModsDecoder_Free(void *p);

static inline void Delete_0205f550(void *p) {
    if (p != NULL) {
        ModsDecoder_dtor(p);
        ModsDecoder_Free(p);
    }
}

void Mods_Close(void *p) {
    if (p != NULL) {
        Delete_0205f550(p);
    }
}
