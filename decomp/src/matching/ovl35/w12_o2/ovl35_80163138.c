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
    u8 f00;
    u8 pad01[9];
    u8 f0A;
    s8 f0B;
    u8 pad0C[6];
    u8 f12;
    s8 f13;
} Sub2B4;

typedef struct {
    u8 pad00[5];
    u8 f05;
    union {
        u16 h;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } f06;
    u8 pad08[0x5C];
    s16 f64;
    u8 pad66[0x17A];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x96];
    s32 f28C;
    s32 f290;
    u8 pad294[0x20];
    Sub2B4 f2B4;
} Work;

extern void func_80033648(Work *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl35_801623ac(Work *);
extern void ovl35_8016304c(Work *, s32, s32);

void ovl35_80163138(Work *arg0, s32 arg1, s32 arg2) {
    s32 dist;
    Sub2B4 *sub = &arg0->f2B4;
    s16 uninit;

    if (arg0->f2B4.f00 != 0) {
        dist = arg0->f290 & 0x3FFFFFFF;
    } else {
        dist = arg0->f28C;
    }
    if (arg0->f06.b.f06 == 0) {
        arg0->f06.b.f06 = 1;
        arg0->f1E8 = 0x02000F00;
        arg0->f1E0 = 0x32;
        arg0->f1F4 = (dist >> 1) / 50;
        sub->f0B = 0x10;
        arg0->f1E4 = 0;
        arg0->f1E2 = 0;
        arg0->f64 = 0;
    }
    ovl35_8016304c(arg0, arg1, arg2);
    if (--arg0->f1F4 == 0 || uninit == 0) {
        arg0->f05 = 0xB;
        switch (sub->f0A) {
        case 0:
            if (dist > 10000) {
                arg0->f05 = 1;
            }
            break;
        case 1:
            if (dist > 6000) {
                arg0->f05 = 1;
            } else {
                sub->f13 = 0;
                sub->f12 = 1;
            }
            break;
        }
        sub->f0A++;
        arg0->f06.h = 0;
    }
    ovl35_801623ac(arg0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}
