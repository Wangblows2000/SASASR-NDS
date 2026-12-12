#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    u8 pad4[0x18];
    void *f1c;
    u8 pad20[0x360 - 0x20];
    void *f360;
    u8 pad364[0x39c - 0x364];
    u8 f39c;
    u8 pad39d[0x930 - 0x39d];
    void *f930;
} UnkWork_02090fb0;

typedef struct {
    u32 f0;
    UnkWork_02090fb0 *w;
} UnkStruct_02120454;

extern UnkStruct_02120454 data_02120454;

void func_020b0c00(void *p);
void func_020b3094(void *p);
void func_02092300(void);
void func_02090750(void);
void func_020ac260(void);
void func_0209075c(void);
void func_020a303c(void **p, u32 a, u32 b, u32 c);
void func_020a3014(void **p);
void func_020a3000(void **p);
void func_020909f0(void);
void func_0208fe60(void);
void func_02094544(void);
void func_0209a7cc(void);
void func_020ad50c(void *p);
void func_020758ec(u32 heap, void *p, u32 a);

void func_02090fb0(void) {
    if (data_02120454.w == 0) {
        return;
    }
    if (data_02120454.w->f360) {
        func_020b0c00(data_02120454.w->f360);
        data_02120454.w->f360 = 0;
    }
    data_02120454.w->f39c = 0;
    if (data_02120454.w->f930) {
        func_020b3094(data_02120454.w->f930);
        data_02120454.w->f930 = 0;
    }
    func_02092300();
    func_02090750();
    func_020ac260();
    func_0209075c();
    if (data_02120454.w->f1c) {
        func_020a303c(&data_02120454.w->f1c, 0, 0, 0);
        func_020a303c(&data_02120454.w->f1c, 3, 0, 0);
        func_020a303c(&data_02120454.w->f1c, 1, 0, 0);
        func_020a303c(&data_02120454.w->f1c, 2, 0, 0);
        func_020a3014(&data_02120454.w->f1c);
        func_020a3000(&data_02120454.w->f1c);
        data_02120454.w->f1c = 0;
    }
    func_020909f0();
    func_0208fe60();
    func_02094544();
    func_0209a7cc();
    if (data_02120454.w->f0) {
        func_020ad50c(data_02120454.w->f0);
        data_02120454.w->f0 = 0;
    }
    func_020758ec(4, data_02120454.w, 0);
    data_02120454.w = 0;
}

#pragma thumb reset
