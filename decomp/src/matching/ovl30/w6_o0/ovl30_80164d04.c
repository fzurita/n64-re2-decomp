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
    u8 pad0[0x19AAA];
    s16 unk19AAA;
    u8 pad1[6];
    s16 unk19AB2;
} S_800c76b0;

extern s32 func_8006568c();
extern S_800c76b0 D_800c76b0;
extern s8 ovl30_D_80167e58[];
extern s8 ovl30_D_80167ed1[];
s8 ovl30_80164d04(void *arg0, s32 arg1) {
    s8 *var_a0;
    s32 temp_s0;
    s32 temp_v1;

    temp_s0 = func_8006568c(D_800c76b0.unk19AAA, D_800c76b0.unk19AB2) & 0xFF;
    temp_v1 = func_8006568c((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32)))) & 0xFF;
    if (arg1 == 0) {
        var_a0 = ovl30_D_80167e58;
    } else {
        var_a0 = ovl30_D_80167ed1;
    }
    return (var_a0 + (temp_v1 * 0xB))[temp_s0];
}
