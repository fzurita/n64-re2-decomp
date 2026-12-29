/* Merged Pure-C TU: ovl01/game/ovl01_mod_225 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad_0[3];
    u8 f_0x3;
    u32 f_0x4;
    u32 f_0x8;
    u32 f_0xC;
    u32 f_0x10;
    u32 f_0x14;
    u32 f_0x18;
    u32 f_0x1C;
    u32 f_0x20;
    void *f_0x24;
} Poly84A84;
typedef struct {
    u8 pad_0[4];
    u16 f_0x4;
    u16 f_0x6;
    u8 pad_8[0x14];
    u8 f_0x1C;
    u8 pad_1D;
    u8 f_0x1E;
    u8 pad_1F[0x13];
    u16 f_0x32;
    u8 f_0x34[6];
    u16 f_0x3A;
    u8 pad_3C[0x38];
    u8 *f_0x74;
} Obj84A84;
typedef struct {
    u16 f_0x0;
    u16 f_0x2;
} TblC860;
typedef struct {
    u8 pad[0x1C];
} Tex4128;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 tag;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u32 uv2;
    u32 xy3;
    u32 uv3;
    void *tex;
} QuadPkt;
typedef struct {
    u8 pad0[4];
    u16 f04;
    u16 f06;
    u8 pad08[0x14];
    u8 f1C;
    u8 pad1D[0x15];
    u16 f32;
    u8 pad34[6];
    u16 f3A;
    u8 pad3C[0x38];
    u8 *f74;
} Arg84E04;
typedef struct {
    u8 u;
    u8 v;
    s8 x;
    s8 y;
} Entry4;
typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
} G800c76b0;
typedef struct {
    u16 f0;
    u16 f2;
} Entry11c860;
typedef struct {
    u8 raw[0x1C];
} Entry124128;

extern G800c76b0 D_800c76b0;
extern s32 D_8011c924;

extern void func_80043398(s32 *);
extern s16 func_800434b8(void);
extern void func_80042f9c(SVECTOR *, SVECTOR *, SVECTOR *);
extern void func_80043460(void *, void *, void *);
extern s32 func_80044fdc(s32, void *, s32);
extern s32 func_8008456c();

s32 func_80084a84(Poly84A84 *arg0, Obj84A84 *arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    extern void func_80042de0(void *);
    extern void func_8004341c(s32 *);
    extern TblC860 D_8011c860[];
    extern Tex4128 D_80124128[];

    struct { s32 a; s32 b; } sp;
    u32 w_scaled;
    u32 h_scaled;
    u32 sp1C;
    u32 x0;
    u32 y0;
    u32 step_x;
    u32 step_y;
    s32 scale;
    s32 t_scale;
    u32 tmp2;
    s32 dy_g;
    u32 m_hi;
    s32 flags;
    u16 code;
    s32 id;
    u32 sub;
    u8 *p;

    id = arg1->f_0x1C;
    func_80042de0(&arg1->f_0x34);
    tmp2 = arg1->f_0x3A;
    t_scale = (s32)(arg2 * tmp2) * arg4;
    sp1C = arg2 << 8;
    sp.b = arg3;
    p = arg1->f_0x74 + (arg7 * 4);
    flags = arg1->f_0x32 >> 1;
    flags -= 0x20;
    flags &= 0x60;

    if (func_800434b8() < 0) {
        return 0;
    }
    func_80043398(&sp.a);
    if ((sp.a >> 9) == 0) {
        return 0;
    }
    if ((u32)sp.a > 0x7FFFU) {
        sp.a = 0x7FFF;
    }
    func_8004341c(&sp.b);
    dy_g = sp.a << 4;
    scale = t_scale / dy_g;
    m_hi = arg1->f_0x4;
    w_scaled = (u32)scale * m_hi;
    step_x = w_scaled / arg2;
    h_scaled = (u32)scale * arg1->f_0x6;
    x0 = (u32)sp.b & 0xFFFF0000U;
    y0 = (u32)sp.b << 16;
    sp.b = scale;
    step_y = h_scaled / arg2;

    if (step_x > 0x1FFFFU) {
        arg2--;
    }
    if (step_y > 0x1FFFFU) {
        sp1C -= 0x100;
    }

    sub = arg1->f_0x1E;
    if (id == 3 || id == 4) {
        if (sub & 1) {
            code = 2;
            if (sub == 0x1D) {
                code = 0x10;
            }
        } else {
            code = 0x21;
            if (sub != 0x12) {
                code = 0x22;
                flags = 0;
            }
        }
    } else if (id == 2 && sub == 0xD) {
        code = 2;
    } else if (id == 0x1A && sub == 9) {
        code = 0x10;
    } else {
        code = D_8011c860[id].f_0x2;
    }

loop:
    {
        u32 u0, v0, ya;
        arg0->f_0x3 = code;
        t_scale = (s8)p[2];
        m_hi = t_scale * (s32)step_x;
        tmp2 = (s8)p[3];
        dy_g = (s32)tmp2 * (s32)step_y;
        sub = x0 + m_hi;
        sp.b = sub;
        t_scale = sub + w_scaled;
        m_hi = 0xFFFF0000U;
        t_scale &= m_hi;
        sub &= m_hi;
        *(s32 *)((u32)&sp.b | (((u32)arg0 << 1) & 1U)) = sub;
        ya = y0 + dy_g;
        tmp2 = ya + h_scaled;
        tmp2 >>= 16;
        sp.a = ya;
        ya >>= 16;
        {
            u32 c4 = sub | ya;
            do { *(s32 *)((u32)&sp.a | (((u32)arg0 << 1) & 1U)) = ya; } while (0);
            arg0->f_0xC = (u32)t_scale | ya;
            sub |= tmp2;
            arg0->f_0x1C = (u32)t_scale | tmp2;
            arg0->f_0x4 = c4;
            arg0->f_0x14 = sub;
        }

        u0 = (u32)p[0] << 24;
        t_scale = u0 + (arg2 << 24);
        sp.b = u0;
        v0 = p[1];
        p += 4;
        arg0->f_0x24 = &D_80124128[id];
        { u32 s8 = sp1C << 8; v0 <<= 16; do { tmp2 = v0 + s8; } while (0); }
        {
            u32 c8 = u0 | v0 | flags;
            u32 c10 = u0 | tmp2;
            u32 c18;
            do { sp.a = v0; } while (0);
            c18 = (u32)t_scale | v0;
            arg0->f_0x8 = c8;
            arg0->f_0x20 = (u32)t_scale | tmp2;
            arg0->f_0x10 = c10;
            arg0->f_0x18 = c18;
        }
        ((s16 *)arg0)[0x11] = 1;
        ((s16 *)arg0)[0xD] = func_800434b8();
        arg0++;
        if (--arg3 != 0) {
            goto loop;
        }
    }

    if (((u32)arg0 << 1) & 1U) {
        s32 dm = (s32)arg2 * (s32)arg0;
        if (arg0->f_0x10) {
            arg0->f_0xC = x0 + (u32)dm;
        }
    }
    return 1;
}

void func_80084e04(Arg84E04 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern void func_80042de0(SVECTOR *);
    extern void func_8004341c(void *);
    extern Entry11c860 D_8011c860[];
    extern Entry124128 D_80124128[];

    QuadPkt pkt;
    SVECTOR v[4];
    s32 sx, sy;
    u32 dx, dy;
    union {
        u16 s;
        u8 b[2];
    } clut;
    Entry4 *p;
    s32 tpage;
    QuadPkt *pp = &pkt;
    u32 a, d, c, b;

    {
        s32 tx, ty;
        c = arg0->f3A * (arg3 >> 4);
        p = (Entry4 *)arg0->f74 + arg6;
        tx = ((s32)c * arg0->f04) >> 12;
        tpage = arg0->f32 >> 1;
        tpage -= 0x20;
        tpage &= 0x60;
        ty = ((s32)c * arg0->f06) >> 12;
        clut.s = D_8011c860[arg0->f1C].f2;
        sx = tx;
        dx = (u32)(arg1 * tx) >> 12;
        v[0].vz = 0;
        v[1].vz = 0;
        v[2].vz = 0;
        v[3].vz = 0;
        sy = ty;
        dy = (u32)(arg1 * ty) >> 12;
        arg1--;
    }
loop:
    a = (p->x * sx) >> 12;
    c = (p->y * sy) >> 12;
    b = a + dx;
    d = c + dy;
    v[0].vx = a;
    v[2].vx = a;
    v[1].vx = b;
    v[3].vx = b;
    v[0].vy = c;
    v[1].vy = c;
    v[2].vy = d;
    v[3].vy = d;

    a = p->u << 24;
    c = p->v << 16;
    b = a + (arg1 << 24);
    d = c + (arg1 << 16);

    func_80042de0(&v[0]);
    if (((u32)p << 1) & 1U) { pp->uv2 = d; }
    func_8004341c(&pp->xy0);
    {
        s32 z = func_800434b8();
        if (func_800434b8() < 0) {
            return;
        }
        func_80042f9c(&v[1], &v[2], &v[3]);
        if (((u32)z >> 9) == 0) {
            return;
        }
        if ((u32)z > 0x7FFFU) {
            return;
        }
        pp->uv0 = a | c | tpage;
        pp->uv1 = b | c;
        pp->uv2 = a | d;
        pp->uv3 = b | d;
        pp->tag = arg5 | ~0xFF;
        ((s16 *)&pp->uv2)[1] = z;
        func_80043460(&pp->xy1, &pp->xy2, &pp->xy3);
        pp->tex = &D_80124128[arg0->f1C];
        ((s16 *)&pp->uv3)[1] = 1;
        ((u8 *)&pp->tag)[3] = clut.b[1];
        D_800c76b0.f18204 = func_80044fdc(D_800c76b0.f18204, pp, 0);
        p++;
        if (--arg2 != 0) {
            goto loop;
        }
    }
}

void func_800850a4(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v0 = &D_8011c924;
    var_v1 = 0x300;
    do {
        (*(s16 *)((s8 *)(var_v0) + (0x22))) = 0;
        var_v1 -= 1;
        var_v0 += 0xA;
    } while (var_v1 != 0);
    func_8008456c();
}
