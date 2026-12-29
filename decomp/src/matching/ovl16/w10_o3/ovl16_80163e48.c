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

typedef struct Work Work;
struct Work {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x1B4];
    s32 f1E8;
    u8 pad1EC[0xA0];
    u32 f28C;
    u8 pad290[0x25];
    s8 f2B5;
    u8 pad2B6[0xE];
    Work *f2C4;
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
};

extern void func_80032c6c(void *, s32, s32);
extern void func_80032dbc(void *, s32, s32, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern s32 func_8008a994(void *, s32, s32, s32);

void ovl16_80163e48(Work *arg0, s32 arg1, s32 arg2) {
    Work *tgt;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x06050300;
        arg0->f2CE = 4;
        *(u16 *)((u8 *)arg0 + 6) = 0x100;
        arg0->f2C8 |= 2;
    case 1:
        if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8 = 0;
            *(u16 *)((u8 *)arg0 + 6) = 0x200;
        }
        tgt = arg0->f2C4;
        func_80032dbc(arg0, tgt->f28, tgt->f30, 0x40);
        break;
    case 2:
        if (arg0->f28C < 2500) {
            arg0->f4 = 0x010F0000;
        }
        tgt = arg0->f2C4;
        func_80032dbc(arg0, tgt->f28, tgt->f30, 0x40);
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_8008a994(arg0, arg1, arg2, 0x1000) != 0) {
            if (arg0->f28C > 8000) {
                arg0->f2B5 = 1;
                arg0->f4 = 0x01000000;
                return;
            }
            if (arg0->f28C < 2000) {
                arg0->f4 = 0x010F0000;
            } else {
                if (!(func_80033604() & 3)) {
                    arg0->f1E8 = 0;
                    *(u16 *)((u8 *)arg0 + 6) = 0x200;
                } else {
                    *(u16 *)((u8 *)arg0 + 6) = 0x200;
                }
            }
        }
        func_80032c6c(arg0, 0, 0);
        break;
    case 3:
        if (++(*((u8 *)arg0 + 7)) >= 6) {
            arg0->f1E8 = 0;
            *(u16 *)((u8 *)arg0 + 6) = 0x200;
        }
        break;
    }
}
