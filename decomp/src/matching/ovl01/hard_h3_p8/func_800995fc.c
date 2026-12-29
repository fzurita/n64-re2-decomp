typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec3;

typedef struct {
    u8 pad00[0x14];
    Vec3 *f14;
} ModelInfo;

typedef struct Actor Actor;
struct Actor {
    u32 flags;
    s32 f04;
    u8 id;
    u8 f09;
    u8 pad0A[2];
    u8 f0C;
    u8 pad0D[0x1B];
    s32 x;
    s32 y;
    s32 z;
    u16 f34;
    u16 f36;
    u16 f38;
    u16 f3A;
    u16 f3C;
    u16 f3E;
    u8 pad40[0x26];
    s16 f66;
    u8 pad68[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x76];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u32 f1AC;
    u8 pad1B0[0x48];
    s16 f1F8;
    s16 f1FA;
    s16 f1FC;
    u8 pad1FE[0xA];
    ModelInfo *f208;
    u8 pad20C[0x28];
    s32 f234;
    u8 pad238[0x26];
    u16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x1C];
    s32 f28C;
    u8 pad290[0x10];
    void (*f2A0)(Actor *);
    void (*f2A4)(Actor *);
    u8 pad2A8[6];
    u16 f2AE;
};

typedef struct {
    u8 pad[0x1A3C];
    u32 f1A3C;
    u8 pad2[0x1C];
    u32 f1A5C;
} Sub18000;

typedef struct {
    u8 pad00[0x18000];
    u8 f18000[0x25E];
    u16 f1825E;
    u8 pad18260[8];
    u32 f18268;
    u8 pad1826C[0x1C];
    Actor *f18288;
    Actor **f1828C;
    u8 pad18290[0x17AC];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x14];
    union {
        s16 s;
        u8 b[2];
    } f19A78;
    u8 pad19A7A[6];
    Actor player;
    u8 pad_after_player[0x19D38 - (0x19A80 + sizeof(Actor))];
    Actor *actor_list[34];
    void (*enemy_funcs[64])(Actor *);
    u8 pad_to_20F56[0x20F56 - (0x19DC0 + 64 * 4)];
    u16 f20F56;
    u8 pad20F58[0x31C];
    void (*f21274)(void);
    void (*f21278)(void);
    u8 pad2127C[0x212];
    u8 f2148E;
    u8 pad2148F[0x11];
    u16 f214A0;
    u8 pad214A2[0x156];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
    u8 pad215FE[0x10];
    u16 f2160E;
    u8 pad21610[0x20];
    u32 f21630;
} GlobalC76B0;

typedef struct {
    u8 pad00[0xCC];
    u8 fCC;
    s8 fCD;
    u8 fCE;
    u8 fCF;
} WorkE9174;

typedef struct {
    u8 pad00[0xD00C];
    u8 fD00C;
} MsgWork;

typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[0x3E];
    u32 f40;
    u32 f44;
    u8 pad48[0x34];
    u16 f7C;
    u8 pad7E[0x710];
    u8 f78E;
} MainCtrl;

extern u32 D_80012110;
extern s32 D_800c4eac;
extern s32 D_800c4f64;
extern s32 D_800c7640;
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e90e8;
extern s32 D_800e90ec;
extern s32 D_800e90f0;
extern s32 D_800e90f8;
extern s32 D_800e9104;
extern s32 D_800e911c;
extern s32 D_800e9120;
extern WorkE9174 D_800e9174;
extern u8 D_800e9183;
extern u8 D_800e9243;
extern MsgWork D_800fe288;
extern u32 D_8010bfa8;
extern s32 D_80110e20;
extern u32 D_80112538;
extern u8 D_8012bfa8;
extern s32 D_801314b8;
extern s8 D_801314bc[];
extern MainCtrl D_80131780;
extern u32 D_8013a3f0;
extern u32 D_8013a3f4;
extern Vec3 D_8013a400;
extern Vec3 D_8013a410;
extern SVec3 D_8013a420;
extern u8 D_8015b030;

