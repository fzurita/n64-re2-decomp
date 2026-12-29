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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 func_80006be0(f32);
extern f32 func_8000d050(f32);

void func_80049938(f32 *m, Vec3f *ang) {
    f32 sx = func_8000d050(ang->x);
    f32 cx = func_80006be0(ang->x);
    f32 sy = func_8000d050(ang->y);
    f32 cy = func_80006be0(ang->y);
    f32 sz = func_8000d050(ang->z);
    f32 cz = func_80006be0(ang->z);
    f32 *r1 = m + 3;
    f32 *r2;

    m[2] = -sy;
    m[0] = cy * cz;
    m[1] = cy * sz;
    m[3] = sx * sy * cz - cx * sz;
    r1[1] = sx * sy * sz + cx * cz;
    r1[2] = sx * cy;
    m[6] = cx * sy * cz + sx * sz;
    r2 = m + 6;
    r2[1] = cx * sy * sz - sx * cz;
    r2[2] = cx * cy;
}
