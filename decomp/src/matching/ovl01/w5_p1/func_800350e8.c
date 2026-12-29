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
    u8 pad1[0x10];
    s32 f38[8];
    u16 pad2;
    u16 f5a;
    u16 f5c;
    u8 pad3[0xD2];
    u16 f130;
    u8 pad4[0x46];
} Part350e8;

typedef struct {
    s32 f00;
    u8 pad0[0x10];
    s32 f14[8];
    u8 pad1[0x30];
    s16 f64;
    u16 f66;
    u8 pad2[0x1CC];
    Part350e8 *f234;
    u8 pad3[0x24];
    u8 f25c;
} Arg350e8;

typedef struct {
    s32 pad0[8];
    s32 mat[8];
    s32 pad1[16];
} Stack350e8;

extern void func_80034e0c(Arg350e8 *, s32, s32);
extern void func_80040e58(s16 *, s32 *);
extern void func_800424ec(s32 *, s32 *, s32 *);

void func_800350e8(Arg350e8 *arg0) {
    Stack350e8 st;
    Part350e8 *p1;
    Part350e8 *p2;
    s16 ang;

    p1 = arg0->f234;
    p2 = (Part350e8 *)((u8 *)p1 + (0xBC0 | (((u32)p1 << 1) & 1U)));
    if (!(arg0->f00 & 0x40000)) {
        func_80040e58(&arg0->f64, arg0->f14);
    }
    func_800424ec(arg0->f14, p1->f08, st.mat);
    do {
        func_800424ec(st.mat, p2->f08, p2->f38);
    } while (0);
    ang = p2->f5a + (arg0->f66 + p1->f5a);
    p1->f5c &= 0xFFF;
    if (!(arg0->f25c & 1)) {
        ang += p2->f130;
    }
    func_80034e0c(arg0, 0, ang);
    func_80034e0c(arg0, 1, ang);
    func_80034e0c(arg0, 2, ang);
    func_80034e0c(arg0, 3, ang);
}
