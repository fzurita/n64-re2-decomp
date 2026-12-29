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
    u8 pad[0x19AAA];
    s16 f19AAA;
    u8 pad2[6];
    s16 f19AB2;
} S_800c76b0;

typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad1[6];
    s16 f32;
    u8 pad2[0x30];
    u16 f64;
    u8 pad3[2];
    u16 f68;
} Arg50e1c;

extern S_800c76b0 D_800c76b0;
extern s16 D_8010bf80;
extern s16 D_8010bf84;
extern u16 D_8010bf88;
extern u16 D_8010bf8c;

void func_80050e1c(Arg50e1c *arg0) {
    s16 dx = arg0->f2A - D_800c76b0.f19AAA;
    s16 dy = arg0->f32 - D_800c76b0.f19AB2;
    s32 abs_dx = dx;

    if (abs_dx < 0) {
        abs_dx = -abs_dx;
    }
    if (abs_dx < 900) {
        D_8010bf80 = 0;
        D_8010bf84 = (dy >> 15) | 1;
    } else {
        D_8010bf84 = 0;
        D_8010bf80 = (dx >> 15) | 1;
    }
    D_8010bf88 = arg0->f64;
    D_8010bf8c = arg0->f68;
}
