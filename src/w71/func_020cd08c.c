#include <nitro/types.h>

typedef struct UnkVec_020cd08c {
    fx32 x, y, z;
} UnkVec_020cd08c;

void func_020cdbe8(const UnkVec_020cd08c *src, UnkVec_020cd08c *dst);
void func_020cdb08(const UnkVec_020cd08c *a, const UnkVec_020cd08c *b, UnkVec_020cd08c *out);
fx32 func_020cdacc(const UnkVec_020cd08c *a, const UnkVec_020cd08c *b);

void func_020cd08c(const UnkVec_020cd08c *cam, const UnkVec_020cd08c *up, const UnkVec_020cd08c *at, fx32 *m) {
    UnkVec_020cd08c vz;
    UnkVec_020cd08c vx;
    UnkVec_020cd08c vy;

    vz.x = cam->x - at->x;
    vz.y = cam->y - at->y;
    vz.z = cam->z - at->z;
    func_020cdbe8(&vz, &vz);
    func_020cdb08(up, &vz, &vx);
    func_020cdbe8(&vx, &vx);
    func_020cdb08(&vz, &vx, &vy);
    m[0] = vx.x;
    m[1] = vy.x;
    m[2] = vz.x;
    m[3] = vx.y;
    m[4] = vy.y;
    m[5] = vz.y;
    m[6] = vx.z;
    m[7] = vy.z;
    m[8] = vz.z;
    m[9] = -func_020cdacc(cam, &vx);
    m[10] = -func_020cdacc(cam, &vy);
    m[11] = -func_020cdacc(cam, &vz);
}
