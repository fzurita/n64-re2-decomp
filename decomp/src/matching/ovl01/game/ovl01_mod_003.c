/* Merged Pure-C TU: ovl01/game/ovl01_mod_004 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u16 w0, w1, w2;
    u16 w;      /* 0x06 */
    u16 w4;
    u16 h;      /* 0x0A */
    u8 pad[0x20 - 0x0C];
    u16 cx;     /* 0x20 */
    u16 cy;     /* 0x22 */
    u8 pad2[4]; /* 0x24..0x27 */
} TexInfo;
typedef struct {
    u8 r, g, b, a;  /* 0x00..0x03 */
    u16 x0, y0;     /* 0x04, 0x06 */
    u16 pad_8;
    u16 z0;         /* 0x0A */
    u16 x1, y1;     /* 0x0C, 0x0E */
    u16 pad_10;
    u16 z1;         /* 0x12 */
    u16 x2, y2;     /* 0x14, 0x16 */
    u16 pad_18;
    u16 z2;         /* 0x1A */
    u16 x3, y3;     /* 0x1C, 0x1E */
    u16 pad_20;
    u16 z3;         /* 0x22 */
    TexInfo *tex;   /* 0x24 */
} Sprite27;
typedef struct {
    u16 v[8];
} Quad16;
typedef struct {
    u8 pad[0x204];
    s32 f_204;
} S_800df6b0;
typedef struct {
    u8 pad[0xCB];
    u8 f_CB;
    u8 pad_CC;
    u8 f_CD;
} S_800e9174;

extern s32 D_800b6aac;
extern s32 D_800c52d8;
extern S_800df6b0 D_800df6b0;
extern S_800e9174 D_800e9174;
extern u8 D_800e923f;
extern u8 D_800e9241;
extern s32 D_8010b6d0;
extern s32 D_800c76b0;

