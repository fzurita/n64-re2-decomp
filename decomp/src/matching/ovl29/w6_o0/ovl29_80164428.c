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
    u8 pad0[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
} S_800c76b0;

extern s16 func_80032e74();
extern S_800c76b0 D_800c76b0;
void ovl29_80164428(void *arg0) {
    s32 pad[14];
    u32 temp_s0;

    temp_s0 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
    if ((func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x400) == 0) && (temp_s0 >= 0x9C5U)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
    }
}
