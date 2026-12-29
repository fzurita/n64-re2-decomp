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
    u8 pad0[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0;

extern s32 func_80032e74();
extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;
void ovl17_80166b04(void *arg0, s16 arg1) {
    s32 *var_a2;

    if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0) {
        var_a2 = D_800c76b0.unk19D3C;
    } else {
        var_a2 = &D_800e1130;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) != 0) {
        func_80032e74(arg0,
            (*(s32 *)((s8 *)(arg0) + (0x28))) - ((*(s32 *)((s8 *)(var_a2) + (0x28))) - (*(s32 *)((s8 *)(arg0) + (0x28)))),
            (*(s32 *)((s8 *)(arg0) + (0x30))) - ((*(s32 *)((s8 *)(var_a2) + (0x30))) - (*(s32 *)((s8 *)(arg0) + (0x30)))),
            arg1);
    } else {
        func_80032e74(arg0,
            (*(s32 *)((s8 *)(var_a2) + (0x28))),
            (*(s32 *)((s8 *)(var_a2) + (0x30))),
            arg1);
    }
}
