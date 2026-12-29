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
    u8 pad[0x19AA8];
    s32 unk19AA8;
    u8 pad2[4];
    s32 unk19AB0;
} S_800c76b0;

extern s32 func_80032e74();
extern S_800c76b0 D_800c76b0;
void ovl29_8016275c(s32 arg0) {
    func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x400);
    func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x320);
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
}