extern void func_80026910(s32);
extern void func_800274e4(s32, s32);
extern void func_800274f8(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_80027930(Sprite27 *, Quad16 *, f32);
extern void func_80043620(void);
extern s32 func_80044fdc(s32, Sprite27 *, s32);
extern void func_800478dc(Sprite27 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_8004794c(Sprite27 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern Sprite27 *func_800479c8(s32, TexInfo *, s32, s32);
extern void func_8004a7a0(s32, s32, s32, s32, void *);
extern void func_8004a7c8(s32, s32, s32, s32, void *);
extern void func_8004afbc(void);
extern void func_8004cd88(s32);
extern void func_8004cdd4(void);
extern s32 func_8004d138(s32, s32);
extern void func_80082200(void *, s32, s32);
extern s32 func_8002616c();
extern s32 func_80026524();

void func_80027a80(void) {
    TexInfo tex;
    Quad16 q0;
    Quad16 q1;
    f32 angles[10];
    f32 alpha;
    Sprite27 *spr;
    u16 w, h;
    u32 cnt;
    u8 state;
    f32 ang, t, prev_ang, old0, span;
    s32 i;

    func_800274e4(0, 0);
    D_800e923f = 1;
    if (func_8004d138(D_8010b6d0, 0) == 0) {
        f32 blink = 0.0f;
        while (1) {
            blink += 0.01666f;
            func_800274e4(2, 0);
            if (blink < 0.5f) {
                func_8004a7c8(0x69, 0x6E, 2, 0x4000, &D_800b6aac);
            } else if (blink < 1.0f) {
                func_8004a7a0(0x73, 0x6E, 2, 0x4000, &D_800b6aac);
            } else {
                blink = 0.0f;
            }
            func_8004afbc();
            func_8004cd88(1);
        }
    }

    func_800274e4(0, 0);
    D_800e923f = 1;
    func_80026910(0xFDB);
    func_800274f8(0x200, -0x400, 7, 0);
    while (func_8002767c(0) == 0) {
        func_8004cd88(1);
    }
    for (cnt = 0; cnt < 0x50U; cnt++) {
        func_8004cd88(1);
    }
    func_800274f8(0x200, 0x400, 7, 0);
    while (func_8002767c(0) == 0) {
        func_8004cd88(1);
    }

    func_800274e4(2, 0);
    D_800e923f = 0;
    {
        Sprite27 *tmp = func_800479c8(D_800c52d8 + 0x52C38, &tex, 0x15D8, 0);
        TexInfo *pt;
        func_80043620();
        spr = tmp;
        spr->b = 0xFF;
        spr->g = 0xFF;
        spr->r = 0xFF;
        spr->a = 4;
        spr->z1 = 0;
        spr->z0 = 0;
        spr->z3 = 0;
        spr->z2 = 0;
        pt = &tex;
        spr->tex = pt;
        w = pt->w;
        h = pt->h;
        tex.cx = (u32)((f32)(320 - w) * 0.5f);
        tex.cy = (u32)((f32)(240 - h) * 0.5f);

        func_8004794c(spr, 0, 0, (u16)(spr->tex->w - 1), 0, 0, (u16)(spr->tex->h - 1),
                      (u16)(spr->tex->w - 1), (u16)(spr->tex->h - 1));
        func_800478dc(spr, tex.cx, tex.cy, (u16)(tex.cx + w), tex.cy, tex.cx, (u16)(tex.cy + h),
                      (u16)(tex.cx + w), (u16)(tex.cy + h));

        q1.v[0] = spr->x0;
        q1.v[1] = spr->y0;
        q1.v[2] = spr->x1;
        q1.v[3] = spr->y1;
        q1.v[4] = spr->x2;
        q1.v[5] = spr->y2;
        q1.v[6] = spr->x3;
        q1.v[7] = spr->y3;
        q0 = q1;
    }

    func_800274f8(0x200, -0x400, 7, 0);
    while (func_8002767c(0) == 0) {
        func_8004cd88(1);
    }

    D_800e9241 = 0;
    func_80082200(angles, 0, sizeof(angles));
    state = 1;
    ang = 0.0f;
    alpha = 255.0f;
    t = 0.0f;
    old0 = 0.0f;

    while (1) {
        if (state == 0) {
            break;
        }
        if (state == 1) {
            if (t > 2.0f) {
                state = 2;
            }
            D_800df6b0.f_204 = func_80044fdc(D_800df6b0.f_204, spr, 0);
        } else if (state == 2) {
            f32 dt = t - 2.0f;
            f32 ratio = 1.0f;
            f32 count_f;
            f32 k;
            prev_ang = ang;
            if (dt > 0.6f) {
                ratio = 1.0f;
            } else {
                ratio = dt / 0.6f;
            }
            ang += ratio * 0.5235988f + 0.0f;
            func_800274e4(2, 0);
            count_f = 0.0f;
            if (t > 2.0f) {
                alpha = ((4.65f - t) * 255.0f) / 2.65f;
            }
            span = (t / 4.65f) * 6.5f;
            for (i = 0; i < 10; i++) {
                count_f += 1.0f;
                if (angles[i] == 0.0f) {
                    angles[i] = ang;
                    break;
                }
            }
            if (count_f == 10.0f) {
                old0 = angles[0];
                angles[9] = ang;
            }
            k = count_f - 1.0f;
            i = 0;
            while (1) {
                f32 frac;
                if (!((f32)i < k)) {
                    break;
                }
                frac = (k - (f32)i) / count_f;
                if (frac < 0.0f) {
                    frac = 0.0f;
                }
                angles[i] = ang - ((ang - prev_ang) * frac * span);
                i++;
            }
            for (i = 0; i < 10; i++) {
                if (angles[i] != 0.0f) {
                    func_80027930(spr, &q0, angles[i]);
                    spr->b = (u32)(((f32)(i + 1) / count_f) * alpha);
                    D_800df6b0.f_204 = func_80044fdc(D_800df6b0.f_204, spr, 0);
                }
                if (old0 != 0.0f) {
                    func_80027930(spr, &q0, old0);
                    old0 = 0.0f;
                    spr->b = 0;
                    D_800df6b0.f_204 = func_80044fdc(D_800df6b0.f_204, spr, 0);
                }
            }
            if (t > 4.6167f) {
                state = 0;
            }
        }
        { u32 da = (u32)spr ^ 1U, db = da ^ (u32)state; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; }
        t += 0.016666f;
        func_8004cd88(1);
    }

    func_800274e4(0, 0);
    D_800e923f = 1;
    func_80026910(0x14B9);
    func_800274f8(0x200, -0x400, 7, 0);
    while (func_8002767c(0) == 0) {
        func_8004cd88(1);
    }
    for (cnt = 0; cnt < 0x50U; cnt++) {
        func_8004cd88(1);
    }
    D_800e9174.f_CD = 1;
    do {
        func_8004cd88(1);
    } while (D_800e9174.f_CD != 2);
    func_800274f8(0x200, 0x400, 7, 0);
    while (func_8002767c(0) == 0) {
        func_8004cd88(1);
    }
    func_800274e4(2, 0);
    D_800e9174.f_CB = 0;
    D_800e9174.f_CD = 0;
    func_8004cdd4();
}

void func_800282e8(void) {
    func_80026524();
    do {
        func_8002616c();
    } while (1);
}

s32 func_80028308(s32 arg0) {
    s32 var_v1;

    var_v1 = 0x1F;
    do {
        var_v1 -= 1;
    } while (var_v1 != -1);
    return arg0;
}

void func_80028328(void) {
    func_80028308(&D_800c76b0);
}
