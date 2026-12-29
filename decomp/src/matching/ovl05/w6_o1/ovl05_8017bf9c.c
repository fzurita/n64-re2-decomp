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
    u8 pad[0x204];
    s32 f204;
} StructDF6B0;

typedef struct {
    u8 raw[0x14];
} Elem14;

extern s32 func_80043988(s32, Elem14 *, s32, s32);
extern StructDF6B0 D_800df6b0;
extern Elem14 ovl05_D_8017e300[][7];
extern u8 ovl05_D_8017e5bd;

void ovl05_8017bf9c(void) {
    Elem14 *p = &ovl05_D_8017e300[0][0];
    s32 i = 7;
    p += ovl05_D_8017e5bd * 7;

    do {
        D_800df6b0.f204 = func_80043988(D_800df6b0.f204, p, 0, 0);
        p++;
        i--;
    } while (i != 0);
}
