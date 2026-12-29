typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0xA];
    u16 fC;
    u16 fE;
    u16 f10;
    u8 f12;
    u8 f13;
    u16 f14;
    u16 f16;
    u16 f18;
    u8 f1A;
    u8 f1B;
} EvtPtr95;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 f6;
    u8 f7;
} EvtSub95;

typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x2C4];
    EvtPtr95 *f18530;
    u8 pad18534[0x1508];
    s32 f19A3C;
    u8 pad19A40[0x808];
    struct {
        s32 f0;
        u8 pad4[0x364];
    } f1A248[32];
    u8 pad20F48[0x686];
    u16 f215CE;
    u8 pad215D0[0x28];
    s16 f215F8;
    u8 pad215FA[0x34A];
    u8 f21944[0x1F];
    u8 f21963[0x10];
} GlobalC76B0;

typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
} GlobalFE288;

typedef struct {
    u8 pad0;
    s8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[0xD];
    s8 f11;
    s8 f12;
    u8 f13;
    u8 pad14[0x14];
    u8 f28;
    u8 f29;
    u8 pad2A[0x32];
    s16 f5C;
} Menu95;

typedef struct {
    u8 pad[0x368];
} Obj368;

typedef struct {
    u16 f0;
    u16 f2;
} FileInfo4;

extern void func_80038e98(s32, u32, void *, u32);
extern void func_8004ac04(s32, s32, s32, s32);
extern void func_80077adc(s32, s32);
extern void func_80083758(void *, u16);
extern void func_800946f0(void);
extern void func_80095280(void);

extern GlobalC76B0 D_800c76b0;
extern Obj368 D_800e190c[];
extern s32 D_800e8d48;
extern s32 D_800e8d68;
extern GlobalFE288 D_800fe288;
extern Menu95 D_8012bf98;
extern u8 D_8012fe04;
extern u8 D_8012fe48[];
extern FileInfo4 D_801302d0[];
extern FileInfo4 D_80130334[];

void func_8009562c(void) {
    GlobalC76B0 *g = &D_800c76b0;
    Menu95 *m = &D_8012bf98;

    switch (m->f2) {
        case 0: {
            u32 max_page;
            if (D_8012fe04 == 0) {
                max_page = D_801302d0[D_800c76b0.f21944[m->f11 * 8 + m->f12]].f0;
            } else {
                s8 x = m->f12;
                u8 half = x / 2;
                u8 rem = x % 2;
                if (rem == 0) {
                    max_page = D_80130334[D_800c76b0.f21963[half] >> 4].f0;
                } else {
                    max_page = D_80130334[D_800c76b0.f21963[half] & 0xF].f0;
                }
            }
            if (m->f29 != 0) {
                if (m->f28 < 0xAU) {
                    m->f29 = 0;
                }
                m->f28 -= 2;
            } else {
                if (m->f28 >= 0x51U) {
                    m->f29 = 1;
                }
                m->f28 += 2;
            }
            if (g->f18268 & 0x2000) {
                m->f2 = 6;
                func_8004ac04(0xAF0010, 0xE400, 0xA, 0);
                func_80077adc(0x04050000, 0);
            } else if (D_800c76b0.f19A3C < 0 && (g->f1825C & 0xA000)) {
                if (g->f1825C & 0x2000) {
                    if (m->f13 < max_page) {
                        m->f13++;
                        m->f2 = 2;
                        goto sfx_408;
                    }
                    m->f2 = 1;
                    func_80077adc(0x04040000, 0);
                }
                if ((g->f1825C & 0x8000) && m->f13 != 0) {
                    m->f13--;
                    m->f2 = 4;
sfx_408:
                    func_80077adc(0x04080000, 0);
                }
            }
            func_80095280();
            break;
        }
        case 1:
            if (D_800c76b0.f19A3C < 0) {
                if (g->f1825C & 0x8000) {
                    m->f2 = 0;
                    m->f29 = 0;
                    m->f28 = 2;
                }
            }
            if (g->f18268 & 0x3000) {
                m->f2 = 6;
                func_8004ac04(0xAF0010, 0xE400, 0xA, 0);
                func_80077adc(0x04060000, 0);
            }
            func_80095280();
            break;
        case 2:
        case 3:
            if (m->f3++ >= 0xBU) {
                if (m->f2 == 2) {
                    func_800946f0();
                    m->f5C = 0x138;
                    m->f2 = 3;
                } else {
                    m->f2 = 0;
                }
                m->f3 = 0;
                m->f29 = 0;
                m->f28 = 2;
            } else {
                if (m->f2 == 2) {
                    m->f5C -= D_8012fe48[m->f3];
                } else {
                    m->f5C -= D_8012fe48[0xB - m->f3];
                }
            }
            func_80095280();
            break;
        case 4:
        case 5:
            if (m->f3++ >= 0xBU) {
                if (m->f2 == 4) {
                    func_800946f0();
                    m->f5C = -0x106;
                    m->f2 = 5;
                } else {
                    m->f2 = 0;
                }
                m->f3 = 0;
                m->f29 = 0;
                m->f28 = 2;
            } else {
                if (m->f2 == 4) {
                    m->f5C += D_8012fe48[m->f3];
                } else {
                    m->f5C += D_8012fe48[0xB - m->f3];
                }
            }
            func_80095280();
            break;
        case 6:
            if (!(D_800fe288.fD00C & 0x80)) {
                EvtPtr95 *p = D_800c76b0.f18530;
                EvtSub95 *s;
                u8 idx, flg;
                p->f0 = 0;
                if (p->f1 & 0x80) {
                    s = (EvtSub95 *)&p->f14;
                } else {
                    s = (EvtSub95 *)&p->fC;
                }
                g->f215CE = s->f0;
                if (D_800c76b0.f215F8 >= 4) {
                    func_80083758(&D_800e8d68, s->f4);
                } else {
                    func_80083758(&D_800e8d48, s->f4);
                }
                idx = s->f6;
                if (idx < 0x20U) {
                    g->f1A248[idx].f0 = 0;
                }
                flg = s->f7;
                if (flg & 0x80) {
                    func_80038e98(5, ((u32)(flg & 0x60) >> 2) | 7, &D_800e190c[idx], idx);
                }
                func_80077adc(0x04050000, 0);
                m->f1 = 0;
            }
            D_8012fe04 = 0;
            break;
    }
}
