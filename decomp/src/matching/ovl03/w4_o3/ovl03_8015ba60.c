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
    u8 pad[5];
    u8 f5;
    u8 f6;
} S_80160c1c;

extern s32 ovl03_8015e384();
extern s32 ovl03_8015f298();
extern s32 ovl03_8015fbb8();
extern S_80160c1c ovl03_D_80160c1c;
void ovl03_8015ba60(void) {
    ovl03_8015fbb8();
    if (ovl03_D_80160c1c.f5 == 1) {
        ovl03_8015f298(ovl03_D_80160c1c.f6);
        ovl03_8015e384(1, 1, 0x1B, 0);
    } else {
        ovl03_8015e384(ovl03_D_80160c1c.f6, ovl03_D_80160c1c.f6, 0, 0);
    }
}
