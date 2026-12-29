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
    u8 pad0[0x18264];
    s32 f18264;
    s32 f18268;
} S_800c76b0;

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad1[0x19E];
    s32 f1A4;
    u8 pad2[0x70];
    s32 f218;
} Arg55fa4;

extern S_800c76b0 D_800c76b0;
extern void (*D_8010dc38[])(void *, s32, s32);
extern void (*D_8010dc68[])(void *, s32, s32);

void func_80055fa4(Arg55fa4 *arg0) {
    D_8010dc38[arg0->f5](arg0, D_800c76b0.f18264, D_800c76b0.f18268);
    D_8010dc68[arg0->f5](arg0, arg0->f1A4, arg0->f218);
}