void func_8000d3d0(char *, char *, ...);
void func_800270a8(void);
void func_800274e4(s32, s32);
void func_800274f8(s32, s32, s32, s32);
void func_800275c0(s32, s32, s32, s32);
s32 func_8002767c(s32);
void func_80027874(void);
void func_80033a60(ModelInfo *, s16, s16, u32);
void func_80033b7c(void);
void func_80039228(void);
s32 func_80040bb4(s32);
void func_80042ad8(void);
void func_80042af4(s32);
void func_8004a3e0(Actor *);
void func_8004a554(void);
void func_8004a7a0(s32, s32, s32, s32, char *, ...);
void func_8004a7c8(s32, s32, s32, s32, char *, ...);
void func_8004cca8(s32, s32);
void func_8004cd08(s32);
void func_8004cd54(s32, void *);
void func_8004cd88(s32);
void func_8004ce40(void *);
s32 func_8004cef8(s32);
void func_8004dbf8(Actor *);
void func_8004dcb8(Actor *, s32);
void func_8004feac(void);
void func_80050364(void);
void func_80052df4(void);
void func_80052f40(void);
void func_800559b0(Actor *);
void func_80062930(void);
u32 func_800667d4(Vec3 *, s32, s32, s32);
u16 func_80069f1c(Vec3 *, s32, s32, s32);
void func_8006d998(void);
void func_80074be8(void);
void func_80074f70(void);
void func_80075ef8(void);
void func_80077adc(s32, s32);
s32 func_800837ac(u32 *, s32);
void func_800837d0(s16, SVec3 *, SVec3 *);
void func_80083a4c(Actor *);
void func_80083ac4(void);
void func_80083afc(s32);
void func_80084510(void);
void func_80088990(Actor *, s32, u32, s32 *);
u32 func_8008b028(void);
void func_800995e0(void);
void func_8009acec(void);
void func_8009ad3c(void);
void func_8009af70(void);
void func_8009b138(void);
s32 func_8009b224(void);
void func_8015fde0(void);

