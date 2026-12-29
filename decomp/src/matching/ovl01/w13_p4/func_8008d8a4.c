typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} Item4;

typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
    u8 pad19A40[0x7A48];
    u8 f21488;
    u8 pad21489[0x38F];
    Item4 inv[11];
} GlobalC76B0;

typedef struct {
    u8 pad0;
    s8 f1;
    u8 f2;
    u8 f3;
    s8 f4;
    u8 pad5[7];
    u8 fC;
    u8 fD;
    u8 padE;
    u8 fF;
    u8 pad10[6];
    u8 f16;
    u8 pad17[0x31];
    u16 f48;
} Menu8D;

extern void func_80077adc(s32, s32);
extern void func_80083758(void *, s32);
extern void func_80083780(void *, s32);
extern s32 func_800837ac(void *, s32);
extern void func_8008c25c(s32, s32, s32, u8);
extern void func_8008def4(void);
extern void func_8008e278(void);
extern void func_8008f0a8(void);
extern void func_800962fc(u8);
extern void func_80097364(s32, s32);
extern void func_80097578(u8);

extern GlobalC76B0 D_800c76b0;
extern s32 D_800e8ce0;
extern Menu8D D_8012bf98;
extern u8 D_8013a380;

void func_8008d8a4(void) {
    Menu8D *m = &D_8012bf98;
    GlobalC76B0 *g = &D_800c76b0;
    s32 old_c;

    switch (m->f2) {
        case 0:
            old_c = m->fC;
            m->f16 = 1;
            if (D_800c76b0.f19A3C < 0) {
                if ((g->f1825C & 0x2000) && (m->fC < g->f21488 - 1)) {
                    if (g->inv[m->fC].flag == 1) {
                        m->fC++;
                    }
                    m->fC++;
                }
                if (g->f1825C & 0x8000) {
                    if ((m->fC != 0) && (m->fC != 0xA)) {
                        if (g->inv[m->fC].flag == 2) {
                            if (m->fC == 1) {
                                m->fC++;
                            } else {
                                m->fC--;
                            }
                        }
                        m->fC--;
                    }
                }
                if (g->f1825C & 0x4000) {
                    if (m->fC < g->f21488 - 2) {
                        m->fC += 2;
                    } else if (m->fC == 0xA) {
                        m->fC = 1;
                    }
                }
                if (g->f1825C & 0x1000) {
                    if (m->fC == 0xA) {
                        m->f1 = 2;
                        func_80077adc(0x04050000, 0);
                        goto case0_end;
                    } else if (m->fC >= 2U) {
                        m->fC -= 2;
                    } else {
                        m->fC = 0xA;
                    }
                }
                if (old_c != m->fC) {
                    func_80077adc(0x04040000, 0);
                }
            }
            if ((g->f18268 & 0x1000) && g->inv[m->fC].id != 0) {
                u8 id;
                D_8013a380 = 0;
                id = g->inv[m->fC].id;
                if (id < 0x14U) {
                    if (id == 4) {
                        s32 has = func_800837ac(&D_800e8ce0, 0x7E) != 0;
                        func_80097364((has << 1) | 1, 1);
                        D_8013a380 = 1;
                    } else {
                        func_80097364(1, 0);
                    }
                } else {
                    func_80097364(0, 0);
                }
                func_80077adc(0x04060000, 0);
                m->f2 = 3;
                m->f3 = 0;
                m->f48 += 0x41;
            } else if (g->f18268 & 0x2000) {
                func_80077adc(0x04050000, 0);
                m->f1 = 2;
            } else if (D_800c76b0.f18268 & 0x4000) {
                if (D_8012bf98.f16 == 1) {
                    func_80077adc(0x04050000, 0);
                    D_8012bf98.f1 = 0;
                }
            }
case0_end:
            func_8008c25c(0x10, 0xAF, 2, g->inv[m->fC].id);
            break;
        case 1:
            m->f16 = 1;
            if (D_800c76b0.f19A3C < 0) {
                if (D_8013a380 != 0) {
                    if (g->f1825C & 0x4000) {
                        if (m->fF == 0) {
                            m->fF = 3;
                        } else {
                            m->fF--;
                        }
                    }
                    if (g->f1825C & 0x1000) {
                        if (m->fF == 3) {
                            m->fF = 0;
                        } else {
                            m->fF++;
                        }
                    }
                } else {
                    if (g->f1825C & 0x4000) {
                        if (m->fF == 1) {
                            m->fF = 3;
                        } else {
                            m->fF--;
                        }
                    }
                    if (g->f1825C & 0x1000) {
                        if (m->fF == 3) {
                            m->fF = 1;
                        } else {
                            m->fF++;
                        }
                    }
                }
                if (g->f1825C & 0x5000) {
                    func_80077adc(0x04040000, 0);
                }
            }
            if (g->f18268 & 0x1000) {
                m->f2 = 2;
                m->f4 = 0;
                m->f3 = m->fF;
                m->fD = m->fC;
                func_80077adc(0x04060000, 0);
            } else if (g->f18268 & 0x2000) {
                m->f2 = 4;
                m->f3 = 0;
                func_80077adc(0x04050000, 0);
            }
            func_80097578(D_8013a380);
            break;
        case 2:
            func_80097578(D_8013a380);
            switch (m->f3) {
                case 0: {
                    s32 v;
                    if (func_800837ac(&D_800e8ce0, 0x7E) != 0) {
                        func_80083780(&D_800e8ce0, 0x7E);
                        v = 0;
                    } else {
                        func_80083758(&D_800e8ce0, 0x7E);
                        v = 2;
                    }
                    func_80097364(v | 1, 1);
                    m->fF = 0;
                    m->f2 = 1;
                    m->f3 = 0;
                    break;
                }
                case 1:
                    func_8008e278();
                    break;
                case 2:
                    func_8008f0a8();
                    break;
                case 3:
                    func_8008def4();
                    break;
            }
            break;
        case 3:
            if (m->f3++ >= 4U) {
                m->f2 = 1;
                m->f3 = 0;
            }
            m->f48 -= 0xD;
            func_80097578(D_8013a380);
            break;
        case 4:
            if (m->f3++ >= 4U) {
                m->f2 = 0;
                m->f3 = 0;
            }
            m->f48 += 0xD;
            func_80097578(D_8013a380);
            break;
    }
    func_800962fc(g->inv[m->fC].flag);
}
