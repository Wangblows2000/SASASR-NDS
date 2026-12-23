// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

extern "C" {
extern s32 sNetMessageCount;
void OS_SleepThread(void *queue);
void OS_Sleep(s32 ms);
BOOL OS_ReceiveMessage(void *mq, void **msg, s32 flags);
void NetHeap_Free(void *heap, void *p);
}

struct UnkObj_020432e0 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual BOOL v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24(void *msg);
    virtual void v28();

    u32 f4;
    void *f8;
    u8 padc[0x30d4 - 0xc];
    u8 mq[0x3178 - 0x30d4];
    u8 q[0x3189 - 0x3178];
    u8 b3189;
    u8 b318a;
};

#pragma thumb on
extern "C" void NetLink_ThreadMain(UnkObj_020432e0 *o)
{
    void *msg;
    for (;;) {
        if (*(u8 *)((u8 *)o + 0x3189) && !*(u8 *)((u8 *)o + 0x318a))
            OS_SleepThread((u8 *)o + 0x3178);
        else
            OS_Sleep(0x10);
        if (o->v0c())
            continue;
        o->v28();
        while (OS_ReceiveMessage((u8 *)o + 0x30d4, &msg, 0)) {
            void *m = msg;
            o->v24(m);
            sNetMessageCount--;
            NetHeap_Free(o->f8, m);
        }
    }
}
#pragma thumb reset
