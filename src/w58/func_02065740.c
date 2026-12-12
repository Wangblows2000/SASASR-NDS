// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkPair_02065740 {
    void *ptr;
    u32 size;
};

struct UnkTri_02065740 {
    void *ptr;
    u32 size;
    void *h;
};

struct UnkRes_02065740 {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    UnkTri_02065740 t[6];
    u8 pad4c[0x2a4 - 0x4c];
    u8 f2a4[8];
    u8 f2ac[8];
    u8 f2b4[4];
};

extern "C" {
extern UnkRes_02065740 *data_02118c68;
extern u8 data_02118c50[];
void func_02060f9c(void *h);
void func_020651f4(void *mgr, UnkPair_02065740 a);
void func_02038350(void *p);
void func_02063168(void *p);
void func_02062ecc(void *p);
void func_020661a8(void *p);
void func_02038344(void *p);
}

extern "C" void func_02065740(void *unused, UnkRes_02065740 **pp) {
    UnkRes_02065740 *r = *pp;
    if (r == NULL) {
        return;
    }
    data_02118c68 = r;
    if (r->f1 == 0) {
        func_02060f9c(r->t[0].h);
        func_02060f9c((*pp)->t[1].h);
        func_02060f9c((*pp)->t[2].h);
        func_02060f9c((*pp)->t[3].h);
        func_02060f9c((*pp)->t[4].h);
        func_02060f9c((*pp)->t[5].h);
    }
    if ((*pp)->t[0].ptr != NULL) {
        if ((*pp)->f1 != 0) {
            UnkPair_02065740 pa;
            pa.ptr = (*pp)->t[0].ptr;
            pa.size = (*pp)->t[0].size;
            func_020651f4(data_02118c50, pa);
        }
        func_02038350((*pp)->t[0].ptr);
        (*pp)->t[0].ptr = 0;
    }
    if ((*pp)->t[1].ptr != NULL) {
        func_02038350((*pp)->t[1].ptr);
        (*pp)->t[1].ptr = 0;
    }
    if ((*pp)->t[2].ptr != NULL) {
        func_02038350((*pp)->t[2].ptr);
        (*pp)->t[2].ptr = 0;
    }
    if ((*pp)->t[3].ptr != NULL) {
        if ((*pp)->f1 != 0) {
            UnkPair_02065740 pa;
            pa.ptr = (*pp)->t[3].ptr;
            pa.size = (*pp)->t[3].size;
            func_020651f4(data_02118c50, pa);
        }
        func_02038350((*pp)->t[3].ptr);
        (*pp)->t[3].ptr = 0;
    }
    if ((*pp)->t[4].ptr != NULL) {
        func_02038350((*pp)->t[4].ptr);
        (*pp)->t[4].ptr = 0;
    }
    if ((*pp)->t[5].ptr != NULL) {
        func_02038350((*pp)->t[5].ptr);
        (*pp)->t[5].ptr = 0;
    }
    if (*pp != NULL) {
        UnkRes_02065740 *o = *pp;
        if (o != NULL) {
            func_02063168(o->f2b4);
            func_02062ecc(o->f2ac);
            func_020661a8(o->f2a4);
            func_02038344(o);
        }
        *pp = 0;
    }
    data_02118c68 = 0;
}

#pragma thumb reset