void func_800995fc(void) {
    char buf[24];
    GlobalC76B0 *g = &D_800c76b0;
    s16 timer_sub;
    s16 timer_frm;

    func_8015fde0();
    D_800e911c = -1;
    D_800e9120 = -1;
    func_800995e0();
    if (g->f19A3C & 0x2000) {
        D_800e90f8 = 1;
    }
    func_8004cd88(1);
    timer_frm = 0;
    timer_sub = 8;
    D_800c76b0.f19A60 = 0;
    D_8013a3f0 = 0;
    D_8010bfa8 <<= 1;
    goto case3_enter;

demo_end:
    func_80075ef8();
    goto exit_main;

    while (1) {
        if (!(D_800c76b0.f19A3C & 0x40000000)) {
            break;
        }
        if (D_80110e20 != 0) {
            func_8004a7a0(0xA, 0x32, 0, 0, "PL EMD AREA overflow by %d bytes", D_80110e20);
        }
        if (0) {
            func_8004a7a0(0xA, 0x32, 0, 0, "ROOM AREA overflow by %d bytes", 0);
        }
        if (D_800c4f64 != 0) {
            switch (D_800e9104) {
            case 0:
            case 1:
            case 2:
                func_8000d3d0(buf, "%2d:     ", D_800c7640);
                break;
            case 3:
                func_8000d3d0(buf, "%2d:  XXX", D_800c7640);
                break;
            case 4:
                func_8000d3d0(buf, "%2d: XXXX", D_800c7640);
                break;
            default:
                func_8000d3d0(buf, "%2d:XXXXX", D_800c7640);
                break;
            }
            func_8004a7a0(0xC8, 0x14, 0, 0, "%s", buf);
        }
        if (D_800c4eac != 0) {
            func_8000d3d0(buf, "%1x%02x%1x", D_800c76b0.f215F8 + 1, D_800c76b0.f215FA, D_800c76b0.f215FC);
            func_8004a7a0(0xBE, 0x23, 0, 0, buf);
            func_8000d3d0(buf, "%s", D_80012110);
            func_8004a7a0(0xBE, 0x32, 0, 0, buf);
            func_8000d3d0(buf, "0x%08x", func_8008b028());
            func_8004a7a0(0xBE, 0x41, 0, 0, buf);
            func_8000d3d0(buf, "0x%08x", D_80112538);
            func_8004a7a0(0xBE, 0x50, 0, 0, buf);
            func_8000d3d0(buf, "0x%08x", D_80112538);
            func_8004a7a0(0xBE, 0x50, 0, 0, buf);
            func_8000d3d0(buf, "%04x %04x", D_800e90e8, D_800e90ec);
            func_8004a7a0(0xBE, 0x5F, 0, 0, buf);
            func_8000d3d0(buf, "%04x", D_800e90f0);
            func_8004a7a0(0xBE, 0x6E, 0, 0, buf);
        }

        D_80131780.f40 = 0;
        if (D_800e9174.fCC == 0) {
            if (D_800c76b0.f19A3C & 4) {
                if (++timer_frm == 0x10) {
                    func_8004cca8(1, 3);
                    D_800fe288.fD00C = 0;
                    timer_frm = -0x7530;
                }
                goto after_logic;
            }

            if ((D_800c76b0.f19A3C & 0x2000) && D_80131780.f00 == 0 && g->f20F56 > D_80131780.f7C) {
                g->f2148E = D_80131780.f78E;
                D_800c76b0.f19A60 |= 0xFF000000;
                if (D_800e9174.fCF != 0) {
                    func_800274f8(0x200, 0x800, 7, 1);
                } else {
                    func_800274f8(0x200, 0x200, 7, 1);
                }
                D_80131780.f00 = 2;
            }

            switch (D_80131780.f00) {
            case 1:
                if (D_800fe288.fD00C & 0x80) {
                    break;
                }
                if (func_8002767c(0) == 0) {
                    break;
                }
                D_800c76b0.f19A60 |= 0xFF000000;
                if (!(D_800c76b0.f19A5C & 0x8000) && !(D_800c76b0.f19A3C & 0x40000)) {
                    D_800c76b0.f19A3C |= 0x10000;
                    func_800274e4(1, 0);
                    g->f19A60 = 0;
                    D_8013a3f0 = 0;
                    D_800c76b0.f19A3C |= 0x4000;
                    func_8009ad3c();
                    goto case3_post;
                }
                func_800274f8(0x200, 0x1800, 7, 1);
                D_80131780.f00 = 2;
                /* fallthrough */

            case 2:
                if (func_8002767c(0) == 0) {
                    break;
                }
                func_800274f8(0x200, 0, 7, 1);
                func_800275c0(0, 0x7FFF, 0xFFFF, 0);
                func_8004cd88(2);
                if ((D_800c76b0.f19A3C & 0x2000) && g->f20F56 > D_80131780.f7C) {
                    goto demo_end;
                }
                {
                Sub18000 *s18;
                g->f19A60 = 0;
                D_8013a3f0 = 0;
                s18 = (Sub18000 *)((u32)D_800c76b0.f18000 | (((u32)D_800c76b0.f18000 << 1) & 1U));
                s18->f1A3C |= 0x4000;
                if (s18->f1A5C & 0x8000) {
                    if (s18->f1A3C & 0x08000000) {
                        s18->f1A3C &= ~0x08000000;
                        func_80052df4();
                        D_800e90f8 = 1;
                        func_8004cca8(1, 4);
                    } else {
                        func_80052df4();
                        D_800e90f8 = 1;
                        func_8004cca8(1, 8);
                        func_8004cd88(1);
                    }
                    D_8013a3f0 = D_80131780.f44;
                    D_80131780.f44 = 0;
                    D_800c76b0.f19A5C &= ~0x40;
                    D_800c76b0.f19A5C &= ~0x8000;
                } else if (s18->f1A3C & 0x40000) {
                    D_800c76b0.f19A3C = s18->f1A3C & ~0x40000;
                    func_8004cca8(1, 2);
                    D_8013a3f0 = D_80131780.f44;
                    D_80131780.f44 = 0;
                    func_8004cd88(1);
                    D_80131780.f00 = 3;
                    D_800c76b0.f19A3C &= ~0x400;
                    goto case3_enter;
                }
                }
                func_8004cd88(1);
                D_80131780.f00 = 3;
                /* fallthrough */

            case 3:
            case3_enter:
                g->f18288 = &g->player;
                g->player.f04 = 0;
                func_800559b0(&g->player);
            case3_post:
                D_8013a3f0 |= g->f19A60;
                D_800c76b0.f19A3C &= ~0x4000;
                D_800c76b0.f19A60 |= 0xEF000000;
                if (func_8009b224() == 0) {
                    func_800274f8(0x200, -0x1800, 7, 1);
                }
                if ((D_800c76b0.f19A3C & 8) && *(s32 *)&g->f215F8 == 0x1C) {
                    if (timer_frm == 0) {
                        timer_frm = 0x1D;
                        g->f2160E--;
                    } else {
                        timer_frm--;
                    }
                    timer_sub = timer_frm;
                }
                D_80131780.f00 = 5;
                break;

            case 4:
                D_800c76b0.f19A60 |= 0xFF000000;
                D_80131780.f00 = 5;
                break;

            case 5:
                if (func_8002767c(0) != 0) {
                    break;
                }
                g->f19A60 = D_8013a3f0;
                D_80131780.f00 = 0;
                break;

            case 6:
                while (D_80131780.f00 == 6) {
                    func_8004cd88(1);
                }
                break;

            case 7:
                func_8004cd54(1, (void *)func_80052f40);
                D_80131780.f00 = 0;
                goto end_frame;
            }

            if (!(D_800c76b0.f19A5C & 0x01000000)) {
                if (D_800c76b0.f19A5C & 0x08000000) {
                    s32 color = 1;
                    if (D_800c76b0.f19A3C & 8) {
                        if (timer_frm >= 0x1E || !(D_8013a3f4 & 0x08000000)) {
                            timer_frm = 0;
                            timer_sub = 0;
                            g->f2160E++;
                        }
                        func_8004a7c8(0x68, 0x20, 0, 2, "%2d^%d%d=%d%d",
                                      (s16)((s16)g->f2160E / 60),
                                      (s16)(((s16)g->f2160E % 60) / 10),
                                      (s16)(((s16)g->f2160E % 60) % 10),
                                      (s16)(timer_frm / 3),
                                      D_801314bc[(s16)(timer_sub % 9)]);
                        if ((s16)g->f2160E == 0x176F && timer_frm == 0x1B) {
                            timer_sub = 8;
                        } else if (D_80131780.f00 == 0 && func_8002767c(0) != 0) {
                            if (*(s32 *)&g->f215F8 != 0x1C) {
                                timer_frm++;
                                timer_sub = timer_frm;
                            }
                        }
                    } else {
                        if (timer_frm >= 0x1E || !(D_8013a3f4 & 0x08000000)) {
                            timer_frm = 0;
                            timer_sub = 8;
                            g->f2160E--;
                        }
                        if ((s16)g->f2160E < 60) {
                            color = 2;
                        }
                        if ((s16)g->f2160E >= 0) {
                            func_8004a7c8(0x68, 0x20, color, 2, "%2d^%d%d=%d%d",
                                          (s16)((s16)g->f2160E / 60),
                                          (s16)(((s16)g->f2160E % 60) / 10),
                                          (s16)(((s16)g->f2160E % 60) % 10),
                                          9 - (s16)(timer_frm / 3),
                                          timer_sub);
                        } else {
                            func_8004a7c8(0x68, 0x20, 2, 0, " 0^00=00");
                        }
                        if ((s16)g->f2160E < 0) {
                            {
                            s32 ok = (D_80131780.f00 == 0 && func_8002767c(0) != 0 && func_8004cef8(1) == 0);
                            if (ok) {
                                D_800c76b0.f19A5C &= ~0x08000000;
                                timer_frm = 0;
                                timer_sub = 0;
                                D_800c76b0.f19A3C |= 4;
                            }
                            }
                            goto after_logic;
                        }
                        if (D_80131780.f00 == 0 && func_8002767c(0) != 0) {
                            timer_sub -= 3;
                            timer_frm++;
                            if (timer_sub <= 0) {
                                timer_sub = 8;
                            }
                        }
                    }
                }

                D_8013a3f4 = g->f19A5C;
                if (g->f21274 != NULL) {
                    g->f21274();
                }
                if (!(D_800c76b0.f19A5C & 0x100)) {
                    func_80083afc(0);
                }
                func_8006d998();

                if (func_8004cef8(1) == 0 && D_800e9183 == 0 && D_80131780.f00 == 0 &&
                    !(D_800c76b0.f19A5C & 0x40) && !(D_800c76b0.f19A60 & 0x01000000) &&
                    g->player.f26F == 0 && !(D_800c76b0.f19A3C & 0x04000200)) {
                    if ((D_800c76b0.f1825E & 0x100) && !(D_800c76b0.f19A5C & 0x8000)) {
                        D_800c76b0.f19A3C |= 0x08000000;
                        D_800c76b0.f19A5C |= 0x8000;
                    }
                    if ((D_800c76b0.f18268 & 0x4000) && !(D_800c76b0.f19A5C & 0x10)) {
                        D_800c76b0.f19A5C |= 0x8000;
                    }
                    if ((D_800c76b0.f1825E & 2) && !(D_800c76b0.f19A5C & 0x10)) {
                        D_800c76b0.f19A5C |= 0x8000;
                        D_8012bfa8 = 3;
                    }
                    if (D_800c76b0.f19A5C & 0x8000) {
                        D_800c76b0.f19A5C |= 0x40;
                        D_80131780.f44 = g->f19A60;
                        D_80131780.f00 = 1;
                        D_800c76b0.f19A60 |= 0xFF000000;
                        if (D_8012bfa8 != 2) {
                            func_80077adc(0x04060000, 0);
                        }
                        goto after_logic;
                    }
                }

                func_80083ac4();
                D_80131780.f40 |= 1;
                {
                    Actor *pl1 = &g->player;
                    Actor **ap;
                    g->f19A78.s = g->f19A78.b[1];
                    for (ap = &g->actor_list[1]; ap != g->f1828C; ap++) {
                        Actor *a = *ap;
                        if (((u32)a << 1) & 1U) { a->f66 = timer_frm; a->f1F8 = timer_frm; }
                        g->f18288 = a;
                        if ((a->flags & 1) && !(a->f1AA & 0x8000)) {
                            s32 dx = a->x - pl1->x;
                            s32 dz = a->z - pl1->z;
                            a->f28C = func_80040bb4(dx * dx + dz * dz);
                            g->enemy_funcs[a->id - 0x10](a);
                        }
                    }
                }
                {
                    u32 off1 = 0x18000;
                    Actor *pl = &g->player;
                    *(Actor **)((u8 *)g + off1 + 0x288) = pl;
                    if (!(pl->f1AA & 0x8000)) {
                        func_800559b0(pl);
                        func_8004dbf8(pl);
                        func_8004dcb8(pl, 0x8000);
                        func_80083a4c(pl);
                        D_8013a400.x = pl->f1F8;
                        D_8013a400.z = pl->f1FC;
                        pl->f1AC |= func_800667d4(&D_8013a400, 0x1C2, 1 << pl->f1A2, 0x8000) << 16;
                    }
                }
                func_8004feac();
                func_80074be8();
                if (g->f21278 != NULL) {
                    g->f21278();
                }
            }

            if ((D_800c76b0.f19A3C & 0x04000000) && func_8004cef8(1) == 0 && D_800e9183 == 0) {
                func_8004cca8(1, 3);
                D_800c76b0.f19A3C &= ~0x04000000;
            }
        }

    after_logic:
        if (D_800c76b0.f19A5C & 0x10000) {
            func_8004a554();
        }
        if (!(D_800c76b0.f19A3C & 0x100000)) {
            func_80062930();
        }
        if (D_80131780.f01 & 1) {
            func_8009af70();
        }
        func_80042af4(0);
        {
        Actor **ap = &g->actor_list[0];
        while (1) {
            Actor *a;
            ModelInfo *mi;
            if (ap == g->f1828C) {
                break;
            }
            a = *ap;
            g->f18288 = a;
            if (a->f0C != D_801314b8 && (a->flags & 1)) {
                mi = a->f208;
                if (((u32)a << 1) & 1U) { a->f28C = (s32)&g->player; a->f120 = (s32)&g->player; }
                if (a == &g->player) {
                    D_8013a420.x = a->f2AE;
                    D_8013a420.z = 0;
                    func_800837d0(a->f66, &D_8013a420, &D_8013a420);
                    D_8013a410.x = mi->f14->x + D_8013a420.x;
                    D_8013a410.y = mi->f14->y;
                    D_8013a410.z = mi->f14->z + D_8013a420.z;
                    a->f25E = func_80069f1c(&D_8013a410, 0, a->f09 << 8, 0);
                } else {
                    a->f25E = func_80069f1c(mi->f14, 0, a->f09 << 8, 0);
                }
                if (a->f2A0 != NULL) {
                    a->f2A0(a);
                }
                func_80088990(a, a->f234, a->flags, &a->x);
                if (D_800c76b0.f19A5C & 0x10000) {
                    func_8004a3e0(a);
                }
                func_80033a60(mi, a->f25E + 2, a->f66, (a->flags & 0x400) >> 9);
                if (a->f2A4 != NULL) {
                    a->f2A4(a);
                }
                a->f34 = a->x;
                a->f36 = a->y;
                a->f38 = a->z;
                a->f3A = a->f120;
                a->f3C = a->f124;
                a->f3E = a->f128;
            }
            ap++;
        }
        }

        func_80050364();
        func_80042ad8();
        if (D_80131780.f01 != 0) {
            func_8009b138();
        }
        func_800270a8();
        if (D_80131780.f40 != 0) {
            func_80039228();
        }
        func_80084510();
        func_80033b7c();
        func_80074f70();

    end_frame:
        if (D_800c76b0.f19A3C & 0x200000) {
            func_800274e4(2, 1);
        }
        func_8004cd88(1);
        if (D_800c76b0.f19A3C & 0x200000) {
            func_8004cd08(6);
        }
    }
    if (!(D_800c76b0.f19A3C & 8) && !(D_800c76b0.f19A5C & 0x40000000) &&
        (D_800c76b0.f19A3C & 0x20080) == 0x20000 && func_800837ac(&g->f21630, 6) == 0 &&
        g->f214A0 == 0) {
        D_800c76b0.f19A3C |= 0x80;
    }

exit_main:
    func_80052df4();
    func_800274e4(2, 1);
    D_8010bfa8 >>= 1;
    if ((D_800c76b0.f19A3C & 0x2000) && D_800e9174.fCF == 0) {
        func_80027874();
        D_800e9174.fCD = 0;
        D_800c76b0.f19A3C |= 2;
        func_8004cd54(1, (void *)func_8009acec);
    } else {
        D_800e9243 = 1;
        if (((u32)g << 1) & 1U) { D_800e9183 = D_800e9243; D_800e9183 = D_800e9243; }
        func_80027874();
    }
    func_8004ce40(&D_8015b030);
}
