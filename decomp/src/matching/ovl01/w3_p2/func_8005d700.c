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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
} Entry5d700;

typedef struct {
    u8 pad[0x1AA];
    u16 f1AA;
} Arg5d700;

extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern Entry5d700 D_80110f6c[];

void func_8005d700(void *arg0) {
    Entry5d700 *p;
    u32 idx;

    p = &D_80110f6c[(u8)((*(u8 *)((s8 *)arg0 + 0x1AB)) - 2)];
    func_80052bd0(p->f0, 0);
    idx = (*(u16 *)((s8 *)arg0 + 0x1AA)) - 2;
    func_80052c6c(p->f1, D_80110f6c[idx].f2, 0);
    func_80052d10(p->f5, p->f3, p->f4, p->f1);
}
