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
    u8 pad0[0x18298];
    void *f18298[0x40];
    void *f18398[0x40];
} S_800c76b0;

extern void func_800339dc();
extern s32 ovl34_80162290();
extern s32 ovl34_80162568();
extern S_800c76b0 D_800c76b0;
void ovl34_80161da4(void *arg0) {
    s32 pad[2];

    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    (*(s16 *)((s8 *)(arg0) + (0x1F2))) = 0xC8;
    (*(s8 *)((s8 *)(arg0) + (0x1ED))) = -0x7E;
    (*(s8 *)((s8 *)(arg0) + (0x1EE))) = -0x7E;
    (*(s8 *)((s8 *)(arg0) + (0x1EF))) = -0x7E;
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x5DC;
    (*(s16 *)((s8 *)(arg0) + (0x136))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x5DC;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x26C))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x268))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x264))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x26F))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s32 *)(arg0)) |= 0x0C000000;
    func_800339dc((unsigned char *)(arg0) + 0x208, 0, 0x02BC0320, 0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x4C);
    D_800c76b0.f18298[(*(u8 *)((s8 *)(arg0) + (8))) - 0x10] = &ovl34_80162290;
    D_800c76b0.f18398[(*(u8 *)((s8 *)(arg0) + (8))) - 0x10] = &ovl34_80162568;
    (*(s32 *)(arg0)) |= 4;
}
