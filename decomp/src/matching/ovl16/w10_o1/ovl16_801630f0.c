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
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0xC9];
    u8 f2B5;
    u8 pad2B6[0xE];
    s32 f2C4;
    u16 f2C8;
    u8 pad2CA[2];
    s8 f2CC;
    u8 pad2CD[1];
    s8 f2CE;
} Work;

extern void func_80032b5c(void *, s32);
extern void func_80032c6c(void *, s32, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern s32 func_8008a994(void *, s32, s32, s32);
extern s32 ovl16_80162768(void *);
extern void ovl16_80162f58(void *, s32, s32);

void ovl16_801630f0(Work *arg0, s32 arg1, s32 arg2) {
    arg0->f2CE = 4;
    arg0->f2C4 = ovl16_80162768(arg0);
    if (arg0->f2C4 != 0) {
        switch (arg0->f2B5) {
        case 1:
            arg0->f4 = 0x010E0000;
            break;
        case 2:
            arg0->f4 = 0x010F0000;
            break;
        }
    } else {
        switch (*((u8 *)arg0 + 6)) {
        case 0:
        case 3:
            arg0->f1E8 = 0x03002F00;
            arg0->f2CC = 0;
            arg0->f2C8 |= 2;
            if (++(*((u8 *)arg0 + 7)) >= 2) {
                *(u16 *)((u8 *)arg0 + 6) = 0x0400;
                goto L_init4;
            }
            *((u8 *)arg0 + 6) = 1;
        case 1:
            func_800334c8(arg0, arg1, arg2, 0);
            if (func_8008a994(arg0, arg1, arg2, 0x55) != 0) {
                *((u8 *)arg0 + 6) = 3;
            }
            func_80032b5c(arg0, 0);
            break;
        case 2:
            *((u8 *)arg0 + 6) += func_8008a994(arg0, arg1, arg2, 0x10400);
            break;
        L_init4:
            arg0->f1E8 = 0x01001F00;
        case 4:
            ovl16_80162f58(arg0, 12, 0);
            func_800334c8(arg0, arg1, arg2, 0);
            if (func_8008a994(arg0, arg1, arg2, 0x80) != 0) {
                if ((func_80033604() & 3) == 0) {
                    *(u16 *)((u8 *)arg0 + 6) = 0;
                }
            }
            func_80032c6c(arg0, 0, 0);
            break;
        }
    }
}
