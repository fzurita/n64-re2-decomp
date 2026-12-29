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
    u8 pad[0x21962];
    u8 f21962;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
void ovl13_80164af0(void *arg0, s32 arg1) {
    if (D_800c76b0.f21962 & 8) {
        (*(s32 *)(arg0)) |= 0x4A;
    } else {
        (*(s32 *)(arg0)) = 0;
    }
    (*(s16 *)((s8 *)(arg0) + (0x134))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x136))) = 0xA;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = (s16) arg1;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x13C))) = -0x64;
    (*(s32 *)((s8 *)(arg0) + (0x60))) = 0x101040;
}
