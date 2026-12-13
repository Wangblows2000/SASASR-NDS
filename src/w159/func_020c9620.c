// flags: -O2,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
#include <w46/card.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d86f4(void);
void func_020d6d2c(void *q);

void func_020c9620(s32 id, s32 mode) {
    UnkCard_02128940 *c = &data_02128940;
    u32 en = func_020d83fc();
    if (c->lockId == id) {
        if (c->lockMode != mode) {
            func_020d86f4();
        }
    } else {
        while (c->lockId != -3) {
            func_020d6d2c(c->queue);
        }
        c->lockId = id;
        c->lockMode = mode;
    }
    c->lockCount++;
    func_020d8410(en);
}

#pragma thumb reset
