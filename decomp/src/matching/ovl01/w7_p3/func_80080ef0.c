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
    u8 pad_0[0x5];
    u8 f_0x5;
    u8 pad_1[0x2];
    u8 f_0x8;
    u8 pad_2[0x19B];
    s32 f_0x1A4;
    u8 pad_3[0x2];
    u16 f_0x1AA;
    u8 pad_4[0x6C];
    s32 f_0x218;
    u8 pad_5[0x4C];
    u16 f_0x268;
    u8 pad_6[0xA];
    s16 f_0x274;
    s16 f_0x276;
} S_arg0;

extern void func_80033680(S_arg0 *, s32, s32);
extern void func_800653d0(S_arg0 *, s32 *, s32, s32);
extern void (*D_8011b6c0[])(S_arg0 *, s32, s32);

void func_80080ef0(S_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 sp10[3];
    s32 var_s1 = arg1;
    s32 var_s2 = arg2;

    if (arg0->f_0x8 < 0x10U) {
        if (!(arg0->f_0x1AA & 0x4000)) {
            arg0->f_0x1AA |= 0x5000;
        }
        if (!(arg0->f_0x1AA & 0x1000)) {
            s32 z;
            sp10[0] = arg0->f_0x274;
            z = arg0->f_0x276;
            sp10[1] = 0;
            sp10[2] = z;
            func_800653d0(arg0, sp10, 0, 0);
        }
    }
    if ((u32)(arg0->f_0x8 - 0x10) < 0x10U) {
        var_s1 = arg0->f_0x1A4;
        var_s2 = arg0->f_0x218;
    }
    if (arg0->f_0x268 & 0x10) {
        if (arg0->f_0x268 & 0x20) {
            goto skip_call;
        }
    }
    D_8011b6c0[arg0->f_0x5](arg0, var_s1, var_s2);
skip_call:
    arg0->f_0x268 ^= 0x20;
    if (arg0->f_0x268 & 1) {
        func_80033680(arg0, 0, 0);
    }
    if (arg0->f_0x268 & 2) {
        func_80033680(arg0, 0, 1);
    }
}
