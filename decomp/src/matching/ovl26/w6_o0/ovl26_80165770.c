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
    u8 pad0[0x1962];
    u8 unk1962;
} S_800e76b0;

extern S_800e76b0 D_800e76b0;
void ovl26_80165770(void *arg0, u32 arg1, u32 arg2) {
    u32 i;
    s32 var_a3;
    u8 *p;
    u16 rot;

    for (i = arg1; i < arg2; i++) {
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + (i * 0x178);
        var_a3 = *(s32 *)p;
        if (D_800e76b0.unk1962 & 8) {
            var_a3 |= 0x4A;
        }
        *(s32 *)p = var_a3 & 0xFFFF7FFF;
        rot = *(u16 *)((s8 *)(arg0) + (0x66));
        *(s16 *)(p + 0x138) = 0;
        *(s16 *)(p + 0x134) = 0x12C;
        *(s16 *)(p + 0x132) = -0x96;
        *(s16 *)(p + 0x136) = 0xA;
        *(s16 *)(p + 0x13C) = -0x64;
        *(s32 *)(p + 0x60) = 0x104010;
        *(u16 *)(p + 0x130) = rot;
    }
}
