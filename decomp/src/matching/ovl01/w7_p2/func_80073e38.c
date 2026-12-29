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
    u8 pad0[0x18530];
    s32 f18530;
    u8 pad1[0x19A3C - 0x18534];
    s32 f19a3c;
    u8 pad2[0x19A5C - 0x19A40];
    s32 f19a5c;
    s32 f19a60;
    u8 pad3[0x19A85 - 0x19A64];
    s8 f19a85;
    s8 f19a86;
    u8 pad4[0x20F55 - 0x19A87];
    u8 f20f55;
} S73e38C76b0;

typedef struct {
    u8 pad[0xD00F];
    u8 fd00f;
} S73e38Fe288;

typedef struct {
    u8 f00;
    u8 pad[0x43];
    s32 f44;
} S73e38131780;

typedef struct {
    u8 f00;
    u8 f01;
    s16 f02;
    u8 pad[3];
    u8 f07;
} S73e38Arg;

extern S73e38C76b0 D_800c76b0;
extern S73e38Fe288 D_800fe288;
extern s32 D_801152cc;
extern u8 D_8012bfa8;
extern S73e38131780 D_80131780;

s32 func_80073e38(S73e38Arg *arg0) {
    u8 val = arg0->f01;
    s32 t;

    D_800fe288.fd00f = val;
    t = D_801152cc;
    D_800c76b0.f20f55 = val;
    D_800c76b0.f18530 = t;
    if ((D_800c76b0.f19a3c & 0x40) && val == 0x1E) {
        arg0->f02 = 2;
    }
    if (arg0->f07 & 1) {
        D_800c76b0.f19a85 = 6;
        D_800c76b0.f19a86 = 0;
        return 1;
    } else {
        D_8012bfa8 = 2;
        D_80131780.f00 = 1;
        D_80131780.f44 = D_800c76b0.f19a60;
        D_800c76b0.f19a5c |= 0x8000;
        return 0;
    }
}
