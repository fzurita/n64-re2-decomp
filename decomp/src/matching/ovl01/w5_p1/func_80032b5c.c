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
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad1[0x32];
    u16 f66;
    u8 pad2[0x178];
    s32 f1e0[3];
} Arg32b5c;

extern void func_80040e58(s16 *, s32 *);
extern void func_8004276c(s32 *, s32 *, s16 *);

void func_80032b5c(Arg32b5c *arg0, s32 arg1) {
    s16 sp10[4];
    s32 sp18[8];

    sp10[0] = 0;
    sp10[1] = arg0->f66 + arg1;
    sp10[2] = 0;
    func_80040e58(sp10, sp18);
    func_8004276c(sp18, arg0->f1e0, sp10);
    arg0->x += sp10[0];
    arg0->z += sp10[2];
}
