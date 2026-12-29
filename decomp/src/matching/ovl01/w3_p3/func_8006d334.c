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
    u8 pad0[0x19A64];
    s32 unk19A64;
    s32 unk19A68;
    s32 unk19A6C;
    s32 unk19A70;
    u8 pad1[0x215C8 - 0x19A74];
    s16 unk215C8;
    s16 unk215CA;
    s16 unk215CC;
    s16 unk215CE;
    u8 pad2[0x21654 - 0x215D0];
    s32 unk21654;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
extern u8 D_80114f3a;
void func_8006d334(void) {
    D_800c76b0.unk215C8 = -1;
    D_800c76b0.unk215CA = -1;
    D_800c76b0.unk215CC = -1;
    D_800c76b0.unk215CE = -1;
    D_800c76b0.unk21654 = 0;
    D_800c76b0.unk19A64 = 0;
    D_800c76b0.unk19A68 = 0;
    D_800c76b0.unk19A6C = 0;
    D_800c76b0.unk19A70 = 0;
    D_80114f3a = 0;
}
