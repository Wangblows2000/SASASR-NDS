// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w18/vobj.h>

#pragma thumb on

struct UnkSub_0205df18 {
    u8 pad0[4];
    const char *f4;
};

struct UnkMgr_0205df18 {
    W18_VTABLE
    u8 pad4[0x5c];
    UnkSub_0205df18 f60;
};

struct UnkStruct_02118b74 {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    UnkMgr_0205df18 *f4;
};

struct UnkFile_0205df18 {
    u8 data[0xb4];
};

struct UnkObj_0205df18 {
    u8 data[0x91c];
};

extern "C" {

extern UnkStruct_02118b74 data_02118b74;
extern char data_0210a3e4[];
extern char data_0210a414[];
extern char data_0210a434[];
extern char data_0210a44c[];

void func_02056600(void);
void func_02028d7c(const char *fmt, ...);
void func_02056e54(UnkFile_0205df18 *f);
void func_02056e88(UnkFile_0205df18 *f);
s32 func_02055fc4(UnkFile_0205df18 *f, const char *name, s32 a, s32 b, u8 d);
s32 func_02056f68(UnkFile_0205df18 *f, s32 *size);
s32 func_02056f2c(UnkFile_0205df18 *f, void *buf, s32 n, s32 *got, s32 e);
void func_02056f0c(UnkFile_0205df18 *f);
void *func_02038338(u32 size);
void func_02038350(void *p);
void func_0205aa14(UnkObj_0205df18 *o, UnkMgr_0205df18 *m);
void func_0205aa58(UnkObj_0205df18 *o);
s32 func_02056840(UnkObj_0205df18 *o, void *buf, s32 len);

s32 func_0205df18(const char *name) {
    UnkFile_0205df18 file;
    UnkObj_0205df18 obj;
    s32 size;
    s32 got;
    UnkSub_0205df18 *sub;
    void *buf;
    s32 err;

    if (data_02118b74.f4 == NULL) {
        return 1;
    }
    data_02118b74.f4->v17();
    func_02056600();
    sub = &data_02118b74.f4->f60;
    func_02028d7c(data_0210a3e4, sub->f4, name);
    func_02056e54(&file);
    if (func_02055fc4(&file, name, 1, 0, 0) != 0) {
        func_02028d7c(data_0210a414, name);
        data_02118b74.f4->v16();
        func_02056e88(&file);
        return 1;
    }
    func_02028d7c(data_0210a434, name);
    func_02056f68(&file, &size);
    if (size <= 0) {
        func_02056f0c(&file);
        data_02118b74.f4->v16();
        func_02056e88(&file);
        return 1;
    }
    buf = func_02038338(size);
    func_02056f2c(&file, buf, size, &got, 0);
    if (got != size) {
        func_02056f0c(&file);
        data_02118b74.f4->v16();
        func_02056e88(&file);
        return 1;
    }
    func_0205aa14(&obj, data_02118b74.f4);
    err = func_02056840(&obj, buf, size);
    func_02038350(buf);
    if (err != 0) {
        func_02056f0c(&file);
        data_02118b74.f4->v16();
        func_0205aa58(&obj);
        func_02056e88(&file);
        return 1;
    }
    func_02056f0c(&file);
    data_02118b74.f4->v16();
    func_02056600();
    func_02028d7c(data_0210a44c, sub->f4);
    func_0205aa58(&obj);
    func_02056e88(&file);
    return 0;
}

}

#pragma thumb reset
