#include <nitro/types.h>

typedef struct UnkVec_020cd08c {
    fx32 x, y, z;
} UnkVec_020cd08c;

void VEC_Normalize(const UnkVec_020cd08c *src, UnkVec_020cd08c *dst);
void VEC_CrossProduct(const UnkVec_020cd08c *a, const UnkVec_020cd08c *b, UnkVec_020cd08c *out);
fx32 VEC_DotProduct(const UnkVec_020cd08c *a, const UnkVec_020cd08c *b);

void MTX_LookAt(const UnkVec_020cd08c *cam, const UnkVec_020cd08c *up, const UnkVec_020cd08c *at, fx32 *m) {
    UnkVec_020cd08c vz;
    UnkVec_020cd08c vx;
    UnkVec_020cd08c vy;

    vz.x = cam->x - at->x;
    vz.y = cam->y - at->y;
    vz.z = cam->z - at->z;
    VEC_Normalize(&vz, &vz);
    VEC_CrossProduct(up, &vz, &vx);
    VEC_Normalize(&vx, &vx);
    VEC_CrossProduct(&vz, &vx, &vy);
    m[0] = vx.x;
    m[1] = vy.x;
    m[2] = vz.x;
    m[3] = vx.y;
    m[4] = vy.y;
    m[5] = vz.y;
    m[6] = vx.z;
    m[7] = vy.z;
    m[8] = vz.z;
    m[9] = -VEC_DotProduct(cam, &vx);
    m[10] = -VEC_DotProduct(cam, &vy);
    m[11] = -VEC_DotProduct(cam, &vz);
}
