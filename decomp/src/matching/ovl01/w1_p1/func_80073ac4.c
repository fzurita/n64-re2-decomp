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
    u8 pad[0x215C8];
    u16 unk215C8;
    u16 unk215CA;
} S_800c76b0;
extern S_800c76b0 D_800c76b0;
extern u16 D_801152d2;
extern u16 D_801152d6;
s32 func_80073ac4(void) {
    D_800c76b0.unk215C8 = D_801152d2;
    D_800c76b0.unk215CA = D_801152d6;
    return 0;
}
