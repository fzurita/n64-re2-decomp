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
    u8 pad0[0x1A4];
    s32 f1A4;
    u8 pad1[0x40];
    u8 f1E8;
    s8 f1E9;
    s8 f1EA;
    u8 pad2[0x2D];
    s32 f218;
} Arg36c68;

extern void func_80032b5c(void *, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern s32 func_80089d54(void *, s32, s32, u32);

s32 func_80036c68(Arg36c68 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0->f1E8 != arg1) {
        arg0->f1E8 = arg1;
        arg0->f1E9 = 0;
        arg0->f1EA = arg2;
    }
    func_800334c8(arg0, arg0->f1A4, arg0->f218, 0);
    if (func_80089d54(arg0, arg0->f1A4, arg0->f218, (0x1000U / (u32)(arg2 + 1)) | (arg3 << 16)) == 0) {
        func_80032b5c(arg0, 0);
        return 0;
    }
    return 1;
}
