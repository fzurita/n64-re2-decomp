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
    u32 f0;
    u8 pad4[3];
    u8 f7;
    u8 pad8[0x24];
    s32 f2C;
    u8 pad30[0x1B2];
    u16 f1E2;
    u8 pad1E4[5];
    u8 f1E9;
    u8 pad1EA[0x74];
    s16 f25E;
    u8 pad260[0x55];
    s8 f2B5;
} Work;

extern void func_80032b5c(void *, s32);
extern void func_80032bd8(void *, s32, s32);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl12_8016655c(void *, s32, s32);

s32 ovl12_8016313c(Work *arg0, s32 arg1, s32 arg2) {
    if (arg0->f7 == 0) {
        func_80032bd8(arg0, 0, 0);
        arg0->f1E2 += 0x28;
        if (arg0->f2C >= arg0->f25E) {
            arg0->f7 = 1;
            arg0->f2B5 = 0;
            arg0->f2C = arg0->f25E;
            arg0->f0 = (arg0->f0 & ~0x10000000) | 0x04000000;
            func_80077d18(10, arg0);
        }
        if (arg0->f1E9 != 8) {
            func_80089d54(arg0, arg1, arg2, 0x100);
            return 0;
        }
    } else {
        func_80032b5c(arg0, 0);
        ovl12_8016655c(arg0, 0x40, 0xF0);
        if (func_80089d54(arg0, arg1, arg2, 0x100)) {
            return 1;
        }
    }
    return 0;
}
