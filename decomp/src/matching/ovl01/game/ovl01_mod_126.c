/* @rodata_f32 0x45800000=D_800b8940,D_800b8948,D_800b8950,D_800b8954,D_800b895c 0x40490fdb=D_800b8944,D_800b894c 0xbfc90fdb=D_800b8958 0x3fc90fdb=D_800b8960 */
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

extern f32 func_80048060(f32);
extern f32 D_800f14bc[];

static __inline__ f32 lookup_asin(f32 x) {
    s32 idx = (s32)(x * 4096.0f);
    f32 *p = D_800f14bc;
    if (idx >= 0) {
        return D_800f14bc[idx];
    }
    return -D_800f14bc[-idx];
}
f32 func_80047d70(f32 arg0, f32 arg1) {
    f32 inv = func_80048060(arg1 * arg1 + arg0 * arg0);
    f32 ax = (arg0 < 0.0f) ? -arg0 : arg0;
    f32 ay = (arg1 < 0.0f) ? -arg1 : arg1;
    s32 cmp = (ax < ay);

    if (cmp) {
        if (arg1 < 0.0f) {
            if (arg0 < 0.0f) {
                return -(lookup_asin(arg0 * inv) + 3.1415927f);
            } else {
                return 3.1415927f - lookup_asin(arg0 * inv);
            }
        } else {
            return lookup_asin(arg0 * inv);
        }
    } else {
        if (arg0 < 0.0f) {
            return lookup_asin(arg1 * inv) + -1.5707964f;
        } else {
            return 1.5707964f - lookup_asin(arg1 * inv);
        }
    }
}
