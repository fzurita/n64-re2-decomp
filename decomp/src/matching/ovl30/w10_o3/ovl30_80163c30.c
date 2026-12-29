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
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xBE];
    s8 f2B4;
    u8 pad2B5[3];
    s8 f2B8;
} Work;

extern void func_80032b5c(void *, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl30_80163824(void *);

void ovl30_80163c30(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f7) {
    case 0:
        arg0->f7 = 1;
        arg0->f1E8 = 0x06000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80077d18(11, arg0);
        break;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f7 = 2;
            arg0->f1F4 = 31;
            arg0->f1E8 = 0x3F00;
            func_80089d54(arg0, arg1, arg2, 0x40);
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x40);
        if (--arg0->f1F4 == 0) {
            arg0->f5 = 2;
            *(u16 *)&arg0->f6 = 0;
            arg0->f2B4 = 0;
            arg0->f2B8 = 60;
            ovl30_80163824(arg0);
        }
        break;
    }
}
