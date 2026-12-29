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
    u8 pad[0x19AAC];
    s32 f19AAC;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
void ovl36_80162084(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x190;
    (*(s32 *)(arg0)) |= 0x0800040C;
    (*(s16 *)((s8 *)(arg0) + (0x64))) = (s16) arg1;
    (*(s16 *)((s8 *)(arg0) + (0x66))) = (s16) arg2;
    (*(s16 *)((s8 *)(arg0) + (0x68))) = (s16) arg3;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 1;
    if ((D_800c76b0.f19AAC - 0xE10) < (*(s32 *)((s8 *)(arg0) + (0x2C)))) {
        (*(s32 *)(arg0)) |= 0x04000000;
    }
}
