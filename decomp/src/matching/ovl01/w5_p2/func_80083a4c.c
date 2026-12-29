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
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u8 pad0[0x2A];
    u16 f2a;
    u8 pad1[0x32 - 0x2C];
    u16 f32;
    u8 pad2[0x66 - 0x34];
    s16 f66;
    u8 pad3[0x12C - 0x68];
    u16 f12c;
    u8 pad4[0x1F8 - 0x12E];
    s16 f1f8;
    u8 pad5[2];
    s16 f1fc;
} S83a4c;

extern void func_800837d0(s32, Vec3s *, Vec3s *);

void func_80083a4c(S83a4c *arg0) {
    Vec3s v;

    v.x = (s32)(arg0->f12c * 0xB3) >> 7;
    v.z = 0;
    func_800837d0(arg0->f66, &v, &v);
    arg0->f1f8 = arg0->f2a + v.x;
    arg0->f1fc = arg0->f32 + v.z;
}
