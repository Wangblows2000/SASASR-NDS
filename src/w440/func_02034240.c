#include <nitro/types.h>

typedef struct {
    u32 w[0x12];
} File_02034240;

typedef struct {
    u8 pad0[0x10];
    u32 len;
    char name[0x80];
} Entry_02034240;

typedef struct {
    u8 pad0[0x1c];
    char **names;
    s32 count;
} List_02034240;

extern const char data_02107188[];
extern const char data_02107190[];
extern const char data_0210719c[];

void func_020cb280(File_02034240 *f);
BOOL func_020cb630(File_02034240 *f, const char *path);
BOOL func_020cb63c(File_02034240 *f, Entry_02034240 *e);
BOOL func_020cb594(File_02034240 *f);
void *func_02038338(u32 size);
char *func_020dac5c(char *d, const char *s);
int func_020dad98(const char *a, const char *b);

#pragma thumb on

void func_02034240(List_02034240 *self)
{
    File_02034240 dir;
    Entry_02034240 ent;
    s32 i;

    self->count = 0;
    func_020cb280(&dir);
    func_020cb630(&dir, data_02107188);
    while (func_020cb63c(&dir, &ent)) {
        self->count++;
    }
    func_020cb594(&dir);
    self->names = (char **)func_02038338(self->count * 4);
    i = 0;
    while (func_020cb63c(&dir, &ent)) {
        self->names[i] = (char *)func_02038338(ent.len + 1);
        func_020dac5c(self->names[i], ent.name);
        i++;
    }
    for (i = 0; i < self->count; i++) {
        if (i > 0 && func_020dad98(self->names[i], data_02107190) == 0) {
            char *t = self->names[i];
            self->names[i] = self->names[0];
            self->names[0] = t;
            break;
        }
    }
    {
        const char *name = data_0210719c;
        for (i = 0; i < self->count; i++) {
            if (func_020dad98(self->names[i], name) == 0) {
                s32 last = self->count - 1;
                self->names[i] = self->names[last];
                self->count--;
                return;
            }
        }
    }
}

#pragma thumb reset
