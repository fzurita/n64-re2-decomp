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
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad[0x11];
    s16 f14;
    s16 f16;
    s32 f18;
} S_80160c1c;

extern void func_800274e4();
extern void ovl03_8015fd54();
extern S_80160c1c ovl03_D_80160c1c;
void ovl03_8015b5d0(void) {
    switch (ovl03_D_80160c1c.f2) {
    case 0:
        func_800274e4(0, 0);
        ovl03_D_80160c1c.f14 = 0x36;
        ovl03_D_80160c1c.f18 = 0x16;
        ovl03_D_80160c1c.f16 = 0;
        ovl03_D_80160c1c.f2 = 1;
    case 1:
        ovl03_D_80160c1c.f1 = 1;
        ovl03_D_80160c1c.f2 = 0;
        break;
    case 2:
        ovl03_D_80160c1c.f1 = 1;
        ovl03_D_80160c1c.f2 = 0;
        break;
    }
    ovl03_8015fd54();
}
