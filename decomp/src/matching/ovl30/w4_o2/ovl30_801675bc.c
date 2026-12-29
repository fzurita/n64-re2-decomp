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
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x21C];
    s32 f224;
    s32 f228;
    u8 pad22c[0x24];
    void *f250;
} StructE1130;
typedef struct {
    u8 pad0[0x224];
    s32 f224;
    s32 f228;
} OtherS;
extern StructE1130 D_800e1130;
void ovl30_801675bc(OtherS *arg0, s32 arg1, s32 arg2) {
    s32 x;
    D_800e1130.f250 = arg0;
    x = arg0->f224;
    D_800e1130.f4 = 0x05000000;
    D_800e1130.f224 = x;
    D_800e1130.f228 = arg0->f228;
    ((u8 *)&D_800e1130)[5] = arg1 + arg2;
}
