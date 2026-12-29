typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s16 x, y, w, h;
} RECT;

typedef struct {
    u8 pad0[6];
    u16 f6;
} Entry91c34;

typedef struct {
    u8 pad0;
    u8 f1;
    u8 f2;
    u8 pad3[0x17];
    u8 f1A;
    u8 pad1B[0xD];
    u8 f28;
    u8 f29;
} S_bf98;

typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
} S_c76b0;

extern void func_800479c8(void *, void *, u32, s32);
extern void func_80077adc(u32, s32);
extern s32 func_800837ac(void *, u32);
extern void func_80090e10(void);

extern u32 D_800c52dc;
extern S_c76b0 D_800c76b0;
extern s32 D_800e8d94;
extern S_bf98 D_8012bf98;
extern s32 D_8012f5a0;
extern u16 D_8012f8ec[];
extern u8 D_8012f970[];
extern u8 D_8012f988[];
extern Entry91c34 D_80130cb4[];

void func_80091c34(void) {
    S_bf98 *bf = &D_8012bf98;
    S_c76b0 *g = &D_800c76b0;

    switch (bf->f2) {
        case 0: {
            u32 prev = bf->f1A;
            if (bf->f29 != 0) {
                if (bf->f28 < 10) {
                    bf->f29 = 0;
                }
                bf->f28 -= 4;
            } else {
                if (bf->f28 >= 81) {
                    bf->f29 = 1;
                }
                bf->f28 += 4;
            }
            if (D_800c76b0.f19A3C < 0 && bf->f1A >= 2) {
                if (g->f1825C & 0x1000) {
                    if (D_8012f970[bf->f1A] >= 2 &&
                        func_800837ac(&D_800e8d94, D_8012f970[bf->f1A]) != 0) {
                        bf->f1A = D_8012f970[bf->f1A];
                    }
                }
                if (g->f1825C & 0x4000) {
                    if (D_8012f988[bf->f1A] >= 2 &&
                        func_800837ac(&D_800e8d94, D_8012f988[bf->f1A]) != 0) {
                        bf->f1A = D_8012f988[bf->f1A];
                    }
                }
                if (prev != bf->f1A) {
                    bf->f2 = 1;
                    func_80077adc(0x04040000, 0);
                    break;
                }
            }
            if (D_800c76b0.f18268 & 0x4000) {
                func_80077adc(0x04050000, 0);
                bf->f1 = 0;
            } else if (g->f18268 & 0x6000) {
                func_80077adc(0x04050000, 0);
                bf->f1 = 0;
            }
            break;
        }
        case 1: {
            RECT r;
            func_800479c8(
                (void *)((D_800c52dc + 0x44807) & ~7),
                &D_8012f5a0,
                D_8012f8ec[D_80130cb4[bf->f1A].f6],
                1
            );
            r.x = 448;
            r.y = 256;
            r.w = 64;
            r.h = 256;
            func_80090e10();
            bf->f29 = 0;
            bf->f28 = 4;
            bf->f2 = 0;
            break;
        }
    }
}
