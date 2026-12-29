/* Merged Pure-C TU: ovl01/game/ovl01_mod_139 (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[4][3];
} Mtx43;
typedef struct {
    u32 i[4][2];
    u32 f[4][2];
} MtxL;
typedef struct {
    u32 i[8];
    u32 f[8];
} Mtx32;

extern s32 D_800efc40;

extern f32 func_80006be0(f32);
extern f32 func_8000d050(f32);

void func_80049938(f32 *m, Vec3f *ang) {
    f32 sx = func_8000d050(ang->x);
    f32 cx = func_80006be0(ang->x);
    f32 sy = func_8000d050(ang->y);
    f32 cy = func_80006be0(ang->y);
    f32 sz = func_8000d050(ang->z);
    f32 cz = func_80006be0(ang->z);
    f32 *r1 = m + 3;
    f32 *r2;

    m[2] = -sy;
    m[0] = cy * cz;
    m[1] = cy * sz;
    m[3] = sx * sy * cz - cx * sz;
    r1[1] = sx * sy * sz + cx * cz;
    r1[2] = sx * cy;
    m[6] = cx * sy * cz + sx * sz;
    r2 = m + 6;
    r2[1] = cx * sy * sz - sx * cz;
    r2[2] = cx * cy;
}

void func_80049a84(f32 *m, f32 *v) {
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];
    f32 rx, ry, rz;

    rx = x * m[0];
    ry = x * m[1];
    rz = x * m[2];
    rx += y * m[3];
    ry += y * m[4];
    rz += y * m[5];
    rx += z * m[6];
    ry += z * m[7];
    rz += z * m[8];
    rx += m[9];
    ry += m[10];
    rz += m[11];
    v[0] = rx;
    v[1] = ry;
    v[2] = rz;
}

void func_80049b18(f32 *arg0, f32 *arg1) {
    f32 x = arg1[0];
    f32 y = arg1[1];
    f32 z = arg1[2];
    f32 rx = x * arg0[0];
    f32 ry = x * arg0[1];
    f32 rz = x * arg0[2];

    rx += y * arg0[3];
    ry += y * arg0[4];
    rz += y * arg0[5];
    rx += z * arg0[6];
    ry += z * arg0[7];
    rz += z * arg0[8];
    arg1[0] = rx;
    arg1[1] = ry;
    arg1[2] = rz;
}

#define FTOFIX32(x) ((s32)((x) * 65536.0f))
void func_80049b94(Mtx43 *mf, MtxL *ml, s32 flag) {
    f32 scale;
    s32 e1, e2;

    scale = 1.0f / (f32)(1 << D_800efc40);

    e1 = FTOFIX32(mf->m[0][0] * scale);
    e2 = FTOFIX32(mf->m[0][1] * scale);
    ml->i[0][0] = (e1 & 0xFFFF0000) | (((u32)e2 >> 16) & 0xFFFF);
    ml->f[0][0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = FTOFIX32(mf->m[0][2] * scale);
    ml->i[0][1] = (e1 & 0xFFFF0000);
    ml->f[0][1] = ((e1 << 16) & 0xFFFF0000);

    e1 = FTOFIX32(mf->m[1][0] * scale);
    e2 = FTOFIX32(mf->m[1][1] * scale);
    ml->i[1][0] = (e1 & 0xFFFF0000) | (((u32)e2 >> 16) & 0xFFFF);
    ml->f[1][0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = FTOFIX32(mf->m[1][2] * scale);
    ml->i[1][1] = (e1 & 0xFFFF0000);
    ml->f[1][1] = ((e1 << 16) & 0xFFFF0000);

    e1 = FTOFIX32(mf->m[2][0] * scale);
    e2 = FTOFIX32(mf->m[2][1] * scale);
    ml->i[2][0] = (e1 & 0xFFFF0000) | (((u32)e2 >> 16) & 0xFFFF);
    ml->f[2][0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = FTOFIX32(mf->m[2][2] * scale);
    ml->i[2][1] = (e1 & 0xFFFF0000);
    ml->f[2][1] = ((e1 << 16) & 0xFFFF0000);

    if (flag != 0) {
        e1 = FTOFIX32(mf->m[3][0] * scale);
        e2 = FTOFIX32(mf->m[3][1] * scale);
        ml->i[3][0] = (e1 & 0xFFFF0000) | (((u32)e2 >> 16) & 0xFFFF);
        ml->f[3][0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
        e1 = FTOFIX32(mf->m[3][2] * scale);
        ml->i[3][1] = (e1 & 0xFFFF0000) | 1;
        ml->f[3][1] = ((e1 << 16) & 0xFFFF0000);
    }
}

void func_80049dd0(f32 *arg0, Mtx32 *arg1, s32 arg2) {
    s32 e1, e2;

    e1 = (s32)(arg0[0] * 65536.0f);
    e2 = (s32)(arg0[1] * 65536.0f);
    arg1->i[0] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
    arg1->f[0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);

    e1 = (s32)(arg0[2] * 65536.0f);
    arg1->i[1] = (e1 & 0xFFFF0000);
    arg1->f[1] = ((e1 << 16) & 0xFFFF0000);

    e1 = (s32)(arg0[3] * 65536.0f);
    e2 = (s32)(arg0[4] * 65536.0f);
    arg1->i[2] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
    arg1->f[2] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);

    e1 = (s32)(arg0[5] * 65536.0f);
    arg1->i[3] = (e1 & 0xFFFF0000);
    arg1->f[3] = ((e1 << 16) & 0xFFFF0000);

    e1 = (s32)(arg0[6] * 65536.0f);
    e2 = (s32)(arg0[7] * 65536.0f);
    arg1->i[4] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
    arg1->f[4] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);

    e1 = (s32)(arg0[8] * 65536.0f);
    arg1->i[5] = (e1 & 0xFFFF0000);
    arg1->f[5] = ((e1 << 16) & 0xFFFF0000);

    if (arg2 != 0) {
        e1 = (s32)(arg0[9] * 65536.0f);
        e2 = (s32)(arg0[10] * 65536.0f);
        arg1->i[6] = (e1 & 0xFFFF0000) | ((u32)e2 >> 16);
        arg1->f[6] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);

        e1 = (s32)(arg0[11] * 65536.0f);
        arg1->i[7] = (e1 & 0xFFFF0000) | 1;
        arg1->f[7] = ((e1 << 16) & 0xFFFF0000);
    }
}
