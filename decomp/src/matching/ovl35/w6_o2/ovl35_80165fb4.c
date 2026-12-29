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
    u8 *f19D3C;
} S_800c76b0;

extern s32 func_80032e74();
extern S_800c76b0 D_800c76b0;
extern u8 D_800e1130[];
s32 ovl35_80165fb4(void *arg0, s32 arg1, s32 arg2, s16 arg3) {
    u8 *target;
    s32 dist;
    s32 res;

    if (arg1 != 0) {
        target = D_800c76b0.f19D3C;
        dist = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        target = D_800e1130;
        dist = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    res = func_80032e74(arg0, (*(s32 *)(target + 0x28)), (*(s32 *)(target + 0x30)), arg3);
    if ((dist < arg2) && (res == 0)) {
        if ((*(s16 *)(target + 0x1F2)) >= 0) {
            if (!((*(u8 *)(target + 0x26F)) & 0x80)) {
                return 1;
            }
        }
    }
    return 0;
}
