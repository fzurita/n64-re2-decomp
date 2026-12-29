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
    u8 pad00[0x2C];
    s32 f2C;
    u8 pad30[0x22E];
    s16 f25E;
    u8 pad260[0xC];
    u16 f26C;
    s8 f26E;
    u8 pad26F[0x4D];
    s32 f2BC;
    u8 pad2C0[4];
    void *f2C4;
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
} Work;

extern s32 func_80033144(Work *, void *);
extern u32 func_80033604(void);

void ovl14_80166b0c(Work *arg0) {
    s32 dir;

    if (arg0->f2C8 & 0x40) {
        arg0->f26E = 0;
        return;
    }
    if (arg0->f2C8 & 0x200) {
        arg0->f26E = 7;
        return;
    }
    if (arg0->f2BC != 0 || arg0->f2C < arg0->f25E) {
        if (arg0->f2C8 & 0x80) {
            arg0->f26E = 5;
        } else {
            arg0->f26E = 2;
        }
        return;
    }
    dir = func_80033144(arg0, arg0->f2C4) & 0xFF;
    switch (arg0->f2CB) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        if ((func_80033604() & 0xFU) < 5U) {
            arg0->f26E = 1;
        } else if (dir != 0) {
            arg0->f26E = 4;
        } else {
            arg0->f26E = 3;
        }
        break;
    case 10:
        if (dir != 0) {
            arg0->f26C |= 0x20;
        } else {
            arg0->f26C &= ~0x20;
        }
        arg0->f26E = 6;
        break;
    case 11:
        if ((func_80033604() & 0xFU) < 5U) {
            arg0->f26E = 1;
        } else if (dir != 0) {
            arg0->f26E = 4;
        } else {
            arg0->f26E = 3;
        }
        break;
    case 4:
    case 12:
    case 14:
    case 15:
        arg0->f26E = 1;
        break;
    case 17:
        if (dir != 0) {
            arg0->f26C |= 0x20;
        } else {
            arg0->f26C &= ~0x20;
        }
        arg0->f26E = 6;
        break;
    case 1:
    case 2:
    case 3:
    case 13:
    case 16:
    case 18:
    case 19:
        arg0->f26E = 0;
        break;
    }
}
