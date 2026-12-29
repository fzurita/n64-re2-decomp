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

extern s32 func_80040e58();
void ovl33_80166598(s32 arg0, s32 arg1) {
    func_80040e58(arg1 + 0x58, arg1 + 8);
    func_80040e58(arg1 + 0x1D0, arg1 + 0x180);
    func_80040e58(arg1 + 0x348, arg1 + 0x2F8);
    func_80040e58(arg1 + 0x4C0, arg1 + 0x470);
}
