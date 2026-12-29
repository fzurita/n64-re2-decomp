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
    u8 pad0[0x1F2];
    s16 unk1F2;
    u8 pad1[0xA];
    s16 unk1FE;
} S_Sub;

typedef struct {
    u8 pad0[0x19D3C];
    S_Sub *unk19D3C;
    u8 pad1[0x2195F - 0x19D40];
    s8 unk2195F;
    s16 unk21960;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
s32 func_80073170(void *arg0) {
    D_800c76b0.unk2195F = 0;
    D_800c76b0.unk21960 = 0xC8;
    D_800c76b0.unk19D3C->unk1F2 = 0xC8;
    D_800c76b0.unk19D3C->unk1FE = 0xC8;
    (*(s32 *)((s8 *)(arg0) + (0x1C))) = (*(s32 *)((s8 *)(arg0) + (0x1C))) + 1;
    return 1;
}
