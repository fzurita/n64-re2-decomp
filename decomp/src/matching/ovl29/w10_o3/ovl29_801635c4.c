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
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x26];
    s8 f2B6;
} Work;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
} GlobalC76B0;

extern void func_80032b5c(void *, s32);
extern void func_80032dbc(void *, s32, s32, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern s32 func_80089d54(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;

void ovl29_801635c4(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[4];

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x17000F00;
        *((u8 *)arg0 + 6) = 1;
        arg0->f1F4 = 60;
    case 1:
        if (*((u8 *)arg0 + 0x1EA) != 0) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            if (arg0->f28C < 3400) {
                if (!(func_80033604() & 3)) {
                    arg0->f1E8 = 0x06000F00;
                    *((u8 *)arg0 + 6) = 3;
                    return;
                }
                arg0->f4 = 0x01020000;
                return;
            }
            arg0->f4 = 0x01010000;
            arg0->f2B6 = 15;
        }
        func_80032b5c(arg0, 0);
        break;
    case 3:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        if (*((u8 *)arg0 + 0x1E9) == 18) {
            arg0->f4 = 0x01010000;
            arg0->f2B6 = 15;
        }
        break;
    }
}
