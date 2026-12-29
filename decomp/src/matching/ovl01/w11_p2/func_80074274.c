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
    u8 pad0[0x68];
    s16 f68;
    u8 pad6A[0x368 - 0x6A];
} Ent368;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x1A248 - 0x19A64];
    Ent368 f1A248[32];
    u8 pad20F48[0x20F5F - 0x20F48];
    u8 f20F5F;
    u8 pad20F60[0x20F6E - 0x20F60];
    u8 f20F6E;
    u8 pad20F6F[0x21278 - 0x20F6F];
    u32 f21278;
} GlobalC76B0;

extern void func_80077adc(s32, s32);
extern GlobalC76B0 D_800c76b0;
extern u8 D_8012bfa8;
extern u8 D_80131780;
extern u32 D_801317c4;
extern s16 D_8013a124;
extern s16 D_8013a126;
extern Ent368 *D_8013a128;

void func_80074274(void) {
    GlobalC76B0 *g = &D_800c76b0;

    switch (g->f20F6E) {
    case 0:
        D_8013a124 = 1;
        D_8013a126 = 3;
        D_801317c4 = g->f19A60;
        g->f19A60 |= 0x7F000000;
        func_80077adc(0x02150000, 0);
        g->f20F6E = 1;
        D_8013a128 = &g->f1A248[g->f20F5F];
    case 1:
        D_8013a128->f68 -= D_8013a124;
        D_8013a124 += D_8013a126;
        if (D_8013a128->f68 < -399) {
            g->f20F6E = 2;
            D_8013a126 *= -1;
        }
        break;
    case 2:
        D_8013a128->f68 -= D_8013a124;
        D_8013a124 += D_8013a126;
        if (D_8013a124 <= 0) {
            D_8012bfa8 = 1;
            D_80131780 = 1;
            D_8013a124 = 0;
            g->f20F6E = 3;
            g->f19A5C |= 0x8000;
        } else {
            break;
        }
    case 3:
        D_8013a124++;
        if (D_8013a124 >= 7) {
            D_8013a128->f68 = 0;
            g->f20F6E = 0;
            g->f21278 = 0;
        }
        break;
    }
}
