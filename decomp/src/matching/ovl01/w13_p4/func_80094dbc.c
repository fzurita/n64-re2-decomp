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
} EvtPtr94;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 f6;
    u8 f7;
} EvtSub94;

typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} Item4;

typedef struct {
    u8 pad0[0x18530];
    EvtPtr94 *f18530;
    u8 pad18534[0x1528];
    s32 f19A5C;
    u8 pad19A60[0x7E8];
    struct {
        s32 f0;
        u8 pad4[0x364];
    } f1A248[32];
    u8 pad20F48[0xD];
    u8 f20F55;
    u8 pad20F56[0x678];
    u16 f215CE;
    u8 pad215D0[0x28];
    s16 f215F8;
    u8 pad215FA[0x21E];
    Item4 inv[11];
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
    u8 f4;
    u8 pad5[0x12];
    u8 f17;
} Menu94;

typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    u8 f3;
} Pos4;

typedef struct {
    u8 pad[0x368];
} Obj368;

extern void func_80038e98(s32, u32, void *, u32);
extern void func_8004ac04(s32, s32, s32, s32);
extern void func_80077adc(s32, s32);
extern void func_80083758(void *, u16);
extern void func_8008c314(s32, s32, s32, s32);
extern s32 func_8008c4b8(s32);
extern void func_8008c8a8(u8, u16, s32);

extern GlobalC76B0 D_800c76b0;
extern Obj368 D_800e190c[];
extern s32 D_800e8d48;
extern s32 D_800e8d68;
extern GlobalFE288 D_800fe288;
extern Menu94 D_8012bf98;
extern Pos4 D_8012fe1c[];
extern s16 D_8012fe54;
extern s16 D_8012fe56;
extern s16 D_8012fe58;
extern s16 D_8012fe5a;
extern s32 D_8012fe5c;
extern s16 D_8012fe5e;
extern u8 D_8012fe64;
extern s32 D_8013a390;

void func_80094dbc(void) {
    Menu94 *m = &D_8012bf98;
    switch (m->f2) {
        case 0:
            if (!(D_800fe288.fD00C & 0x80)) {
                func_80077adc(0x04050000, 0);
                m->f1 = 0;
            }
            break;
        case 1:
            if (!(D_800fe288.fD00C & 0x80)) {
                if (!(D_800fe288.fD00C & 1)) {
                    s32 idx;
                    if (m->f3 != 0) {
                        idx = m->f17;
                    } else {
                        idx = func_8008c4b8(0);
                    }
                    if (D_800c76b0.f19A5C >= 0) {
                        if (D_800c76b0.f20F55 == 0x52) {
                            func_80077adc(0x04060000, 0);
                            idx = 0xA;
                        }
                    } else {
                        if (D_800c76b0.f20F55 == 0x4E) {
                            func_80077adc(0x04060000, 0);
                            idx = 0xA;
                        }
                    }
                    {
                        u8 f3;
                        D_8012fe54 = D_8012fe1c[idx].f0;
                        D_8012fe56 = D_8012fe1c[idx].f1;
                        D_8012fe5c = D_8012fe1c[idx].f2;
                        f3 = D_8012fe1c[idx].f3;
                        m->f2 = 2;
                        m->f4 = f3;
                    }
                } else {
                    m->f2 = 4;
                }
            }
            break;
        case 2:
            if (m->f4 != 0) {
                D_8012fe54 += m->f4 + 8;
                D_8012fe56 += D_8012fe5e;
                D_8012fe58 -= 6;
                if (D_8012fe58 < 0x2E) {
                    D_8012fe58 = 0x2D;
                }
                D_8012fe5a -= 4;
                if (D_8012fe5a < 0x1F) {
                    D_8012fe5a = 0x1E;
                }
                m->f4--;
            }
            D_8012fe64++;
            if (D_8012fe64 == 0x12) {
                m->f2++;
            }
            break;
        case 3: {
            EvtPtr94 *p = D_800c76b0.f18530;
            EvtSub94 *s;
            u8 idx;
            u32 flg;
            p->f0 = 0;
            if (p->f1 & 0x80) {
                s = (EvtSub94 *)&p->f14;
            } else {
                s = (EvtSub94 *)&p->fC;
            }
            if (m->f3 != 0) {
                D_800c76b0.inv[m->f17].qty += ((u8 *)&s->f2)[1];
            } else {
                if (D_800c76b0.f19A5C >= 0) {
                    if (D_800c76b0.f20F55 == 0x52) {
                        func_8008c314(0xA, 0x52, 1, 0);
                    } else {
                        func_8008c8a8(D_800c76b0.f20F55, s->f2, D_8013a390);
                    }
                } else {
                    if (D_800c76b0.f20F55 == 0x4E) {
                        func_8008c314(0xA, 0x4E, 1, 0);
                    } else {
                        func_8008c8a8(D_800c76b0.f20F55, s->f2, D_8013a390);
                    }
                }
            }
            D_800c76b0.f215CE = s->f0;
            if (D_800c76b0.f215F8 >= 4) {
                func_80083758(&D_800e8d68, s->f4);
            } else {
                func_80083758(&D_800e8d48, s->f4);
            }
            idx = s->f6;
            if (idx < 0x20U) {
                D_800c76b0.f1A248[idx].f0 = 0;
            }
            flg = s->f7;
            if (flg & 0x80) {
                flg = (flg & 0x60) >> 5;
                if (flg == 0) {
                    flg = 1;
                }
                flg = (flg * 8) + 7;
                func_80038e98(5, flg & 0xFF, &D_800e190c[idx], idx);
            }
            func_8004ac04(0xAF0010, 0xE400, 6, 0);
            m->f2 = 0;
            break;
        }
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
            m->f2++;
            break;
        case 18:
            func_80077adc(0x04050000, 0);
            m->f1 = 0;
            break;
        case 19:
            if (D_8012bf98.f3++ >= 0x33U) {
                m->f2++;
            }
            break;
        case 20:
            m->f2 = 2;
            m->f3 = 0;
            D_8012fe54 = D_8012fe1c[10].f0;
            D_8012fe56 = D_8012fe1c[10].f1;
            D_8012fe5c = D_8012fe1c[10].f2;
            m->f4 = D_8012fe1c[10].f3;
            func_80077adc(0x04060000, 0);
            break;
    }
}
