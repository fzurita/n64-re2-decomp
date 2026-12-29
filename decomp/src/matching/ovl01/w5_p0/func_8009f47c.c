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
    u8 pad_0[0x2];
    u16 f_0x2;
    u8 pad_end[0x10E];
} Elem9f47c;

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} S_800c76b0;

extern void func_800274e4(s32, s32);
extern void func_800274f8(s32, s32, s32, s32);
extern void func_80083780(void *, s32);
extern s32 func_800837ac(void *, s32);
extern S_800c76b0 D_800c76b0;
extern s32 D_800e8ce0;
extern s32 D_801344b0;
extern Elem9f47c D_80134510[];

void func_8009f47c(void) {
    if (D_80134510[D_801344b0].f_0x2 & 1) {
        func_800274e4(0, 0);
    }
    if (D_80134510[D_801344b0].f_0x2 & 0x40) {
        func_800274e4(2, 0);
    }
    if (D_80134510[D_801344b0].f_0x2 & 0x80) {
        func_800274e4(2, 0xFFFF);
    }
    D_800c76b0.f19A3C &= ~0x8000;
    D_800c76b0.f19A3C &= ~0x200;
    if (func_800837ac(&D_800e8ce0, 0xC3) != 0) {
        func_80083780(&D_800e8ce0, 0xC3);
        func_800274f8(0x200, -0x1800, 7, 1);
    }
}
