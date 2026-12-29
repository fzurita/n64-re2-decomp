/* Merged Pure-C TU: ovl01/game/ovl01_mod_220 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s32 x, y, z;
} VECTOR;
typedef struct {
    u8 pad[0x19A41];
    u8 f_19A41;
} S_800c76b0;
typedef struct {
    u8 f_0;
    u8 type[3];       /* 0x01..0x03 */
    u8 col[3][3];     /* 0x04..0x0C */
    u8 amb[3];        /* 0x0D..0x0F */
    s16 pos[3][3];    /* 0x10..0x21 */
    u16 rad[3];       /* 0x22..0x27 */
} LightRoom;
typedef struct {
    u8 pad[0x2C];
    LightRoom *lights;
} S_1827C;
typedef struct {
    u8 pad[0x1827C];
    S_1827C *f_1827C;
    u8 pad2[0x215FC - 0x18280];
    s16 f_215FC;
} S_800c76b0_u1;
typedef struct {
    u8 col1[4];       /* 0x00 */
    u8 col2[4];       /* 0x04 */
    s8 dir[4];        /* 0x08 */
    u8 pad[4];        /* 0x0C */
} LightEntry;
typedef struct {
    u8 amb1[4];       /* 0x00 */
    u8 amb2[4];       /* 0x04 */
    LightEntry l[3];  /* 0x08..0x37 */
    s32 num;          /* 0x38 */
} LightOut;

extern MATRIX D_800e9028;
extern MATRIX D_800e9154;
extern s32 D_8011c854;
extern s32 D_80131738;

extern s32 func_80040bb4(s32);
extern void func_80041fe0(MATRIX *, MATRIX *);
extern void func_800421b4(MATRIX *, VECTOR *, s32 *);
extern void func_80049b94(f32 *, void *, s32);
extern f32 sqrtf(f32);

void func_80082d4c(VECTOR *arg0, VECTOR *arg1) {
    extern S_800c76b0 D_800c76b0;

    f32 mtxf[12];
    MATRIX m;
    VECTOR v;
    s32 unused[16];
    s32 dx, dy, dz;
    s32 dx2, dz2;
    s32 dist, dist_xz;
    s32 sin_x, cos_x;

    D_800e9154 = D_800e9028;
    dx = arg1->x - arg0->x;
    dx2 = dx * dx;
    dy = arg1->y - arg0->y;
    dz = arg1->z - arg0->z;
    dz2 = dz * dz;
    dist = func_80040bb4(dx2 + dy * dy + dz2);
    sin_x = (dy << 12) / dist;
    D_8011c854 = dist;
    dist_xz = func_80040bb4(dx2 + dz2);
    cos_x = (dist_xz << 12) / dist;

    m = D_800e9028;
    m.m[1][1] = cos_x;
    m.m[2][2] = cos_x;
    m.m[1][2] = -sin_x;
    m.m[2][1] = sin_x;
    func_80041fe0(&D_800e9154, &m);

    if (dist_xz != 0) {
        s32 cos_y = (dz << 12) / dist_xz;
        s32 sin_y = (dx << 12) / dist_xz;
        m = D_800e9028;
        m.m[0][0] = cos_y;
        m.m[2][2] = cos_y;
        m.m[0][2] = -sin_y;
        m.m[2][0] = sin_y;
        func_80041fe0(&D_800e9154, &m);
    }

    v.x = -arg0->x;
    v.y = -arg0->y;
    v.z = -arg0->z;
    func_800421b4(&D_800e9154, &v, D_800e9154.t);

    if (D_800c76b0.f_19A41 != 2) {
        D_800e9154.m[0][0] *= -1;
        D_800e9154.m[0][1] *= -1;
        D_800e9154.m[0][2] *= -1;
        D_800e9154.t[0] = -D_800e9154.t[0];
    } else {
        D_800e9154.m[1][0] *= -1;
        D_800e9154.m[1][1] *= -1;
        D_800e9154.m[1][2] *= -1;
        D_800e9154.t[1] = -D_800e9154.t[1];
    }

    mtxf[0] = (f32)(D_800e9154.m[0][0] / 4096.0);
    mtxf[1] = (f32)(-D_800e9154.m[1][0] / 4096.0);
    mtxf[2] = (f32)(-D_800e9154.m[2][0] / 4096.0);
    mtxf[3] = (f32)(D_800e9154.m[0][1] / 4096.0);
    mtxf[4] = (f32)(-D_800e9154.m[1][1] / 4096.0);
    mtxf[5] = (f32)(-D_800e9154.m[2][1] / 4096.0);
    mtxf[6] = (f32)(D_800e9154.m[0][2] / 4096.0);
    mtxf[7] = (f32)(-D_800e9154.m[1][2] / 4096.0);
    mtxf[8] = (f32)(-D_800e9154.m[2][2] / 4096.0);
    mtxf[9] = (f32)D_800e9154.t[0];
    mtxf[10] = (f32)(-D_800e9154.t[1]);
    mtxf[11] = (f32)(-D_800e9154.t[2]);
    func_80049b94(mtxf, &D_80131738, 1);
}

