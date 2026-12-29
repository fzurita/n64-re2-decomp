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

extern u16 func_80062b80(s32);
extern f32 D_8011119c;
extern f32 D_800efc54;
extern f32 D_800efc58;

u16 func_80062c70(f32 arg0) {
    f32 z;

    arg0 *= D_8011119c;
    if (arg0 < 512.0) {
        arg0 = 512.0f;
    }
    arg0 = -arg0;
    z = (((arg0 * D_800efc54 + D_800efc58) / -arg0) * 16352.0f) + 16352.0f;
    return func_80062b80(((s16)z) << 3);
}
