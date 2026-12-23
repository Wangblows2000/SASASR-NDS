#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 velX;
    s32 velY;
    s32 velZ;
    s32 curX;
    s32 curY;
    s32 curZ;
    s32 dstX;
    s32 dstY;
    s32 dstZ;
} UnkStruct_02049440;

void FrontEndTween_Update(UnkStruct_02049440 *o) {
    if (o->velX != 0 || o->velY != 0 || o->velZ != 0) {
        if ((o->velX > 0 && o->dstX - o->curX > o->velX) || (o->velX < 0 && o->dstX - o->curX < o->velX)) {
            o->curX += o->velX;
        } else {
            o->curX = o->dstX;
            o->velX = 0;
        }
        if ((o->velY > 0 && o->dstY - o->curY > o->velY) || (o->velY < 0 && o->dstY - o->curY < o->velY)) {
            o->curY += o->velY;
        } else {
            o->curY = o->dstY;
            o->velY = 0;
        }
        if ((o->velZ > 0 && o->dstZ - o->curZ > o->velZ) || (o->velZ < 0 && o->dstZ - o->curZ < o->velZ)) {
            o->curX += o->velZ;
        } else {
            o->curZ = o->dstZ;
            o->velZ = 0;
        }
    }
}

#pragma thumb reset
