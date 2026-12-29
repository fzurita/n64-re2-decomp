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
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } f4;
    u8 pad8[0x1D8];
    s32 f1E0;
    u8 pad1E4[4];
    s32 f1E8;
} Arg800b0;

extern s32 func_80089d54(void *, s32, s32, s32);

void func_800800b0(Arg800b0 *arg0) {
    s32 dummy1;
    s32 dummy2;

    switch (arg0->f4.b[2]) {
    case 0:
        arg0->f1E8 = 0x06000700;
        arg0->f4.b[2] = 1;
        arg0->f1E0 = 0;
    case 1:
        arg0->f4.b[2] += func_80089d54(arg0, dummy1, dummy2, 0x200);
        break;
    case 2:
        arg0->f4.b[2] = 4;
        break;
    case 4:
        arg0->f1E8 = 0x06000700;
        arg0->f4.b[2] = 5;
    case 5:
        arg0->f4.b[2] += func_80089d54(arg0, dummy1, dummy2, 0x10200);
        break;
    case 6:
        arg0->f4.w = 0x01000000;
        break;
    }
}
