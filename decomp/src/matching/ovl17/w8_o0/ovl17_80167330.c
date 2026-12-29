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
    u8 pad[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0;

extern s32 func_80033144();
extern s32 func_80059e00();
extern s32 func_80080e00();
extern s32 ovl17_80167830();
extern s32 ovl17_80167884();
extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;
s32 ovl17_80167330(void *arg0, s32 arg1, s32 arg2) {
    s32 *var_s0;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;

    if (arg1 != 0) {
        var_s0 = D_800c76b0.unk19D3C;
        var_v0_2 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_s0 = &D_800e1130;
        var_v0_2 = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    var_v0 = 0;
    if (var_v0_2 < arg2) {
        var_v0 = 0;
        if (!((*(u8 *)((s8 *)(var_s0) + (0x26F))) & 0x80)) {
            if (arg1 != 0) {
                var_v1 = func_80080e00(arg0, 0x14, 0);
            } else {
                var_v1 = func_80059e00(0x14, 0);
            }
            if (var_v1 != 2) {
                ovl17_80167830(arg1, func_80033144(arg0, var_s0) & 0xFF);
                return 1;
            }
            ovl17_80167884(arg1);
            return 1;
        }
    }
    return var_v0;
}
