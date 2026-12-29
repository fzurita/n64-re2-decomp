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
    u8 pad0[0xA];
    s16 fA;
    u8 padC[0x5A - 0xC];
    s16 f5A;
    u8 pad5C[0x6E - 0x5C];
    s16 f6E;
    u8 pad70[0x82 - 0x70];
    s16 f82;
    u8 pad84[0x8C - 0x84];
} S_8017e300;

extern S_8017e300 ovl05_D_8017e300[4];
extern u8 ovl05_D_8017e5c4[];
extern u8 ovl05_D_8017e5cc;
void ovl05_8017b410(void) {
    ovl05_D_8017e300[3].f6E = 0;
    ovl05_D_8017e300[2].f6E = 0;
    ovl05_D_8017e300[1].f6E = 0;
    ovl05_D_8017e300[0].f6E = 0;
    ovl05_D_8017e300[3].f82 = 0;
    ovl05_D_8017e300[2].f82 = 0;
    ovl05_D_8017e300[1].f82 = 0;
    ovl05_D_8017e300[0].f82 = 0;
    if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 4) {
        ovl05_D_8017e300[3].fA = 0;
        ovl05_D_8017e300[2].fA = 0;
        ovl05_D_8017e300[1].fA = 0;
        ovl05_D_8017e300[0].fA = 0;
        ovl05_D_8017e300[3].f5A = 0x20;
        ovl05_D_8017e300[2].f5A = 0x20;
        ovl05_D_8017e300[1].f5A = 0x20;
        ovl05_D_8017e300[0].f5A = 0x20;
    } else {
        ovl05_D_8017e300[3].fA = 0x20;
        ovl05_D_8017e300[2].fA = 0x20;
        ovl05_D_8017e300[1].fA = 0x20;
        ovl05_D_8017e300[0].fA = 0x20;
        ovl05_D_8017e300[3].f5A = 0;
        ovl05_D_8017e300[2].f5A = 0;
        ovl05_D_8017e300[1].f5A = 0;
        ovl05_D_8017e300[0].f5A = 0;
    }
}
