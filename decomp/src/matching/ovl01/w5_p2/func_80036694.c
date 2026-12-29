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
    u32 f00;
    u8 pad0[0x28 - 4];
    u8 f28;
    u8 pad1[0x78 - 0x29];
    u8 f78;
    u8 pad2[0x234 - 0x79];
    u8 *f234;
} S36694Arg;

typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
} S36694Glob;

extern void func_800411b8(void *, void *);
extern void func_80042454(void *, void *);
extern void func_80083748(void *);
extern s32 func_80083d2c(void *, s32);
extern void func_8008548c(void *, void *, s32);
extern S36694Glob D_800c76b0;
extern s32 D_800e9028;

void func_80036694(S36694Arg *arg0) {
    s32 sp10[16];
    u8 *sub = arg0->f234;

    func_80083748(sub + 0x4C);
    func_80042454(&D_800e9028, sp10);
    if (func_80083d2c(&arg0->f28, D_800c76b0.f18290) != 0) {
        if (!(arg0->f00 & 0x80000)) {
            func_800411b8(&D_800e9028, sub + 0xD0);
            func_8008548c(sub, &arg0->f78, 0);
        }
    }
}
