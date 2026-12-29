typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    s32 m[8];
} Matrix32;

typedef struct {
    u8 pad00[4];
    Matrix32 mat;
    s16 f24;
    s16 f26;
    s16 f28;
    u8 pad2A[0x2A];
    s16 f54;
    s16 f56;
    s16 f58;
    u8 pad5A[2];
    s32 f5C;
    Matrix32 *f60;
    u8 pad64[4];
    u8 f68[0x40];
    u32 fA8;
    u32 fAC;
    u8 padB0[4];
    u8 *fB4;
    u8 padB8[0x14];
    s32 fCC;
    u8 padD0[0x40];
} ModelSlot;

typedef struct {
    ModelSlot header;
    ModelSlot ps[9];
} FileModelGroup;

typedef struct {
    u8 pad00[8];
    struct {
        u8 pad00[4];
        struct {
            u8 pad00[8];
            u8 *rgba;
        } *f04;
    } *f08;
} TagObj;

typedef struct {
    u8 pad00[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
    u8 pad19A40[0x7F04];
    u8 f21944[0x1F];
    u8 f21963[8];
    u8 f2196B;
} GlobalC76B0;

typedef struct {
    u8 f00;
    s8 f01;
    u8 f02;
    u8 f03;
    s8 f04;
    u8 pad05[0xC];
    s8 f11;
    s8 f12;
    u8 f13;
    u8 pad14[2];
    s8 f16;
    u8 pad17[0x11];
    u8 f28;
    u8 f29;
    u8 pad2A[4];
    u16 f2E;
    u16 f30;
    s16 f32;
    u16 f34;
    u8 pad36[4];
    u16 f3A;
    u16 f3C;
    u8 pad3E[2];
    u16 f40;
    u8 pad42[4];
    u16 f46;
    u8 pad48[6];
    u16 f4E;
    u8 pad50[0xC];
    s16 f5C;
} FileMenuWork;

typedef struct {
    u16 f00;
    u16 f02;
} PageEntry;

extern u8 *D_800c52dc;
extern GlobalC76B0 D_800c76b0;
extern u16 D_800e1124;
extern Matrix32 D_800e9028;
extern FileMenuWork D_8012bf98;
extern ModelSlot D_8012c000[];
extern ModelSlot D_8012c110[];
extern TagObj *D_8012f930;
extern TagObj *D_8012f934;
extern u32 D_8012f938[4];
extern u8 D_8012f948[];
extern s32 D_8012fa70;
extern s32 D_8012fa7c;
extern u8 D_8012fe04;
extern PageEntry D_801302d0[];
extern PageEntry D_80130334[];
extern u8 *D_8013a384;

static inline u8 get_f21944(s8 row, s8 col) {
    GlobalC76B0 *g = &D_800c76b0;
    s32 r = row * 8;
    return g->f21944[r + col];
}
static inline u8 get_f21944_0(s8 row) {
    GlobalC76B0 *g = &D_800c76b0;
    s32 r = row * 8;
    u8 ret = g->f21944[r];
    if (ret == 0xFF) { if (((u32)row << 1) & 1U) return 0; }
    return ret;
}
static inline u8 has_ex_file(FileMenuWork *work) {
    u8 ret = 0;
    if (D_800c76b0.f2196B != 0xFF) {
        if (work->f12 < D_800c76b0.f2196B) {
            if (((u32)work << 1) & 1U) ret = 2;
            ret = 1;
        }
    }
    return ret;
}

s32 func_80004cfc(s32, u8 *, s32, char *);
void func_800274e4(s32, s32);
void func_8006c070(s32);
void func_80077adc(s32, s32);
void func_800824b0(u8 *);
void func_800824b8(void *);
void func_800828ac(s32 *, s32 *);
void func_80082d10(s32 *, s32 *);
void func_80085398(u8 *, u8 *, s32);
u8 *func_800874d4(u8 *, u32 *, u32 *, u32, u8 *);
void func_8008c25c(s32, s32, s32, s32);
void func_80090584(s32);
void func_800946f0(void);
void func_80095280(void);
void func_80096e74(s32);
void func_80096f68(s32);
void func_80098a04(u8 *);
void func_80098b08(void);
void func_80098c08(u8 *);
void func_80098f10(void);

void func_8008f458(void) {
    FileMenuWork *work = &D_8012bf98;
    GlobalC76B0 *pad = &D_800c76b0;

    work->f16 = 0;
    switch (work->f02) {
    case 0:
        {
            u8 *buf;
            s32 i;
            s32 j;
            u8 v;

            func_8006c070(0);
            func_80085398(D_800c52dc + 0x44800, D_800c52dc + 0x53E18, 0);
            { u8 *p = D_800c52dc + 0x44800; D_8013a384 = (u8 *)(((u32)p + 7) & ~7); buf = D_8013a384; }
            D_8013a384 = (u8 *)(((u32)D_8013a384 + func_80004cfc(0x1F5E, buf, 0, "FILEM") + 7) & ~7);
            func_800824b8(buf);

            {
                u32 base = (u32)D_8012c000; u32 base4 = base + 4;
                i = 4;
                do {
                    ModelSlot *p;
                    i--;
                    p = (ModelSlot *)(i * 2720 + base);
                    p->fCC = -1;
                    p->fB4 = buf;
                    p->f5C = 0x808080;
                    p->f56 = 0xC00;
                    p->f60 = &D_800e9028;
                    p->mat.m[5] = 0;
                    p->f24 = 0;
                    p->mat.m[6] = 0;
                    p->f26 = 0;
                    p->mat.m[7] = 0;
                    p->f28 = 0;
                    p->f54 = 0;
                    p->f58 = 0;
                    p->mat = D_800e9028;
                    D_8013a384 = func_800874d4(D_8013a384, &p->fA8, &p->fAC, D_8012f938[i], p->f68);
                    j = (i == 3) ? 16 : 8;
                    do {
                        j--;
                        p = &D_8012c110[i * 10 + j];
                        p->fCC = -1;
                        p->f5C = 0x808080;
                        p->mat.m[5] = 0;
                        p->f24 = 0;
                        p->f54 = 0;
                        p->mat.m[6] = 0;
                        p->f26 = 0;
                        p->f56 = 0;
                        p->mat.m[7] = 0;
                        p->f28 = 0;
                        p->f58 = 0;
                        p->f60 = (Matrix32 *)(base4 + i * 2720);
                        p->mat = D_800e9028;
                    } while (j != 0);
                    if (((u32)p << 1) & 1U) { *(u32 *)0x104 = base; *(u32 **)288 = &D_8012f938[i]; *(u32 **)292 = &D_8012f938[i]; *(u32 **)296 = &D_8012f938[i]; *(u32 **)300 = &D_8012f938[i]; *(s32 *)304 = i * 10; *(s32 *)308 = i * 2720; *(u8 **)312 = (u8 *)(base4 + i * 2720); *(u8 **)316 = (u8 *)(base4 + i * 2720); *(u8 **)320 = (u8 *)(base4 + i * 2720); *(s32 *)324 = i; *(s32 *)328 = i; *(u8 **)332 = buf; *(u8 **)336 = buf; }
                } while (i != 0);
            }

            D_8012f930 = (TagObj *)D_8013a384;
            D_8013a384 = (u8 *)(((u32)D_8013a384 + func_80004cfc(0x1F5A, D_8013a384, 0, "TAG") + 7) & ~7);
            func_800824b8(D_8012f930);
            D_8012f930->f08->f04->rgba[0] = 0xB0;
            D_8012f930->f08->f04->rgba[1] = 0xC8;
            D_8012f930->f08->f04->rgba[2] = 0x78;
            D_8012f930->f08->f04->rgba[3] = 0;

            D_8012f934 = (TagObj *)D_8013a384;
            D_8013a384 = (u8 *)(((u32)D_8013a384 + func_80004cfc(0x1F5A, D_8013a384, 0, "TAG") + 7) & ~7);
            func_800824b8(D_8012f934);
            D_8012f934->f08->f04->rgba[0] = 0;
            D_8012f934->f08->f04->rgba[1] = 0;
            D_8012f934->f08->f04->rgba[2] = 0;
            D_8012f934->f08->f04->rgba[3] = 0;

            func_80096e74(1);
            func_80098a04(D_8013a384);
            work->f11 = 0;
            work->f4E = 0x11E;
            work->f30 = 0x400;
            work->f12 = 0;
            work->f2E = 0;
            if (work->f11 != 3) {
                v = get_f21944_0(work->f11);
            } else {
                v = D_800c76b0.f2196B;
            }
            if (v != 0xFF) {
                work->f12 = 0;
            } else {
                func_80090584(0);
            }
            func_80082d10(&D_8012fa70, &D_8012fa7c);
            work->f02 = 1;
            work->f03 = 0;
        }
        /* fallthrough */

    case 1:
        if (work->f03++ >= 12) {
            work->f02 = 3;
            work->f03 = 0;
        }
        work->f3A += (work->f03 + 1) * 2;
        work->f4E -= (work->f03 + 2) * 2;
        work->f40 -= 6;
        func_80098b08();
        func_80098f10();
        break;

    case 2:
        if (work->f03++ >= 12) {
            work->f01 = 6;
            work->f02 = 0;
        }
        work->f3A -= 0xE;
        work->f4E += 0xD;
        work->f40 += 6;
        func_80098b08();
        func_80098f10();
        if (work->f03 >= 13) {
            work->f03 = 0;
            func_800828ac(&D_8012fa70, &D_8012fa7c);
        }
        break;

    case 3:
        func_8006c070(1);
        if (D_800c76b0.f19A3C < 0) {
            if (pad->f1825C & 0x8000) {
                work->f02 = 4;
                func_80077adc(0x040A0000, 0);
            }
            if (pad->f1825C & 0x2000) {
                work->f02 = 5;
                func_80077adc(0x040A0000, 0);
            }
        }
        if ((pad->f18268 & 0x1000) && work->f11 != 3 && get_f21944(work->f11, 0) != 0xFF) {
            work->f13 = 0;
            work->f02 = 6;
            func_80077adc(0x04060000, 0);
        } else if ((pad->f18268 & 0x1000) && work->f11 == 3 && D_800c76b0.f2196B != 0xFF) {
            work->f13 = 0;
            work->f02 = 6;
            func_80077adc(0x04060000, 0);
        } else if (pad->f18268 & 0x2000) {
            work->f02 = 2;
            func_80077adc(0x04050000, 0);
        }
        func_80098b08();
        func_80098f10();
        break;

    case 4:
    case 5:
        if (work->f03++ >= 10) {
            u8 v;
            if (work->f02 == 4) {
                work->f11--;
                if (work->f11 < 0) {
                    work->f11 = 3;
                }
            } else {
                work->f11++;
                if (work->f11 >= 4) {
                    work->f11 = 0;
                }
            }
            if (work->f11 != 3) {
                v = get_f21944_0(work->f11);
            } else {
                v = D_800c76b0.f2196B;
            }
            if (v != 0xFF) {
                work->f12 = 0;
            } else {
                func_80090584(0);
            }
            work->f30 = 0x400;
            work->f32 = 0;
            work->f02 = 3;
            work->f03 = 0;
            work->f04 = 0;
            if (pad->f1825C & 0x8000) {
                work->f02 = 4;
                func_80077adc(0x040A0000, 0);
            }
            if (pad->f1825C & 0x2000) {
                work->f02 = 5;
                func_80077adc(0x040A0000, 0);
            }
        } else {
            if (work->f02 == 4) {
                work->f30 -= work->f03 * 0x10;
            } else {
                work->f30 += work->f03 * 0x10;
            }
        }
        func_80098b08();
        func_80098f10();
        break;

    case 6:
        if (work->f03++ >= 11) {
            work->f02 = 8;
            work->f03 = 0;
        } else {
            work->f2E += work->f03 * 4 + 0x14;
        }
        func_80098f10();
        break;

    case 7:
        if (work->f03++ >= 11) {
            work->f02 = 3;
            work->f03 = 0;
        } else {
            work->f2E -= work->f03 * 4 + 0x14;
        }
        func_80098f10();
        break;

    case 8:
    case 9:
        if (work->f03++ >= 11) {
            if (work->f02 == 8) { work->f02 = 10; } else { work->f02 = 7; }
            work->f03 = 0;
        }
        func_80098f10();
        break;

    case 10:
        {
            s32 prev = work->f12;

            if (D_800c76b0.f19A3C < 0) {
                if (pad->f1825C & 0x1000) {
                    func_80090584(1);
                }
                if (pad->f1825C & 0x4000) {
                    func_80090584(0);
                }
                if (prev != work->f12) {
                    func_80077adc(0x04040000, 0);
                }
            }
            if ((pad->f18268 & 0x1000) && work->f11 != 3 && get_f21944(work->f11, work->f12) != 0xFF) {
                work->f02 = 0xB;
                work->f13 = 0;
                D_8012fe04 = 0;
                func_800946f0();
                func_80098c08(D_8013a384);
                func_80077adc(0x04060000, 0);
            } else if ((pad->f18268 & 0x1000) && work->f11 == 3 && has_ex_file(work)) {
                work->f02 = 0xB;
                work->f13 = 0;
                D_8012fe04 = 1;
                func_800946f0();
                func_80098c08(D_8013a384);
                func_80077adc(0x04060000, 0);
            } else if (pad->f18268 & 0x2000) {
                work->f02 = 9;
                func_80077adc(0x04050000, 0);
            }
            if (work->f11 != 3) {
                func_8008c25c(0x10, 0xCB, 2, get_f21944(work->f11, work->f12) + 0x68);
            } else {
                s8 idx = work->f12;
                u8 half = idx / 2;
                u8 rem = idx % 2;
                if (rem == 0) {
                    func_8008c25c(0x10, 0xCB, 2, (D_800c76b0.f21963[half] >> 4) + 0x81);
                } else {
                    func_8008c25c(0x10, 0xCB, 2, (D_800c76b0.f21963[half] & 0xF) + 0x81);
                }
            }
            func_80098f10();
        }
        break;

    case 11:
        if (work->f03++ >= 14) {
            work->f02 = 16;
            work->f03 = 0;
            work->f5C = 0x138;
            func_80077adc(0x04080000, 0);
            func_800274e4(4, 1);
        } else {
            work->f4E += 0x16;
            work->f3C -= 0x16;
            work->f46 -= 0x13;
            work->f34 += 0x15;
            work->f3A += 0x15;
            func_80098f10();
        }
        break;

    case 12:
    do_case12:
        if (work->f03++ >= 13) {
            func_800274e4(4, 0xD);
            work->f02 = 10;
            work->f03 = 0;
            work->f4E -= 0x16;
            work->f3C += 0x16;
            work->f46 += 0x13;
            work->f34 -= 0x15;
            work->f3A -= 0x15;
            func_80098a04(D_8013a384);
        } else {
            work->f4E -= 0x16;
            work->f3C += 0x16;
            work->f46 += 0x13;
            work->f34 -= 0x15;
            work->f3A -= 0x15;
        }
        func_80098f10();
        break;

    case 13:
        {
            u16 max_page;
            if (D_8012bf98.f11 != 3) {
                max_page = D_801302d0[get_f21944(D_8012bf98.f11, D_8012bf98.f12)].f00;
            } else {
                s8 idx = D_8012bf98.f12;
                u8 half = idx / 2;
                u8 rem = idx % 2;
                if (rem == 0) {
                    max_page = D_80130334[D_800c76b0.f21963[half] >> 4].f00;
                } else {
                    max_page = D_80130334[D_800c76b0.f21963[half] & 0xF].f00;
                }
            }
            if (work->f29 != 0) {
                if (work->f28 < 10) {
                    work->f29 = 0;
                }
                work->f28 -= 4;
            } else {
                if (work->f28 >= 51) {
                    work->f29 = 1;
                }
                work->f28 += 4;
            }
            if (pad->f18268 & 0x2000) {
                work->f02 = 12;
                func_80077adc(0x04050000, 0);
                goto do_case12;
            }
            if ((D_800c76b0.f19A3C < 0) && (pad->f1825C & 0xA000)) {
                if (pad->f1825C & 0x2000) {
                    if (work->f13 < max_page) {
                        work->f13++;
                        work->f02 = 15;
                        goto play_page_se;
                    }
                    work->f02 = 14;
                    func_80077adc(0x04040000, 0);
                }
                if ((pad->f1825C & 0x8000) && work->f13 != 0) {
                    work->f13--;
                    work->f02 = 17;
                play_page_se:
                    func_80077adc(0x04080000, 0);
                }
            }
            func_80095280();
        }
        break;

    case 14:
        if (pad->f18268 & 0x3000) {
            D_800e1124 = 0x917;
            func_800824b0(D_800c52dc + 0x44800);
            work->f02 = 12;
            func_80077adc(0x04060000, 0);
            goto do_case12;
        }
        if ((D_800c76b0.f19A3C < 0) && (pad->f1825C & 0x8000)) {
            work->f02 = 13;
            work->f29 = 0;
            work->f28 = 4;
        }
        func_80095280();
        break;

    case 15:
    case 16:
        if (work->f03++ >= 11) {
            if (work->f02 == 15) {
                func_800946f0();
                work->f5C = 0x138;
                work->f02 = 16;
            } else {
                work->f02 = 13;
            }
            work->f03 = 0;
            work->f29 = 0;
            work->f28 = 4;
        } else {
            if (work->f02 == 15) {
                work->f5C -= D_8012f948[work->f03];
            } else {
                work->f5C -= D_8012f948[11 - work->f03];
            }
        }
        func_80095280();
        break;

    case 17:
    case 18:
        if (work->f03++ >= 11) {
            if (work->f02 == 17) {
                func_800946f0();
                work->f5C = -0x106;
                work->f02 = 18;
            } else {
                work->f02 = 13;
            }
            work->f03 = 0;
            work->f29 = 0;
            work->f28 = 4;
        } else {
            if (work->f02 == 17) {
                work->f5C += D_8012f948[work->f03];
            } else {
                work->f5C += D_8012f948[11 - work->f03];
            }
        }
        func_80095280();
        break;
    }

    func_80096f68(1);
}
