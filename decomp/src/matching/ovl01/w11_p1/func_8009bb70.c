typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 col[4];
    u8 colc[4];
    s8 dir[4];
    u32 pad;
} Light9bb70;

typedef struct {
    u8 a_col[4];
    u8 a_colc[4];
    Light9bb70 l[3];
    s32 num;
} Lights9bb70;

typedef struct {
    u8 pad0[8];
    u8 *f8;
} Sub9bb70;

typedef struct {
    u8 pad0[0x78];
    Lights9bb70 lights;
    u8 padB4[4];
    u32 fB8;
    u32 fBC;
    u32 fC0;
    Sub9bb70 *fC4;
    u8 padC8[0xC];
    u16 fD4;
    u16 fD6;
    void *fD8;
    s32 fDC;
} Obj9bb70;

typedef struct {
    u8 pad0[0x288];
    u32 f288;
    u32 f28C;
    u32 f290;
    Sub9bb70 *f294;
    u8 pad298[0xC];
    u16 f2A4;
    u16 f2A6;
    void *f2A8;
    s32 f2AC;
} Src9bb70;

extern f32 sqrtf(f32);
extern s16 D_800e905c[3][3];
extern u16 D_80131f84[3][3];
extern Src9bb70 *D_8013a430;

void func_8009bb70(Obj9bb70 *arg0, s32 arg1) {
    Src9bb70 *src = D_8013a430;
    Lights9bb70 *lights;
    u8 *p;
    s32 i, j;

    arg0->fB8 = src->f288;
    arg0->fBC = src->f28C;
    arg0->fC0 = src->f290;
    arg0->fC4 = src->f294;
    arg0->fD4 = src->f2A4;
    arg0->fD6 = src->f2A6;
    arg0->fDC = src->f2AC;
    arg0->fD8 = src->f2A8;
    p = src->f294->f8 + (arg1 << 4);
    arg0->fDC = -1;
    arg0->fD8 = p;

    lights = &arg0->lights;
    for (i = 0; ; i++) {
        f32 dx, dy, dz, d;
        if (i >= 3) {
            break;
        }
        for (j = 0; j < 3; j++) {
            lights->l[i].col[j] = D_80131f84[j][i] >> 4;
            lights->l[i].colc[j] = D_80131f84[j][i] >> 4;
        }
        dx = D_800e905c[0][i];
        dy = D_800e905c[1][i];
        dz = D_800e905c[2][i];
        d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (d > 1.0f) {
            d = 120.0f / d;
        } else {
            d = 0.0f;
        }
        lights->l[i].dir[0] = (s8)(d * dx);
        lights->l[i].dir[1] = (s8)(d * dy);
        lights->l[i].dir[2] = (s8)(d * dz);
        lights->a_col[i] = 125;
        lights->a_colc[i] = 125;
    }
    lights->num = 3;
}