void func_80083200(LightOut *arg0, VECTOR *arg1) {
    extern S_800c76b0_u1 D_800c76b0;

    s32 d[3];
    u8 tmpc[4];
    LightRoom *lr;
    s32 i, j, k;
    s32 cnt;

    lr = &D_800c76b0.f_1827C->lights[D_800c76b0.f_215FC];
    cnt = 0;

    i = 0;
    while (1) {
        f32 fx, fy, fz, len, scale;
        if (i >= 3) {
            break;
        }
        if (lr->type[i] == 0) {
            s32 dist, rad, att;
            d[0] = (arg1->x - lr->pos[i][0]) >> 4;
            d[1] = (arg1->y - lr->pos[i][1]) >> 4;
            d[2] = (arg1->z - lr->pos[i][2]) >> 4;
            dist = func_80040bb4(d[0] * d[0] + d[2] * d[2]);
            rad = lr->rad[i] >> 4;
            att = rad - dist;
            if (att < 0) {
                att = 0;
            }
            if (rad != 0) {
                tmpc[0] = (lr->col[i][0] * att) / rad;
                tmpc[1] = (lr->col[i][1] * att) / (lr->rad[i] >> 4);
                tmpc[2] = (lr->col[i][2] * att) / (lr->rad[i] >> 4);
                for (j = 0; j < 3; j++) {
                    arg0->l[cnt].col1[j] = (lr->col[i][j] * att) / (lr->rad[i] >> 4);
                    arg0->l[cnt].col2[j] = (lr->col[i][j] * att) / (lr->rad[i] >> 4);
                }
                arg0->l[cnt].dir[0] = (-d[0]) >> 4;
                arg0->l[cnt].dir[1] = (-d[1]) >> 4;
                arg0->l[cnt].dir[2] = (-d[2]) >> 4;
                fx = (f32)(-d[0]);
                fy = (f32)(-d[1]);
                fz = (f32)(-d[2]);
                len = sqrtf(fx * fx + fy * fy + fz * fz);
                if (len > 1.0f) {
                    len = 120.0f / len;
                } else {
                    len = 0.0f;
                }
                arg0->l[cnt].dir[0] = (s8)(len * fx);
                arg0->l[cnt].dir[1] = (s8)(len * fy);
                arg0->l[cnt].dir[2] = (s8)(len * fz);
                cnt++;
            } else {
                *(u32 *)tmpc = 0;
            }
        } else {
            for (j = 0; j < 3; j++) {
                arg0->l[cnt].col1[j] = lr->col[i][j];
                arg0->l[cnt].col2[j] = lr->col[i][j];
            }
            fx = (f32)(-lr->pos[i][0]);
            fy = (f32)(-lr->pos[i][1]);
            fz = (f32)(-lr->pos[i][2]);
            len = sqrtf(fx * fx + fy * fy + fz * fz);
            if (len > 1.0f) {
                len = 120.0f / len;
            } else {
                len = 0.0f;
            }
            arg0->l[cnt].dir[0] = (s8)(len * fx);
            arg0->l[cnt].dir[1] = (s8)(len * fy);
            arg0->l[cnt].dir[2] = (s8)(len * fz);
            cnt++;
        }
        i++;
    }

    for (k = 0; k < 3; k++) {
        arg0->amb1[k] = lr->amb[k];
        arg0->amb2[k] = lr->amb[k];
    }
    if (cnt == 0) {
        for (j = 0; j < 3; j++) {
            arg0->l[cnt].col1[j] = 0;
            arg0->l[cnt].col2[j] = 0;
        }
        arg0->l[cnt].dir[0] = 0;
        arg0->l[cnt].dir[1] = 0;
        arg0->l[cnt].dir[2] = 0;
        cnt++;
    }
    arg0->num = cnt;
}
