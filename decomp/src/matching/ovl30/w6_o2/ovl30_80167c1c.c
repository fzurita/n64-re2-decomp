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
    u8 pad[0x19A5C];
    u32 f19A5C;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
void ovl30_80167c1c(s32 arg0) {
    u8 temp_v0;
    void *temp_a1;

    temp_a1 = (u8 *)arg0 + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_a1) + (0x1A))) != 0) {
        D_800c76b0.f19A5C |= (0x80000000U >> (*(u8 *)((s8 *)(temp_a1) + (0x1B))));
        temp_v0 = (*(u8 *)((s8 *)(temp_a1) + (0x1A))) - 1;
        (*(u8 *)((s8 *)(temp_a1) + (0x1A))) = temp_v0;
        if (!temp_v0) {
            D_800c76b0.f19A5C &= ~8;
            D_800c76b0.f19A5C &= ~4;
        }
    }
}
