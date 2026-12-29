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
    u8 pad00[0x60];
    s32 f60;
    u8 pad64[0x114];
} Part;

typedef struct {
    u8 pad00[5];
    u8 f05;
    s16 f06;
    u8 pad08[0x22C];
    Part *parts;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x4C];
    u8 f2BC;
    u8 f2BD;
    u8 pad2BE[7];
    u8 f2C5;
    u8 pad2C6[5];
    s8 f2CB;
    u8 pad2CC[2];
    u8 f2CE;
    u8 pad2CF[7];
    u8 f2D6;
    u8 f2D7;
} Work;

extern s32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern void ovl35_801643d4(Work *, s32, s32);
extern void ovl35_801647ac(Work *, s32, s32);
extern void ovl35_801663a4(Work *, s32, s32);
extern s32 ovl35_D_801667c8[];

void ovl35_80164fa0(Work *arg0, s32 arg1, s32 arg2) {
    u32 i;
    Part *p;

    if (arg0->f05 == arg0->f2D6) {
        arg0->f2D7 = 1;
    }
    arg0->f2CB -= 6;
    if (arg0->f2CB < 0) {
        arg0->f2CB = 0;
    }
    if (!(arg0->f2BD & 1) || arg0->f2CB != 0) {
        if (arg0->f2CE == 0) {
            ovl35_801663a4(arg0, 3, func_80033604() & 7);
            arg0->f2CE = 15;
        }
        ovl35_801643d4(arg0, arg1, arg2);
        return;
    }
    arg0->f26F |= 0x80;
    arg0->f2D6 = arg0->f05;
    if (arg0->f2CB == 0) {
        for (i = 3; i < 7; i++) {
            p = (Part *)((u32)arg0->parts + (u32)(i * sizeof(Part)));
            p->f60 = ovl35_D_801667c8[(s8)(arg0->f2CB / 10)];
        }
    }
    if (arg0->f2D7 == 0) {
        func_80077d18(3, arg0);
    }
    arg0->f2D7 = 0;
    if (arg0->f2BC == 0) {
        arg0->f06 = 0x200;
        return;
    }
    if (arg0->f2C5 != 0) {
        arg0->f06 = 0x300;
        return;
    }
    arg0->f06 = 0x100;
    ovl35_801647ac(arg0, arg1, arg2);
}
