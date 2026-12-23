// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

extern "C" void AudioUtil_StrNCpy(char *dst, const char *src, s32 n);

#pragma thumb on

struct UnkParser_02056c84 {
    virtual void v0();
    virtual void v1();
    virtual s32 v2(const char *s);
    virtual s32 v3(const char *s);
    virtual s32 v4(const char *s);
    virtual s32 v5(const char *s);
    virtual s32 v6(const char *s);
    virtual s32 v7(const char *s);
    virtual s32 v8(const char *s);
    u8 pad4[0x80];
    s32 depth;          /* 0x84 */
    u32 count;          /* 0x88 */
    char names[12][0x80]; /* 0x8c */
    s32 ids[12];        /* 0x68c */
};

extern "C" s32 AudioXmlParser_DispatchEvent(UnkParser_02056c84 *o, s32 type, const char *s)
{
    BOOL err = FALSE;
    s32 ret = 0;
    switch (type) {
    case 2:
        o->depth++;
        if (o->count >= 12) {
            err = TRUE;
        } else {
            AudioUtil_StrNCpy(o->names[o->count], s, 0x20);
            o->ids[o->count] = o->depth;
            o->count++;
        }
        if (err) {
            return TRUE;
        }
        ret = o->v2(s);
        break;
    case 3:
        ret = o->v3(s);
        break;
    case 4:
        ret = o->v4(s);
        if (o->ids == NULL) {
            err = TRUE;
        } else {
            o->count--;
            o->names[o->count][0] = 0;
            o->ids[o->count] = -1;
        }
        if (err) {
            return TRUE;
        }
        o->depth--;
        break;
    case 0:
        ret = o->v5(s);
        break;
    case 1:
        ret = o->v6(s);
        break;
    case 5:
        ret = o->v7(s);
        break;
    case 6:
        ret = o->v8(s);
        break;
    }
    return ret;
}
#pragma thumb reset
