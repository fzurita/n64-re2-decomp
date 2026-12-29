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

typedef struct S311d0A S311d0A;
typedef struct {
    u8 pad0[0x1C];
    u8 **(*f1c)(S311d0A *, s32, s32, s32);
} S311d0Mem;

struct S311d0A {
    u8 pad0[4];
    S311d0Mem *f04;
    u8 pad1[0x5C - 8];
    u32 f5c;
};

typedef struct {
    u8 pad0[0x10];
    u8 **f10;
    u8 pad1[0x1C - 0x14];
    s32 f1c;
    u8 pad2[0x28 - 0x20];
    s32 f28;
    s32 f2c;
} S311d0B;

void func_800311d0(S311d0A *arg0, S311d0B *arg1) {
    u8 **buf;
    u8 *src;
    u8 *dst;
    u32 cnt;
    s32 pad;

    buf = arg0->f04->f1c(arg0, arg1->f1c, arg1->f2c, 1);
    arg1->f2c++;
    src = *arg1->f10;
    dst = *buf;
    for (cnt = arg0->f5c; cnt > 0; cnt--) {
        dst[2] = *src++;
        dst[1] = *src++;
        dst[0] = *src++;
        dst += 3;
    }
    pad = arg1->f28;
    while (--pad >= 0) {
        *dst++ = 0;
    }
}
