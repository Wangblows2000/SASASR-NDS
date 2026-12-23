// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

extern "C" void MinimapBackground_UnloadGraphics(void *p);

struct UnkStruct_0200cfc4 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    u8 pad[0x2c];
    void *f30;
};

#pragma thumb on
extern "C" void HudMinimap_Exit(UnkStruct_0200cfc4 *p)
{
    p->v24();
    if (p->f30 != NULL)
        MinimapBackground_UnloadGraphics(p->f30);
}
#pragma thumb reset
