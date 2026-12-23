// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkVec_0205ec2c {
    s32 x, y, z;
    UnkVec_0205ec2c() {}
    UnkVec_0205ec2c(s32 ax, s32 ay, s32 az) : x(ax), y(ay), z(az) {}
    UnkVec_0205ec2c(const UnkVec_0205ec2c &o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkCam_0205ec2c {
    u8 pad0[0x28];
    UnkVec_0205ec2c pos;
    UnkVec_0205ec2c GetPos() { return pos; }
};

struct UnkG_0205ec2c {
    u8 pad0[0x48];
    UnkCam_0205ec2c *f48;
};

struct UnkVoice_0205ec2c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void SetVol(u16 v);
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v0a();
    virtual void v0b(); virtual void v0c();
    virtual void Play();
};

#define ABS_0205ec2c(a) ((a) < 0 ? -(a) : (a))
#define MAX_0205ec2c(a, b) ((a) >= (b) ? (a) : (b))

extern "C" {

extern u32 gSounderTypeId;
extern u32 gSounderGroupTypeId;
extern UnkG_0205ec2c *gRace;
extern char data_0210a610[];

UnkVoice_0205ec2c *STAudio_FindSceneItem(u32 key);
u32 iSAL1_Item_GetTypeId(UnkVoice_0205ec2c *v);
u32 iSAL1_Item_GetName(UnkVoice_0205ec2c *v);
void iSAL1_PlaybackItem_SetPlaybackType(UnkVoice_0205ec2c *v, s32 a);
void iSAL1_PlaybackItem_SetGroup(UnkVoice_0205ec2c *v, s32 a);
void Debug_Printf(const char *fmt, ...);

void AudioManager_PlayEffect(void *a, u32 key, s32 c, s32 d, UnkVec_0205ec2c v)
{
    UnkVoice_0205ec2c *s;
    u16 vol;

    s = STAudio_FindSceneItem(key);
    if (s == 0) {
        return;
    }
    if (iSAL1_Item_GetTypeId(s) != gSounderTypeId && iSAL1_Item_GetTypeId(s) != gSounderGroupTypeId) {
        return;
    }
    iSAL1_PlaybackItem_SetPlaybackType(s, 0);
    vol = 0;
    if (d == 1 && gRace != 0) {
        UnkCam_0205ec2c *cam = gRace->f48;
        UnkVec_0205ec2c cp(0, 0, 0);
        s32 dist;
        s32 dx, dy, dz;
        if (cam != 0) {
            UnkVec_0205ec2c t = cam->GetPos();
            *(UnkVec_0205ec2c *)&cp = *(UnkVec_0205ec2c *)&t;
        }
        dx = ABS_0205ec2c(cp.x - v.x);
        dy = ABS_0205ec2c(cp.y - v.y);
        dz = ABS_0205ec2c(cp.z - v.z);
        dist = MAX_0205ec2c(dx, MAX_0205ec2c(dy, dz));
        if (dist > 0xfa0000) {
            vol = 4000;
        } else if (dist < 0x3e8000) {
            vol = 0;
        } else {
            vol = (u16)(((dist - 0x3e8000) / 3000 * 4000) >> 12);
        }
        s->SetVol(vol);
    }
    iSAL1_PlaybackItem_SetGroup(s, 0);
    if (vol < 4000) {
        s->Play();
    } else {
        Debug_Printf(data_0210a610, iSAL1_Item_GetName(s));
    }
}

}

#pragma thumb reset
