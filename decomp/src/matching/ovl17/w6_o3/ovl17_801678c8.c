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
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19D3C - 0x19A60];
    s32 *f19D3C;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;
s32 *ovl17_801678c8(void *arg0) {
    s32 *var_a2;
    s32 temp_a1;

    var_a2 = &D_800e1130;
    (*(s8 *)((s8 *)(arg0) + (0x2D3))) = 0;
    if (D_800c76b0.f19A5C & 0x10000000) {
        temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x290)));
        if (((temp_a1 & 0xC0000000) == 0x40000000) && ((u32) (temp_a1 & 0x3FFFFFFF) < (u32) (*(u32 *)((s8 *)(arg0) + (0x28C))))) {
            var_a2 = D_800c76b0.f19D3C;
            (*(s8 *)((s8 *)(arg0) + (0x2D3))) = 1;
        }
    }
    return var_a2;
}
