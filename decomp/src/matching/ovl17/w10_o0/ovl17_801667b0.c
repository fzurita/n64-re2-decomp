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
    u8 pad00[4];
    u16 f04;
    u16 f06;
} SubWork;

typedef struct {
    u32 f00;
    u8 pad04[0x24];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x1D3];
    s8 f207;
    SubWork *f208;
    u8 pad20C[0xB5];
    u8 f2C1;
} Work;

extern void func_800341dc(SubWork *, u32);
extern s32 func_80074d64(s32, s32);

void ovl17_801667b0(Work *arg0) {
    SubWork *sub = arg0->f208;

    switch (arg0->f2C1) {
    case 0:
        if (func_80074d64(arg0->f28, arg0->f30) == 0) {
            arg0->f00 &= ~0x400;
            break;
        }
    case 1:
        arg0->f00 |= 0x400;
        break;
    case 2:
        if (func_80074d64(arg0->f28, arg0->f30) != 0) {
            break;
        }
        arg0->f2C1 = 3;
        func_800341dc(sub, 0xBF10BF00);
        arg0->f207 = 0x5A;
        arg0->f00 &= ~0x400;
    case 3:
        sub->f04 += 8;
        sub->f06 += 8;
        if (--arg0->f207 == 0) {
            arg0->f2C1 = 4;
        }
        break;
    case 4:
        break;
    }
}
