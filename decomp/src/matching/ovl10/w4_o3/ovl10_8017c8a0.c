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
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} S_e8e0;

extern s32 ovl10_8017c9ec();
extern s32 ovl10_8017ccec();
extern u8 *D_800c52dc;
extern u16 D_800e1124;
extern S_e8e0 *ovl10_D_8017e8e0;
void ovl10_8017c8a0(void) {
    D_800e1124 = 0x1F15;
    ovl10_D_8017e8e0 = (S_e8e0 *)(D_800c52dc + 0x47A60);
    ovl10_D_8017e8e0->f0 = 0;
    ovl10_D_8017e8e0->f6 = 0;
    ovl10_8017c9ec();
    ovl10_8017ccec();
}
