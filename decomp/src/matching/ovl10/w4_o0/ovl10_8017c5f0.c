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

extern s32 func_80026980();
extern s32 func_8004cdd4();
extern s32 func_80075c9c();
extern S_800c76b0 D_800c76b0;
extern s16 ovl10_D_8017e702;
extern s32 ovl10_D_8017e900;
void ovl10_8017c5f0(void) {
    ovl10_D_8017e702 = 0;
    D_800c76b0.unk19A3C &= ~0x100;
    D_800c76b0.unk19A3C &= ~0x00100000;
    D_800c76b0.unk19A3C &= ~0x40000000;
    func_80026980(ovl10_D_8017e900);
    func_80075c9c();
    func_8004cdd4();
}
