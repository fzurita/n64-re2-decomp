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
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1E0];
    s32 f1E8;
    u8 pad1EC[0xC9];
    u8 f2B5;
    u8 pad2B6[0xE];
    s32 f2C4;
    u16 f2C8;
    u8 pad2CA[2];
    s8 f2CC;
    u8 pad2CD;
    s8 f2CE;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_80032c6c(Work *, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern s32 func_80033604(void);
extern s32 func_8008a994(Work *, s32, s32, s32);
extern s32 ovl14_80162768(Work *);
extern void ovl14_80162f58(Work *, s32, s32);

void ovl14_801630f0(Work *arg0, s32 arg1, s32 arg2) {
    arg0->f2CE = 4;
    arg0->f2C4 = ovl14_80162768(arg0);
    if (arg0->f2C4 != 0) {
        switch (arg0->f2B5) {
        case 1:
            arg0->f04.w = 0x010E0000;
            break;
        case 2:
            arg0->f04.w = 0x010F0000;
            break;
        }
        return;
    }

    switch (arg0->f04.b.b2) {
    case 0:
    case 3:
        arg0->f1E8 = 0x03002F00;
        arg0->f2CC = 0;
        arg0->f2C8 |= 2;
        if (++arg0->f04.b.b3 >= 2) {
            arg0->f04.h.h2 = 0x400;
            goto L_to_4;
        }
        arg0->f04.b.b2 = 1;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_8008a994(arg0, arg1, arg2, 0x55) != 0) {
            arg0->f04.b.b2 = 3;
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        arg0->f04.b.b2 += func_8008a994(arg0, arg1, arg2, 0x10400);
        break;
    L_to_4:
        arg0->f1E8 = 0x01001F00;
    case 4:
        ovl14_80162f58(arg0, 0xC, 0);
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_8008a994(arg0, arg1, arg2, 0x80) != 0) {
            if ((func_80033604() & 3) == 0) {
                arg0->f04.h.h2 = 0;
            }
        }
        func_80032c6c(arg0, 0, 0);
        break;
    }
}
