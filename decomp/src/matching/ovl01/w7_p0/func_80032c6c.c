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
    s16 x, y, z;
} SVec;
typedef struct {
    s32 m[8];
} Mat32;
extern void func_80040e58(SVec *, Mat32 *);
extern void func_800424ec(s32, Mat32 *, Mat32 *);
extern void func_8004276c(Mat32 *, void *, SVec *);
typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x32];
    u16 f66;
    u16 f68;
    u8 pad6A[6];
    s32 f70;
    u8 pad74[0x16C];
    u8 f1E0[0x10];
} Obj_32c6c;
void func_80032c6c(Obj_32c6c *arg0, s32 arg1, s32 arg2) {
    SVec v;
    Mat32 m1;
    Mat32 m2;
    v.x = 0;
    v.y = arg0->f66 + arg1;
    v.z = arg0->f68 + arg2;
    func_80040e58(&v, &m1);
    func_800424ec(arg0->f70, &m1, &m2);
    func_8004276c(&m2, arg0->f1E0, &v);
    arg0->x += v.x;
    arg0->y += v.y;
    arg0->z += v.z;
}
