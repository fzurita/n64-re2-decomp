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
    u8 pad00[0x15];
    s8 f15;
    s8 f16;
    s8 f17;
    s16 f18;
    s16 f1A;
    u8 pad1C[8];
    s16 f24;
    s16 f26;
    s16 f28;
    s16 f2A;
} Work;

typedef struct {
    s16 x, y, w, h;
} Rect;

extern void func_800274e4(s32, s32);
extern void func_800274f8(s32, s32, s32, s32);
extern void func_800275c0(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_8004cd88(s32);
extern void func_80082498(void *, s32);
extern s16 ovl04_8017b580(s32);
extern u8 D_800e9182;
extern Work *ovl04_D_80180770;

void ovl04_8017e0cc(void) {
    Rect r;

    func_800274f8(0x103, 0, 7, 1);
    func_800275c0(3, 0, 0, 0);
    func_80082498(ovl04_D_80180770, 0x45D);
    D_800e9182 = 2;
    func_800274e4(0, 1);
    func_800274f8(0x200, -0x1800, 7, 1);
    while (func_8002767c(0) == 0) {
        func_8004cd88(1);
    }
    r.x = (0x68 - ovl04_8017b580(0x21)) / 2;
    r.w = 0x140 - ((0x68 - ovl04_8017b580(0x21)) / 2) * 2;
    ovl04_D_80180770->f18 = 0;
    ovl04_D_80180770->f24 = ((0x68 - ovl04_8017b580(0x21)) / 2) - 4;
    ovl04_D_80180770->f26 = 0x32;
    ovl04_D_80180770->f28 = ovl04_8017b580(0x21) + 0xE2;
    ovl04_D_80180770->f2A = 0x6A;
    ovl04_D_80180770->f15 = 0;
    ovl04_D_80180770->f1A = 0;
    ovl04_D_80180770->f16 = 0;
    ovl04_D_80180770->f17 = 0;
    func_8004cd88(2);
}
