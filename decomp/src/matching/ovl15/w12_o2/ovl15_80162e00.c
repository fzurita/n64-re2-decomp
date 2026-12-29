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
    u8 pad00[0x1F4];
    s16 f1F4;
    u8 pad1F6[0xCA];
    s8 f2C0;
    u8 pad2C1[3];
    u16 f2C4;
    u16 f2C6;
} Work;

extern void ovl15_80162fdc(Work *);
extern s32 ovl15_801635d0(s32, s32, s32);
extern s32 ovl15_80163698(s32, s32, s32);

void ovl15_80162e00(Work *arg0) {
    s32 pad[2];

    switch (arg0->f2C0) {
    case 0:
        break;
    case 1:
        arg0->f1F4 = 0;
        arg0->f2C0++;
    case 2:
        arg0->f1F4++;
        arg0->f2C6 += ovl15_801635d0(4, arg0->f1F4, 0x14);
        arg0->f2C4 += ovl15_801635d0(4, arg0->f1F4, -0x64);
        if (arg0->f1F4 == 4) {
            arg0->f1F4 = 0;
            arg0->f2C0++;
        }
        break;
    case 3:
        arg0->f1F4++;
        arg0->f2C6 += ovl15_80163698(4, arg0->f1F4, 0x14);
        arg0->f2C4 += ovl15_80163698(4, arg0->f1F4, -0x64);
        if (arg0->f1F4 == 4) {
            arg0->f1F4 = 0;
            arg0->f2C0++;
        }
        break;
    case 4:
        arg0->f1F4++;
        arg0->f2C6 += ovl15_801635d0(3, arg0->f1F4, -0x14);
        arg0->f2C4 += ovl15_801635d0(3, arg0->f1F4, 0x64);
        if (arg0->f1F4 == 3) {
            arg0->f1F4 = 0;
            arg0->f2C0++;
        }
        ovl15_80162fdc(arg0);
        break;
    case 5:
        arg0->f1F4++;
        arg0->f2C6 += ovl15_80163698(3, arg0->f1F4, -0x14);
        arg0->f2C4 += ovl15_80163698(3, arg0->f1F4, 0x64);
        if (arg0->f1F4 == 3) {
            arg0->f1F4 = 0;
            arg0->f2C0 = 0;
        }
        ovl15_80162fdc(arg0);
        break;
    }
}
