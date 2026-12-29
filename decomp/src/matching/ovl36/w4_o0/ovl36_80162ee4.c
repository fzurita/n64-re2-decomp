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
    u8 pad[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;
void ovl36_80162ee4(s32 arg0, s32 arg1) {
    s32 *var_a0;

    if (arg0 != 0) {
        var_a0 = D_800c76b0.unk19D3C;
    } else {
        var_a0 = &D_800e1130;
    }
    (*(s8 *)((s8 *)(var_a0) + (4))) = 2;
    (*(s8 *)((s8 *)(var_a0) + (5))) = (s8) arg1;
    (*(s8 *)((s8 *)(var_a0) + (6))) = 0;
    (*(s8 *)((s8 *)(var_a0) + (7))) = 0;
    (*(u8 *)((s8 *)(var_a0) + (0x26F))) |= 0x80;
}
