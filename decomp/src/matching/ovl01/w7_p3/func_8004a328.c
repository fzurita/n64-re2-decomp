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
    u8 pad0[0x19A42];
    s16 f19A42;
    s16 f19A44;
    s16 f19A46;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;

s32 func_8004a328(s32 arg0, s32 arg1, s32 arg2) {
    S_800c76b0 *g = &D_800c76b0;
    s32 off = (arg1 * 8) & 0x3F8;
    s32 a = *(s32 *)(arg2 - off + 8) - g->f19A42;
    s32 b = *(s32 *)(arg0 - off + 0xC) - g->f19A42;

    if ((a ^ b) < 0) {
        return 0;
    }
    {
        s32 v0 = *(s32 *)(off + arg2);
        s32 v1 = *(s32 *)(off + arg0 + 4);
        return (u32)((((v0 - v1) * b) / (a + b) + v1) - g->f19A46) < (u32)(g->f19A44 - g->f19A46);
    }
}
