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
    u8 pad[0x19C22];
    u8 f19C22;
} S_800c76b0;

extern s32 ovl12_8016313c();
extern S_800c76b0 D_800c76b0;
void ovl12_80164c7c(void *arg0) {
    if (((*(s32 *)((s8 *)(arg0) + (0x2C))) + (*(s16 *)((s8 *)(arg0) + (0x134)))) <= (*(s32 *)((s8 *)(arg0) + (0x2C)))) {
        (*(s32 *)(arg0)) &= ~8;
    }
    if (ovl12_8016313c(arg0) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
        (*(u8 *)((s8 *)(arg0) + (0x1A2))) = D_800c76b0.f19C22;
    }
}
