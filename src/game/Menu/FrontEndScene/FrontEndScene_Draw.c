#include <w12/sndset.h>

#pragma thumb on

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} UnkStruct_02049398_vec;

typedef struct {
    UnkStruct_sndset s;
    u8 pad1a0[0x1d8 - sizeof(UnkStruct_sndset)];
    u32 unk1d8;
    UnkStruct_02049398_vec at;
    UnkStruct_02049398_vec pos;
    UnkStruct_02049398_vec up;
} UnkStruct_02049398;

typedef struct {
    u8 pad0[8];
    u32 unk8;
} UnkStruct_027e0098;

typedef struct {
    u8 pad0[0x40];
    UnkStruct_02049398_vec pos;
    UnkStruct_02049398_vec up;
    UnkStruct_02049398_vec at;
} UnkStruct_02126304;

typedef struct {
    u8 pad0[0x7c];
    u32 unk7c;
} UnkStruct_02126184;

extern u8 gDisplaySwapped;
extern UnkStruct_027e0098 *gDisplay;
extern UnkStruct_02126304 data_02126304;
extern u8 data_02126150[];
extern UnkStruct_02126184 data_02126184;
void Display_UpdateProjection(UnkStruct_027e0098 *);
void MTX_LookAt(const UnkStruct_02049398_vec *, const UnkStruct_02049398_vec *, const UnkStruct_02049398_vec *, void *);
void FrontEndModel_unk_0204a00c(UnkStruct_sndset_item *);

static inline void setCamera(UnkStruct_02049398 *o) {
    UnkStruct_02049398_vec *at = &o->at;
    UnkStruct_02049398_vec *up = &o->up;
    UnkStruct_02049398_vec *pos = &o->pos;
    data_02126304.pos.x = pos->x;
    data_02126304.pos.y = pos->y;
    data_02126304.pos.z = pos->z;
    data_02126304.up.x = up->x;
    data_02126304.up.y = up->y;
    data_02126304.up.z = up->z;
    data_02126304.at.x = at->x;
    data_02126304.at.y = at->y;
    data_02126304.at.z = at->z;
    MTX_LookAt(pos, up, at, data_02126150);
}

void FrontEndScene_Draw(UnkStruct_02049398 *o) {
    s32 i;
    if (gDisplaySwapped == 0 && o->s.count > 0) {
        UnkStruct_027e0098 *cam = gDisplay;
        cam->unk8 = o->unk1d8;
        Display_UpdateProjection(cam);
        setCamera(o);
        data_02126184.unk7c &= ~0xe8;
        for (i = 0; i < 2; i++) {
            if (o->s.used[i]) {
                FrontEndModel_unk_0204a00c(&o->s.items[i]);
            }
        }
    }
}

#pragma thumb reset
