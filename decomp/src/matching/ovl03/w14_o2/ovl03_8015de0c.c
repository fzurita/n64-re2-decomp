#include "common.h"

typedef struct {
    u8 pad00[0x8];
    s16 f08;
    u8 pad0A[0x2];
    s16 f0C;
    u8 pad0E[0x2];
} Rect16;

typedef struct {
    u8 pad0[0x204];
    s32 f204;
    u8 pad1[0x258 - 0x208];
    u32 f258;
    u8 pad2[0x2];
    u16 f25E;
    u8 pad3[0x8];
    u32 f268;
    u8 pad4[0x1A3C - 0x26C];
    u32 f1A3C;
} S_df6b0;

extern void func_800274e4(s32, s32);
extern void func_800274f8(s32, s32, s32, s32);
extern void func_800275c0(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern s32 func_80046f98(s32, Rect16 *);
extern void func_8004cd88(s32);
extern void func_8004cdd4(void);
extern void func_8004ce90(s32);
extern void func_8004cec4(s32);
extern void func_80077adc(u32, s32);

extern S_df6b0 D_800df6b0;
extern Rect16 ovl03_D_80160b78[2];
extern u8 ovl03_D_80160c1c;

void ovl03_8015de0c(void) {
    s32 state, sel, mode, t, pos, i;

    func_8004ce90(0);
    func_800274f8(0x200, 0x555, 7, 0);
    func_800275c0(0, 0, 0, 0);
    while (!func_8002767c(0)) {
        func_8004cd88(1);
    }

    restart:
    func_800274f8(0x200, -0x554, 7, 0);
    func_800275c0(0, 0, 0, 0);
    sel = 0;
    pos = 0;
    state = 0;
    mode = 0;

    for (;;) {
            switch (state) {
            case 0:
                if (func_8002767c(0)) {
                    state = 1;
                }
                break;
            case 1:
                t = 8;
                if (sel == 0 && (D_800df6b0.f25E & 0x2000)) {
                    func_80077adc(0x04040000, 0);
                    state = 2;
                }
                if (sel == 1 && (D_800df6b0.f25E & 0x8000)) {
                    func_80077adc(0x04040000, 0);
                    state = 3;
                }
                if ((D_800df6b0.f268 & 0x1000) || (D_800df6b0.f258 & 0x800)) {
                    if (sel == 0) {
                        func_80077adc(0x04060000, 0);
                        mode = 1;
                    } else {
                        func_80077adc(0x04060000, 0);
                        mode = 2;
                    }
                    state = 4;
                }
                if (D_800df6b0.f268 & 0x2000) {
                    func_80077adc(0x04050000, 0);
                    ovl03_D_80160c1c = 1;
                    state = 4;
                }
                break;
            case 2:
                sel = 1;
                pos = 0x94 - ((0x94 * t) * t * t * t) / 0x1000;
                if (--t < 0) {
                    state = 0;
                }
                break;
            case 3:
                sel = 0;
                pos = ((0x94 * t) * t * t * t) / 0x1000;
                if (--t < 0) {
                    state = 0;
                }
                break;
            case 4:
                func_800274f8(0x200, 0x555, 7, 0);
                func_800275c0(0, 0, 0, 0);
                state = 5;
            case 5:
                if (func_8002767c(0)) {
                    func_800274e4(2, 1);
                    switch (mode) {
                    case 1:
                        state = 6;
                        break;
                    case 2:
                        D_800df6b0.f1A3C |= 8;
                    case 0:
                        func_8004cec4(0);
                        func_8004cdd4();
                        break;
                    }
                }
                break;
            case 6:
                while (D_800df6b0.f1A3C & 0x200) {
                    func_8004cd88(1);
                }
                func_800274e4(0, 0);
                func_800275c0(0, 0x7FFF, 0xFFFF, 0);
                goto restart;
            }

            ovl03_D_80160b78[0].f0C = pos + 0x14;
            ovl03_D_80160b78[1].f08 = pos + 0x98;
            ovl03_D_80160b78[1].f0C = 0xA8 - pos;
            for (i = 0; i < 2; i++) {
                D_800df6b0.f204 = func_80046f98(D_800df6b0.f204, &ovl03_D_80160b78[i]);
            }
            func_8004cd88(1);
    }
}
