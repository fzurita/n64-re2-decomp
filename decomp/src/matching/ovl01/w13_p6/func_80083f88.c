/* @rodata_f32 0xbf800000=D_800b9d2c,D_800b9d30 0x49742400=D_800b9d34 0x447a0000=D_800b9d50 0x40100000=D_800b9d54 0x3f666666=D_800b9d58 0x41800000=D_800b9d5c 0x3f400000=D_800b9d60 0x42c80000=D_800b9d64 0x3ee66666=D_800b9d68 0x3f0ccccd=D_800b9d6c 0x3fa00000=D_800b9d70,D_800b9d74 0x3eb33333=D_800b9d78 0x40200000=D_800b9d7c 0x3e99999a=D_800b9d80 0x40800000=D_800b9d84 0x3e800000=D_800b9d88 0x41100000=D_800b9d8c 0x3e4ccccd=D_800b9d90 0x42800000=D_800b9d94 0x3e19999a=D_800b9d98 0x43100000=D_800b9d9c 0x3dcccccd=D_800b9da0 */
/* @rodata_f64 0x41f0000000000000=D_800b9d38,D_800b9d40,D_800b9d48 */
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
    s16 x;
    s16 z;
} Pt2S;

typedef struct {
    u8 pad0[4];
    Pt2S pts[4];
} QuadArea;

typedef struct {
    u8 pad0[0x290];
    QuadArea *f290;
} GlobalDF6B0;

typedef struct {
    u32 f00;
    u8 pad04[4];
    u8 f08;
} EnemyPtr;

typedef struct {
    u8 pad0[0x1828C];
    EnemyPtr **f1828C;
    u8 pad18290[0x17AC];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u8 pad19A60[0x2E0];
    EnemyPtr *f19D40[1];
    u8 pad19D44[0x78B4];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x80];
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8C;
    s32 f90;
    s32 f94;
} Global131550;

typedef struct {
    f32 f0;
    f32 f4;
} WeightPair;

extern f32 func_80083e80(f32, f32, f32, f32, f32, f32);

extern GlobalC76B0 D_800c76b0;
extern GlobalDF6B0 D_800df6b0;
extern s8 **D_8011c69c[];
extern WeightPair D_8011c6b8[];
extern u8 D_8011c838[];
extern u8 D_8012bfa2;
extern Global131550 D_80131550;

s32 func_80083f88(void) {
    GlobalC76B0 *g = &D_800c76b0;
    s32 i;
    f32 sum = 0.0f;
    f32 min_d = -1.0f;
    EnemyPtr **ep;
    f32 ratio;
    f32 factor;
    s32 score;
    s8 *tbl;

    i = 0;
    while (1) {
        s32 next;
        QuadArea *q;
        f32 d;
        if (i >= 4) {
            break;
        }
        next = (i == 3) ? 0 : i + 1;
        q = D_800df6b0.f290;
        d = func_80083e80(
            (f32)q->pts[i].x, (f32)q->pts[i].z,
            (f32)q->pts[next].x, (f32)q->pts[next].z,
            (f32)D_80131550.f80, (f32)D_80131550.f88);
        if (min_d == -1.0f || d < min_d) {
            min_d = d;
        }
        i++;
    }

    min_d /= 1000000.0f;

    ep = g->f19D40;
    while (1) {
        EnemyPtr *e;
        u8 id;
        s32 idx;
        if (ep == g->f1828C) {
            break;
        }
        e = *ep;
        id = e->f08;
        if (id != 0) {
            if (id < 0x11) {
                idx = 0;
            } else if (id < 0x40) {
                idx = e->f08 - 0x10;
            } else {
                idx = 0;
            }
            if (e->f00 & 2) {
                sum += D_8011c6b8[idx].f0;
            } else {
                sum += D_8011c6b8[idx].f4;
            }
        }
        ep++;
    }

    {
        u32 dy, dx, dz;
        dy = D_80131550.f90 - D_80131550.f84;
        dy *= dy;
        dx = D_80131550.f8C - D_80131550.f80;
        dx *= dx;
        dz = D_80131550.f94 - D_80131550.f88;
        dz *= dz;
        ratio = ((f32)dy / ((f32)dx + (f32)dz)) * 1000.0f;
    }

    if (ratio < 2.25f) {
        factor = 0.9f;
    } else if (ratio < 16.0f) {
        factor = 0.75f;
    } else if (ratio < 100.0f) {
        factor = 0.55f;
    } else {
        factor = 0.45f;
    }

    if (D_80131550.f90 < D_80131550.f84) {
        factor *= 1.25f;
    }

    if (min_d < 1.25f) {
        factor += 0.35f;
    } else if (min_d < 2.5f) {
        factor += 0.3f;
    } else if (min_d < 4.0f) {
        factor += 0.25f;
    } else if (min_d < 9.0f) {
        factor += 0.2f;
    } else if (min_d < 64.0f) {
        factor += 0.15f;
    } else if (min_d < 144.0f) {
        factor += 0.1f;
    }

    score = 20;
    {
        s32 sub = (s32)(factor * sum);
        tbl = D_8011c69c[g->f215F8][g->f215FA];
        score -= sub;
    }
    if (tbl != NULL) {
        score -= tbl[g->f215FC];
    }

    if (D_800c76b0.f19A5C & 0x00080000) {
        score -= 5;
    }
    if (D_800c76b0.f19A3C & 9) {
        score -= 5;
    }
    if (D_800c76b0.f19A5C & 0x10) {
        score -= 6;
    } else {
        score -= D_8011c838[D_8012bfa2];
    }

    if (score <= 0) {
        score = 1;
    } else if (score > 20) {
        score = 20;
    }

    return score;
}
