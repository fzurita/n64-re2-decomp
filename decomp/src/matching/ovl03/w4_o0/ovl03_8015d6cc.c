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
    u8 pad[0x19A3C];
    u32 unk19A3C;
} S_800c76b0;

extern s32 func_8004cca8();
extern s32 func_8004cd88();
extern s32 ovl03_8015b26c();
extern S_800c76b0 D_800c76b0;
extern u8 D_800e923f;
extern u8 ovl03_D_80160c1c;
void ovl03_8015d6cc(void) {
    D_800c76b0.unk19A3C |= 0x08000000;
    func_8004cca8(1, 4);
    func_8004cd88(1);
    D_800e923f = 1;
    D_800c76b0.unk19A3C &= 0xF7FFFFFF;
    ovl03_8015b26c();
    ovl03_D_80160c1c = 1;
}
