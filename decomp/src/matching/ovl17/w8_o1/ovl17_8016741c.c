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
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19AAC - 0x19A60];
    s32 f19AAC;
    u8 pad2[0x19D3C - 0x19AB0];
    s8 *f19D3C;
} S_c76b0;

extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern f32 func_80077d18();
extern s32 ovl17_80167330();
extern S_c76b0 D_800c76b0;

s32 ovl17_8016741c(void *arg0, s32 arg1, s32 arg2) {
    s32 var_v0;
    s32 var_v0_2;

    var_v0 = *(s32 *)((s8 *)arg0 + 0x2C) - D_800c76b0.f19AAC;
    if (var_v0 < 0) {
        var_v0 = -var_v0;
    }
    if ((var_v0 < arg2) && (ovl17_80167330(arg0, 0, arg1) != 0)) {
        func_80077d18(1, arg0);
        func_80052bd0(2, 0);
        func_80052c6c(8, 0xC8, 0);
        return 1;
    }
    if (D_800c76b0.f19A5C & 0x10000000) {
        var_v0_2 = *(s32 *)((s8 *)arg0 + 0x2C) - *(s32 *)(D_800c76b0.f19D3C + 0x2C);
        if (var_v0_2 < 0) {
            var_v0_2 = -var_v0_2;
        }
        if ((var_v0_2 < arg2) && (ovl17_80167330(arg0, 1, arg1) != 0)) {
            func_80077d18(1, arg0);
            return 1;
        }
        return 0;
    }
    return 0;
}
