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
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xCE];
    s32 f2C4;
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
} Obj_ovl16_80164014;

extern s32 func_8008a994(void *, s32, s32, s32);
extern s32 ovl16_801628a0(void *);

void ovl16_80164014(Obj_ovl16_80164014 *arg0, s32 arg1, s32 arg2) {
    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x04000F00;
        arg0->f2CE = 3;
        *(u16 *)((u8 *)arg0 + 6) = 0x100;
        arg0->f1F4 = 0;
        arg0->f2C8 &= 0xFFFD;
    case 1:
        if (func_8008a994(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f1E8 = 0x04000300;
            (*((u8 *)arg0 + 6))++;
        }
        break;
    case 2:
        if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f4 = 0x01040000;
        }
        break;
    }
    if (++(*((u8 *)arg0 + 7)) >= 11) {
        s32 r = ovl16_801628a0(arg0);
        arg0->f2C4 = r;
        if (r != 0) {
            arg0->f4 = 0x010F0000;
        }
    }
}
