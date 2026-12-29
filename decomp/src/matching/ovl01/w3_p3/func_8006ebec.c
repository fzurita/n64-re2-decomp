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
    u8 pad0[0x19A3C];
    s32 unk19A3C;
    u8 pad1[0x215FC - 0x19A40];
    union {
        s16 s;
        u8 b[2];
    } unk215FC;
} S_800c76b0;

extern void func_80083c14(s32);
extern S_800c76b0 D_800c76b0;
extern u8 D_800e9183;
extern u8 D_80114f35;
void func_8006ebec(s32 arg0) {
    u32 prev = D_800c76b0.unk215FC.b[1];
    D_800c76b0.unk215FC.s = arg0;
    D_800e9183 = 1;
    D_80114f35 = prev;
    if (!(D_800c76b0.unk19A3C & 0x02000000)) {
        func_80083c14(arg0);
    }
}
