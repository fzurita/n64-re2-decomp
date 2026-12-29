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
    u8 pad1[0x19A8E - 0x19A60];
    u16 f19A8E;
    u8 pad2[0x19CEF - 0x19A90];
    u8 f19CEF;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
void ovl15_80162d84(void *arg0) {
    u8 temp_v1;

    if ((D_800c76b0.f19A8E != 0) && !(D_800c76b0.f19A5C & 0x10) && (D_800c76b0.f19CEF == 0) && ((*(s8 *)((s8 *)(arg0) + (0x2C0))) == 0) && !((*(u8 *)((s8 *)(arg0) + (0x25C))) & 4) && ((temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2C2))), (temp_v1 == 0)) || (temp_v1 == 7))) {
        (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 1;
    }
}
