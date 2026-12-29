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

extern void func_800352c4(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_80040e58(void *, void *);
extern void func_800424ec(void *, void *, void *);

typedef struct {
    u8 pad0[0x8];
    u8 f8[0x30];
    u8 f38[0x22];
    u16 f5A;
    u16 f5C;
    u8 pad5E[0x15AA];
    u8 f1608[4];
} Sub_351e8;

typedef struct {
    u32 flags;
    u8 pad4[0x10];
    u8 f14[0x50];
    u16 f64;
    u16 f66;
    u8 pad68[0x1CC];
    Sub_351e8 *f234;
} Arg_351e8;

void func_800351e8(Arg_351e8 *arg0) {
    u8 pad[128];
    u8 *s1;
    Sub_351e8 *s2;
    u8 *s0;
    s16 ang;

    s2 = arg0->f234;
    s1 = (u8 *)s2;
    s1 += 0x1608;
    if (!(arg0->flags & 0x40000)) {
        func_80040e58(&arg0->f64, arg0->f14);
    }
    s0 = s2->f38;
    func_800424ec(arg0->f14, s2->f8, s0);
    ang = arg0->f66 + s2->f5A;
    s2->f5C &= 0xFFF;
    func_800352c4(s1, s0, 400, 100, 48, 4, 0, 50, 0, 48, 6, 0, ang);
}
