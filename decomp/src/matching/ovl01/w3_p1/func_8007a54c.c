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
    u8 pad[0x18284];
    s32 f18284;
} S7a54c;

extern s32 func_80035e34();
extern s32 func_80035e3c();
extern void func_800805f4();
extern S7a54c D_800c76b0;

void func_8007a54c(void *arg0) {
    s32 *temp_v1;

    temp_v1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    *temp_v1 |= 0x4000;
    (*(s32 **)((s8 *)(arg0) + (0x2A0))) = (s32 *)&func_80035e3c;
    (*(s32 **)((s8 *)(arg0) + (0x2A4))) = (s32 *)&func_800805f4;
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x80)) {
        D_800c76b0.f18284 = func_80035e34(arg0, D_800c76b0.f18284);
    }
    (*(s16 *)((s8 *)(arg0) + (0x2B8))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x2C0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x2BC))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2BF))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x1ED))) = 0;
    (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) | 0x80);
}
