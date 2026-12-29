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
    u8 pad[0x18204];
    s32 f18204;
} S_800c76b0;

extern s32 func_80043988();
extern s32 ovl03_8015fd08();
extern S_800c76b0 D_800c76b0;
extern s32 ovl03_D_801612f0;

void ovl03_8015fbb8(void) {
    D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, &ovl03_D_801612f0, 0, 0);
    ovl03_8015fd08();
}
