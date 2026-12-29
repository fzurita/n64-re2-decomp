typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    u8 padC[0x1C];
} Spr40;

typedef struct {
    u16 f0;
    u16 f2;
} Entry4;

typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
    u8 pad18208[0x973C];
    u8 f21944[0x1F];
    u8 f21963[0x100];
} GlobalC76B0;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[0xE];
    s8 f11;
    s8 f12;
    u8 f13;
    u8 pad14[0x15];
    u8 f29;
    u8 pad2A[0x32];
    s16 f5C;
    u16 f5E;
} MenuState;

extern s32 func_80043988(s32, Spr40 *, s32, s32);
extern void func_8004786c(Spr40 *, s32, s32, s32);
extern void func_800478ac(Spr40 *, s32, s32);
extern void func_800478b8(Spr40 *, s32, s32);
extern void func_800479bc(Spr40 *, s32, s32);
extern s32 func_8004a7a0(s32, u16, s32, s32, u8 *);

extern u8 *D_800c52dc;
extern GlobalC76B0 D_800c76b0;
extern MenuState D_8012bf98;
extern u8 D_8012fe04;
extern Entry4 D_801302d0[];
extern Entry4 D_80130334[];
extern u8 *D_8013a3a0[];

void func_80095280(void) {
    Spr40 *s = (Spr40 *)(D_800c52dc + 0x3F900);
    u32 i = 0;
    MenuState *m = &D_8012bf98;
    u16 val;
    u16 y;
    s32 st, q, two_q;

    if (D_8012fe04 == 0) {
        val = D_801302d0[D_800c76b0.f21944[m->f11 * 8 + m->f12]].f0;
    } else {
        st = (s8)(u8)m->f12;
        q = st / 2;
        two_q = q << 1;
        st = st - two_q;
        st = st & 0xFF;
        if (st == 0) {
            val = D_80130334[D_800c76b0.f21963[(u8)q] >> 4].f0;
        } else {
            val = D_80130334[D_800c76b0.f21963[(u8)q] & 0xF].f0;
        }
    }

    y = m->f5E;
    for (; i < 15; i++, y += 0x11) {
        u8 *ptr = D_8013a3a0[i];
        if (ptr != NULL && *ptr != 0) {
            func_8004a7a0(m->f5C, y, 0, 0x4000, ptr);
        }
    }

    s++;
    func_800478b8(s, 0x64, 0x3C);
    D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, s, 0, 0);

    s++;
    if (m->f13 == val) {
        func_800479bc(s, 0x2A, 0xE);
        func_800478ac(s, 0x38, 0xC);
        func_800478b8(s, 0x118, 0x6E);
        s->fA = 0;
        if (m->f2 == 1 || m->f2 == 0xE) {
            func_8004786c(s, 0x80, 0x80, 0x80);
        } else {
            func_8004786c(s, 0x30, 0x30, 0x30);
        }
    } else {
        func_800479bc(s, 0xC, 0xD);
        func_800478ac(s, 0x2A, 0xC);
        func_800478b8(s, m->f29 * 3 + 0x11A, 0x6E);
        s->fA = 0x40;
        func_8004786c(s, 0x80, 0x80, 0x80);
    }

    if (m->f2 < 2 || (m->f2 >= 0xD && m->f2 <= 0xE)) {
        D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, s, 0, 0);
    }

    s++;
    func_8004786c(s, 0x80, 0x80, 0x80);
    func_800478b8(s, (u16)(0xC - m->f29 * 3), 0x6E);

    if (m->f2 == 0 && m->f13 != 0) {
        D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, s, 0, 0);
    }
    if (m->f2 == 0xD && m->f13 != 0) {
        D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, s, 0, 0);
    }

    if (((u32)s << 1) & 1U) { two_q = D_8012fe04; D_8012fe04 = two_q; }
    if (((u32)m << 1) & 1U) { s32 b0 = D_8012fe04; st = (s32)m + 3; D_8012fe04 = b0 + st; }
}
