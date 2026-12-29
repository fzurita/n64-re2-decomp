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
    u8 pad0[0x19C72];
    u16 unk19C72;
    u8 pad1[0xA];
    u16 unk19C7E;
    u8 pad2[0xB4];
    s16 unk19D34;
    s8 unk19D36;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;

s32 func_80073410(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x1C))) += 1;
    D_800c76b0.unk19D34 = 0;
    D_800c76b0.unk19D36 = 0;
    D_800c76b0.unk19C72 = D_800c76b0.unk19C7E;
    return 1;
}
