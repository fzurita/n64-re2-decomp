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
    u8 pad0[5];
    s8 f5;
    u16 f6;
    u16 f8;
} SubWork;

typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x22];
    u16 f2A;
    u8 pad2C[6];
    u16 f32;
    u8 pad34[0x1BE];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x7A];
    s16 f270;
    u8 pad272[0x42];
    SubWork sub;
} Work;

extern u32 func_80033604(void);
extern Work D_800e1130;

void ovl36_80162694(Work *arg0) {
    Work *pl = &D_800e1130;
    SubWork *sub = &arg0->sub;
    u32 st;

    if (*((u8 *)arg0 + 7) == 0) {
        *((u8 *)arg0 + 7) = 1;
        arg0->f1F4 = 300 - (func_80033604() & 0x1F);
    }
    if (arg0->f270 != 0) {
        st = pl->f4 & 0xFFFF0000;
        if (st == 0x01010000 || st == 0x01030000) {
            arg0->f1F4 -= 10;
        } else if (st == 0x01020000) {
            arg0->f1F4 -= 15;
        }
        if (--arg0->f1F4 <= 0 || pl->f1F2 < 0) {
            if ((0x5335 >> (func_80033604() & 0xF)) & 1) {
                sub->f5 = ((0x990 >> (func_80033604() & 0xF)) & 1) ? 5 : 2;
                sub->f6 = pl->f2A;
                sub->f8 = pl->f32;
                *(s16 *)((u8 *)arg0 + 6) = 0x100;
            }
            arg0->f1F4 = 0;
        }
    }
}
