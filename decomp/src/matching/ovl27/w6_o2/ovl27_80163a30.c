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
    u8 pad[0x19A5C];
    u32 f19A5C;
} S_800c76b0;

extern s32 ovl27_80163898();
extern S_800c76b0 D_800c76b0;
s32 ovl27_80163a30(s32 arg0, s16 arg1) {
    s32 ret;

    ret = ovl27_80163898(arg0, 0, arg1);
    if (ret != 0) {
        return ret;
    }
    if (D_800c76b0.f19A5C & 0x10000000) {
        ret = ovl27_80163898(arg0, 1, arg1);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}
