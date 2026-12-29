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
    u8 pad0[0x19A7A];
    u16 f19A7A;
} S_800c76b0;

typedef struct {
    u8 pad0[0x214];
    s32 *f214;
    u8 pad218[0x48];
    s16 f260;
    s16 f262;
} S_arg0;

extern void func_80032ef4(S_arg0 *, s32, s32);
extern s32 func_80032f64(S_arg0 *, s32, s32);
extern void func_80077f30(s32, s32, S_arg0 *);
extern void func_80089d54(S_arg0 *, s32, s32, s32);
extern S_800c76b0 D_800c76b0;

s32 func_80081f4c(S_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 flags;

    if (func_80032f64(arg0, arg0->f260, 0x80) == 0) {
        return 1;
    }
    func_80032ef4(arg0, arg0->f260, arg0->f262);
    flags = *arg0->f214;
    if (flags & 0x4000) {
        func_80077f30(0, (((u32)(flags & 0x2000) >> 0xD) * 3) + 4, arg0);
        D_800c76b0.f19A7A |= 2;
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
    return 0;
}
