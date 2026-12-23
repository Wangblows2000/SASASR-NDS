// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkSrc_02066600 {
    virtual void v0(char **out);
};
typedef struct {
    u8 pad0[0x14];
    void *f14;
    char *f18;
} UnkRec_02066600;
typedef struct {
    u8 pad0[0x11c];
    UnkSrc_02066600 *f11c;
    UnkRec_02066600 *f120;
} UnkObj_02066600;
extern "C" void Text_Utf8ToUtf16(u16 *d, const char *s);
extern "C" void UiFontList_GetLineWidth(void *b, void *k, u16 *s);
extern u16 sMeasureText[];
extern u8 gUiFonts[];
#pragma thumb on
extern "C" void UiText_GetLineWidth(UnkObj_02066600 *o) {
    char buf[0x400];
    char *p;
    if (o->f11c != 0) {
        p = buf;
        o->f11c->v0(&p);
        Text_Utf8ToUtf16(sMeasureText, p);
    } else {
        Text_Utf8ToUtf16(sMeasureText, o->f120->f18);
    }
    UiFontList_GetLineWidth(gUiFonts, o->f120->f14, sMeasureText);
}
#pragma thumb reset
