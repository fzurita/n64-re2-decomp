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
    u8 pad0[0x18268];
    s32 f18268;
    u8 pad1[0x180E];
    u16 f19A7A;
} S_c76b0;
extern S_c76b0 D_800c76b0;
s32 ovl19_80163da0(void) {
    s32 var_v1 = (D_800c76b0.f18268 & 0x34F) != 0;
    if (D_800c76b0.f19A7A & 2) {
        var_v1 += 3;
    }
    return var_v1;
}
