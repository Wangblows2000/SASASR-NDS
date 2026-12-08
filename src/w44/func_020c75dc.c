#include <nitro/types.h>
#include <w44/sndfile.h>

#pragma thumb on

const char *func_020c75dc(int idx) {
    W44StrmFile *arc = data_02126df4;
    W44OfsTable *tbl = (W44OfsTable *)W44_Ofs(arc->symb, arc->symb->playerOfs);
    if (tbl == NULL) {
        return NULL;
    }
    if (idx < 0) {
        return NULL;
    }
    if (idx >= tbl->count) {
        return NULL;
    }
    return (const char *)W44_Ofs(arc->symb, tbl->ofs[idx]);
}

#pragma thumb reset
