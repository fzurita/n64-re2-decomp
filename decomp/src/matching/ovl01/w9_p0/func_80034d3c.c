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
    u8 pad0[8];
    s32 f08[8];
    u8 pad1[0x32];
    u16 f5a;
    u16 f5c;
    u8 pad2[0x11A];
} Part34d3c;

typedef struct {
    u8 pad0[0x14];
    s32 f14[8];
    u8 pad1[0x30];
    s16 f64;
    u16 f66;
    u8 pad2[0x1CC];
    Part34d3c *f234;
} Arg34d3c;

typedef struct {
    s32 pad0[8];
    s32 mat[8];
    s32 pad1[16];
} Stack34d3c;

extern void func_800352c4(void *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_80040e58(s16 *, s32 *);
extern void func_800424ec(s32 *, s32 *, s32 *);

void func_80034d3c(Arg34d3c *arg0) {
    Stack34d3c st;
    Part34d3c *p;
    Part34d3c *p1;
    s16 ang;

    p = arg0->f234;
    func_80040e58(&arg0->f64, arg0->f14);
    p1 = p;
    p += 9;
    func_800424ec(arg0->f14, p1->f08, st.mat);
    ang = arg0->f66 + p1->f5a;
    p1->f5c &= 0xFFF;
    func_800352c4(p, st.mat, 0x190, 0, 0x28, 4, 0, 0x190, 0, 0x18, 4, 0, ang);
}
