typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} ItemSlot;

typedef struct {
    u8 pad00[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
    u8 pad19A40[0x7A48];
    u8 f21488;
    u8 pad21489[0x38F];
    ItemSlot f21818[11];
    ItemSlot f21844[64];
} GlobalC76B0;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[8];
    u8 f0C;
    u8 pad0D[9];
    u8 f16;
    u8 pad17[0xD];
    u8 f24;
    s8 f25;
    u8 pad26[0x2A];
    s16 f50;
    s16 f52;
} BoxWork;

typedef struct {
    u8 pad00[0xD00C];
    u8 fD00C;
} MsgWork;

extern u8 *D_800c52dc;
extern GlobalC76B0 D_800c76b0;
extern MsgWork D_800fe288;
extern BoxWork D_8012bf98;
extern s8 D_8012bfbd;

void func_80077adc(s32, s32);
void func_8008c25c(s32, s32, s32, s32);
void func_8008ca0c(s32, s32, u8 *);
void func_8009325c(void);

#define LOAD_BOX(slot, idx_expr)                                                                  \
    {                                                                                             \
        u32 _id = g->f21844[(idx_expr) & 0x3F].id;                                                \
        u8 *_base = D_800c52dc;                                                                   \
        u32 _c1 = 0x3C004;                                                                        \
        u32 _c2 = 0x3BB64;                                                                        \
        u8 *_a = _base + _c2;                                                                     \
        if (_a < _base + _c1) {                                                                   \
            _a = _base + _c1;                                                                     \
        }                                                                                         \
        func_8008ca0c((slot), _id, _a + ((_id * 0x4B0) + 0xA64));                                 \
    }

void func_80092a18(void) {
    BoxWork *work = &D_8012bf98;
    GlobalC76B0 *g = &D_800c76b0;
    s32 prev;
    s32 i;
    u8 id;

    switch (work->f02) {
    case 0:
        prev = work->f0C;
        if (D_800c76b0.f19A3C < 0) {
            if ((g->f1825C & 0x2000) && (prev < g->f21488 - 1)) {
                if (g->f21818[prev].flag == 1) {
                    work->f0C = prev + 1;
                }
                work->f0C++;
            }
            if (g->f1825C & 0x8000) {
                if (work->f0C != 0 && work->f0C != 0xA) {
                    if (g->f21818[work->f0C].flag == 2) {
                        if (work->f0C == 1) {
                            work->f0C++;
                        } else {
                            work->f0C--;
                        }
                    }
                    work->f0C--;
                }
            }
            if (g->f1825C & 0x4000) {
                if (work->f0C < g->f21488 - 2) {
                    work->f0C += 2;
                } else if (work->f0C == 0xA) {
                    work->f0C = 1;
                }
            }
            if (g->f1825C & 0x1000) {
                u8 c = work->f0C;
                if (c >= 2 && c != 0xA) {
                    work->f0C -= 2;
                } else {
                    prev = 0xA;
                    work->f01--;
                }
            }
            if (prev != work->f0C) {
                func_80077adc(0x04040000, 0);
            }
        }
        if (g->f18268 & 0x1000) {
            func_80077adc(0x04060000, 0);
            work->f02 = 1;
        } else if (g->f18268 & 0x2000) {
            func_80077adc(0x04050000, 0);
            work->f01 = 0;
        } else if (D_800c76b0.f18268 & 0x4000) {
            if (D_8012bf98.f16 == 1) {
                func_80077adc(0x04050000, 0);
                D_8012bf98.f01 = 1;
            }
        }
        break;

    case 1:
        if (D_800c76b0.f19A3C < 0) {
            if (g->f1825C & 0x1000) {
                func_80077adc(0x02140000, 0);
                work->f02 = 2;
                LOAD_BOX(7, work->f24 - 1);
                break;
            }
            if (g->f1825C & 0x4000) {
                func_80077adc(0x02140000, 0);
                work->f02 = 3;
                LOAD_BOX(7, work->f24 + 5);
                break;
            }
            if (g->f1825C & 4) {
                func_80077adc(0x04060000, 0);
                work->f24 = (work->f24 - 5) & 0x3F;
                goto reload_up;
            }
            if (g->f1825C & 8) {
                func_80077adc(0x04060000, 0);
                work->f24 = (work->f24 + 5) & 0x3F;
                goto reload_up;
            }
        }
        if (g->f18268 & 0x2000) {
            func_80077adc(0x04050000, 0);
            work->f02 = 0;
        } else if (g->f18268 & 0x1000) {
            func_80077adc(0x04060000, 0);
            work->f02 = 4;
        }
        break;

    case 2:
        work->f16 = 0;
        if (work->f03++ >= 6) {
            if (!(g->f1825C & 0x1000)) {
                work->f02 = 1;
            } else {
                func_80077adc(0x02140000, 0);
            }
            work->f25 = 0;
            work->f03 = 0;
            work->f24 = (work->f24 - 1) & 0x3F;
        reload_up:
            LOAD_BOX(7, work->f24 - 1);
            for (i = 0; i < 5; i++) {
                LOAD_BOX(i * 3 + 10, work->f24 + i);
            }
        } else {
            work->f25 += 3;
        }
        if (g->f21844[(work->f24 - 1) & 0x3F].id != 0) {
            s32 y = D_8012bfbd + 9;
            func_8008c25c(work->f50 + 7, work->f52 + y, 6, g->f21844[(work->f24 - 1) & 0x3F].id);
        } else {
            s32 y = D_8012bfbd + 9;
            func_8008c25c(work->f50 + 7, work->f52 + y, 6, 0x64);
        }
        break;

    case 3:
        work->f16 = 0;
        if (work->f03++ >= 6) {
            if (!(g->f1825C & 0x4000)) {
                work->f02 = 1;
            } else {
                func_80077adc(0x02140000, 0);
            }
            work->f25 = 0;
            work->f03 = 0;
            work->f24 = (work->f24 + 1) & 0x3F;
            LOAD_BOX(7, work->f24 + 5);
            for (i = 0; i < 5; i++) {
                LOAD_BOX(i * 3 + 10, work->f24 + i);
            }
        } else {
            work->f25 -= 3;
        }
        if (g->f21844[(work->f24 + 5) & 0x3F].id != 0) {
            s32 y = D_8012bfbd + 0x81;
            func_8008c25c(work->f50 + 7, work->f52 + y, 6, g->f21844[(work->f24 + 5) & 0x3F].id);
        } else {
            s32 y = D_8012bfbd + 0x81;
            func_8008c25c(work->f50 + 7, work->f52 + y, 6, 0x64);
        }
        break;

    case 4:
        work->f16 = 0;
        work->f02 = 0;
        func_8009325c();
        break;

    case 5:
        work->f16 = 0;
        if (!(D_800fe288.fD00C & 0x80)) {
            work->f02 = 1;
        }
        return;
    }

    func_8008c25c(0x10, 0xAF, 6, g->f21818[work->f0C].id);
}
