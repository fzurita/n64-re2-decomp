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
    u8 pad[0x1828C];
    s32 **f1828C;
} S_800c76b0;

extern s32 func_8004d918(s32, s32 *, s32 *);
extern S_800c76b0 D_800c76b0;
extern s32 *D_800e13e8[];

s32 func_8004f814(s32 arg0, s32 *arg1) {
    s32 **p;

    if (*arg1 & 2) {
        return 0;
    }
    for (p = D_800e13e8; p != D_800c76b0.f1828C; p++) {
        s32 *e = *p;
        if (arg1 != e && (*e & 1) && func_8004d918(arg0, arg1, e) != 0) {
            return 1;
        }
    }
    return 0;
}
